#include "console.h"
#include "string.h"

static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *g_out = NULL;
static EFI_SIMPLE_TEXT_INPUT_PROTOCOL  *g_in  = NULL;
static EFI_BOOT_SERVICES               *g_bs  = NULL;
static BOOLEAN                          g_last_was_cr = FALSE;

EFI_STATUS console_init(EFI_SYSTEM_TABLE *st) {
    EFI_STATUS status;

    if (st == NULL || st->ConOut == NULL || st->ConIn == NULL || st->BootServices == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    g_out = st->ConOut;
    g_in  = st->ConIn;
    g_bs  = st->BootServices;
    g_last_was_cr = FALSE;

    /* Reset input queue so stale keys from firmware boot menu do not leak in. */
    (void)g_in->Reset(g_in, FALSE);

    status = g_out->SetAttribute(g_out, NEXUS_DEFAULT_ATTR);
    if (EFI_ERROR(status)) {
        /* Some minimal consoles ignore color attributes; continue safely. */
    }

    (void)g_out->EnableCursor(g_out, TRUE);
    return EFI_SUCCESS;
}

void console_set_attr(UINTN attr) {
    if (g_out != NULL) {
        (void)g_out->SetAttribute(g_out, attr);
    }
}

void console_clear(void) {
    if (g_out != NULL) {
        (void)g_out->SetAttribute(g_out, NEXUS_DEFAULT_ATTR);
        (void)g_out->ClearScreen(g_out);
        (void)g_out->EnableCursor(g_out, TRUE);
    }
}

void console_print(const CHAR16 *s) {
    if (g_out != NULL && s != NULL) {
        (void)g_out->OutputString(g_out, (CHAR16 *)s);
    }
}

void console_println(const CHAR16 *s) {
    if (s != NULL) {
        console_print(s);
    }
    console_print(L"\r\n");
}

void console_print_char(CHAR16 c) {
    CHAR16 buf[2];
    buf[0] = c;
    buf[1] = 0;
    console_print(buf);
}

void console_print_dec(UINT64 value) {
    CHAR16 buf[24];
    UINTN pos = 0;

    if (value == 0) {
        console_print_char(L'0');
        return;
    }

    while (value > 0 && pos < (sizeof(buf) / sizeof(buf[0])) - 1) {
        buf[pos++] = (CHAR16)(L'0' + (value % 10));
        value /= 10;
    }

    while (pos > 0) {
        console_print_char(buf[--pos]);
    }
}

void console_print_hex(UINT64 value, UINTN min_digits) {
    static const CHAR16 hex_digits[] = L"0123456789ABCDEF";
    CHAR16 buf[16];
    UINTN pos = 0;

    if (min_digits == 0) {
        min_digits = 1;
    }
    if (min_digits > 16) {
        min_digits = 16;
    }

    while (value > 0 || pos < min_digits) {
        buf[pos++] = hex_digits[value & 0xFULL];
        value >>= 4;
        if (pos >= 16) {
            break;
        }
    }

    console_print(L"0x");
    while (pos > 0) {
        console_print_char(buf[--pos]);
    }
}

void console_print_status(EFI_STATUS status) {
    if (status == EFI_SUCCESS) {
        console_print(L"EFI_SUCCESS");
    } else if (status == EFI_INVALID_PARAMETER) {
        console_print(L"EFI_INVALID_PARAMETER");
    } else if (status == EFI_UNSUPPORTED) {
        console_print(L"EFI_UNSUPPORTED");
    } else if (status == EFI_NOT_FOUND) {
        console_print(L"EFI_NOT_FOUND");
    } else if (status == EFI_DEVICE_ERROR) {
        console_print(L"EFI_DEVICE_ERROR");
    } else {
        console_print_hex((UINT64)status, 16);
    }
}

EFI_STATUS console_read_line(CHAR16 *buffer, UINTN max_chars) {
    UINTN len = 0;

    if (g_in == NULL || g_bs == NULL || buffer == NULL || max_chars < 2) {
        return EFI_INVALID_PARAMETER;
    }

    buffer[0] = 0;

    for (;;) {
        UINTN index = 0;
        EFI_INPUT_KEY key;
        EFI_STATUS status;

        /* Wait until a key event is signaled to keep CPU usage low in UTM SE. */
        status = g_bs->WaitForEvent(1, &g_in->WaitForKey, &index);
        if (EFI_ERROR(status)) {
            return status;
        }

        status = g_in->ReadKeyStroke(g_in, &key);
        if (status == EFI_NOT_READY) {
            continue;
        }
        if (EFI_ERROR(status)) {
            return status;
        }

        /* Ignore stray LF right after CR from CRLF serial terminals. */
        if (key.UnicodeChar == L'\n' && g_last_was_cr) {
            g_last_was_cr = FALSE;
            continue;
        }

        if (key.UnicodeChar == L'\r' || key.UnicodeChar == L'\n') {
            g_last_was_cr = (key.UnicodeChar == L'\r');
            console_print(L"\r\n");
            buffer[len] = 0;
            return EFI_SUCCESS;
        }

        g_last_was_cr = FALSE;

        /* Support Backspace (BS 0x08), DEL (0x7F from iOS/serial), and SCAN_DELETE. */
        if (key.UnicodeChar == L'\b' || key.UnicodeChar == 0x007F ||
            key.ScanCode == SCAN_DELETE) {
            if (len > 0) {
                len--;
                buffer[len] = 0;
                console_print(L"\b \b");
            }
            continue;
        }

        /* Ignore non-character special keys (arrows, F-keys, ESC). */
        if (key.ScanCode != SCAN_NULL) {
            continue;
        }

        /* Accept printable ASCII characters. */
        if (key.UnicodeChar >= 0x20 && key.UnicodeChar <= 0x7E) {
            if (len + 1 < max_chars) {
                buffer[len++] = key.UnicodeChar;
                buffer[len] = 0;
                console_print_char(key.UnicodeChar);
            }
        }
    }
}

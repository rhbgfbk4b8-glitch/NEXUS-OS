#ifndef NEXUS_CONSOLE_H
#define NEXUS_CONSOLE_H

#include "uefi.h"

#define NEXUS_DEFAULT_ATTR  EFI_TEXT_ATTR(EFI_LIGHTGRAY, EFI_BLACK)
#define NEXUS_BANNER_ATTR   EFI_TEXT_ATTR(EFI_LIGHTCYAN, EFI_BLACK)
#define NEXUS_TITLE_ATTR    EFI_TEXT_ATTR(EFI_WHITE, EFI_BLACK)
#define NEXUS_PROMPT_ATTR   EFI_TEXT_ATTR(EFI_LIGHTGREEN, EFI_BLACK)
#define NEXUS_WARN_ATTR     EFI_TEXT_ATTR(EFI_YELLOW, EFI_BLACK)
#define NEXUS_ERROR_ATTR    EFI_TEXT_ATTR(EFI_LIGHTRED, EFI_BLACK)

EFI_STATUS console_init(EFI_SYSTEM_TABLE *st);
void console_set_attr(UINTN attr);
void console_clear(void);
void console_print(const CHAR16 *s);
void console_println(const CHAR16 *s);
void console_print_char(CHAR16 c);
void console_print_dec(UINT64 value);
void console_print_hex(UINT64 value, UINTN min_digits);
void console_print_status(EFI_STATUS status);

/* Reads one line from UEFI ConIn using WaitForEvent to avoid busy polling. */
EFI_STATUS console_read_line(CHAR16 *buffer, UINTN max_chars);

#endif /* NEXUS_CONSOLE_H */

#include "shell.h"
#include "console.h"
#include "info.h"
#include "nexus_version.h"
#include "string.h"

static void cmd_help(void) {
    console_set_attr(NEXUS_TITLE_ATTR);
    console_println(L"Available commands:");
    console_set_attr(NEXUS_DEFAULT_ATTR);
    console_println(L"  help   - Show this help message");
    console_println(L"  clear  - Clear the screen");
    console_println(L"  info   - Display NEXUS OS and UEFI firmware information");
    console_println(L"  reboot - Perform a cold reset via UEFI Runtime Services");
}

static void cmd_reboot(EFI_SYSTEM_TABLE *st) {
    if (st == NULL || st->RuntimeServices == NULL || st->RuntimeServices->ResetSystem == NULL) {
        console_set_attr(NEXUS_ERROR_ATTR);
        console_println(L"Error: ResetSystem runtime service unavailable.");
        console_set_attr(NEXUS_DEFAULT_ATTR);
        return;
    }

    console_set_attr(NEXUS_WARN_ATTR);
    console_println(L"Rebooting system...");
    console_set_attr(NEXUS_DEFAULT_ATTR);

    st->RuntimeServices->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);

    /* ResetSystem should not return on working firmware. */
    console_set_attr(NEXUS_ERROR_ATTR);
    console_println(L"Error: Firmware returned from ResetSystem.");
    console_set_attr(NEXUS_DEFAULT_ATTR);
}

EFI_STATUS nexus_shell_run(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE *st) {
    CHAR16 line[NEXUS_CMD_BUF_SIZE];

    for (;;) {
        const CHAR16 *cmd;
        EFI_STATUS status;

        console_set_attr(NEXUS_PROMPT_ATTR);
        console_print(NEXUS_OS_PROMPT);
        console_set_attr(NEXUS_DEFAULT_ATTR);

        status = console_read_line(line, NEXUS_CMD_BUF_SIZE);
        if (EFI_ERROR(status)) {
            console_set_attr(NEXUS_ERROR_ATTR);
            console_print(L"Console input error: ");
            console_print_status(status);
            console_println(L"");
            console_set_attr(NEXUS_DEFAULT_ATTR);
            return status;
        }

        str16_trim_trailing(line);
        cmd = str16_trim_leading(line);

        if (cmd[0] == 0) {
            continue;
        }

        str16_to_lower_ascii((CHAR16 *)cmd);

        if (str16_cmp(cmd, L"help") == 0) {
            cmd_help();
        } else if (str16_cmp(cmd, L"clear") == 0) {
            console_clear();
        } else if (str16_cmp(cmd, L"info") == 0) {
            nexus_print_info(image_handle, st);
        } else if (str16_cmp(cmd, L"reboot") == 0) {
            cmd_reboot(st);
        } else {
            console_set_attr(NEXUS_ERROR_ATTR);
            console_print(L"Unknown command: ");
            console_println(cmd);
            console_set_attr(NEXUS_DEFAULT_ATTR);
            console_println(L"Type 'help' for available commands.");
        }
    }
}

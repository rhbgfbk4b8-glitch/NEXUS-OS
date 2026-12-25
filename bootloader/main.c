#include "uefi.h"
#include "console.h"
#include "info.h"
#include "shell.h"

/*
 * Entry point for BOOTAA64.EFI.
 * Invoked directly by ARM64 UEFI firmware (EDK2 / AAVMF / UTM SE).
 */
EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    EFI_STATUS status;

    if (SystemTable == NULL || SystemTable->Hdr.Signature != EFI_SYSTEM_TABLE_SIGNATURE) {
        return EFI_INVALID_PARAMETER;
    }
    if (SystemTable->BootServices == NULL || SystemTable->RuntimeServices == NULL ||
        SystemTable->ConIn == NULL || SystemTable->ConOut == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    /* Disable the 5-minute UEFI watchdog so the terminal stays alive. */
    (void)SystemTable->BootServices->SetWatchdogTimer(0, 0, 0, NULL);

    status = console_init(SystemTable);
    if (EFI_ERROR(status)) {
        return status;
    }

    console_clear();
    nexus_print_banner(SystemTable);

    return nexus_shell_run(ImageHandle, SystemTable);
}

#include "info.h"
#include "console.h"
#include "nexus_version.h"

static void print_uefi_spec_version(UINT32 revision) {
    UINT32 major = revision >> 16;
    UINT32 minor_raw = revision & 0xFFFFU;
    UINT32 minor = minor_raw / 10U;
    UINT32 patch = minor_raw % 10U;

    console_print_dec((UINT64)major);
    console_print_char(L'.');
    console_print_dec((UINT64)minor);
    if (patch != 0) {
        console_print_char(L'.');
        console_print_dec((UINT64)patch);
    }
}

static const CHAR16 *gop_pixel_format_name(EFI_GRAPHICS_PIXEL_FORMAT fmt) {
    switch (fmt) {
    case PixelRedGreenBlueReserved8BitPerColor:
        return L"RGBX 8-bit";
    case PixelBlueGreenRedReserved8BitPerColor:
        return L"BGRX 8-bit";
    case PixelBitMask:
        return L"BitMask";
    case PixelBltOnly:
        return L"BltOnly (no linear framebuffer)";
    default:
        return L"Unknown";
    }
}

void nexus_print_banner(EFI_SYSTEM_TABLE *st) {
    console_set_attr(NEXUS_BANNER_ATTR);
    console_println(L"========================================");
    console_set_attr(NEXUS_TITLE_ATTR);
    console_print(L"  ");
    console_print(NEXUS_OS_NAME);
    console_print(L" ");
    console_print(NEXUS_OS_VERSION);
    console_print(L" - ");
    console_println(NEXUS_OS_STAGE);
    console_set_attr(NEXUS_DEFAULT_ATTR);
    console_print(L"  Architecture : ");
    console_println(NEXUS_OS_ARCH);

    if (st != NULL) {
        console_print(L"  UEFI Spec    : ");
        print_uefi_spec_version(st->Hdr.Revision);
        console_println(L"");

        console_print(L"  Firmware     : ");
        if (st->FirmwareVendor != NULL) {
            console_print(st->FirmwareVendor);
        } else {
            console_print(L"(unknown)");
        }
        console_print(L" (rev ");
        console_print_hex((UINT64)st->FirmwareRevision, 8);
        console_println(L")");
    }

    console_set_attr(NEXUS_BANNER_ATTR);
    console_println(L"========================================");
    console_set_attr(NEXUS_DEFAULT_ATTR);
    console_println(L"Type 'help' for available commands.");
    console_println(L"");
}

void nexus_print_info(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE *st) {
    EFI_GUID loaded_image_guid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
    EFI_GUID gop_guid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
    EFI_LOADED_IMAGE_PROTOCOL *loaded_image = NULL;
    EFI_GRAPHICS_OUTPUT_PROTOCOL *gop = NULL;
    EFI_STATUS status;

    console_set_attr(NEXUS_TITLE_ATTR);
    console_println(L"--- System Information ---");
    console_set_attr(NEXUS_DEFAULT_ATTR);

    console_print(L"OS Name           : ");
    console_println(NEXUS_OS_NAME);
    console_print(L"Version           : ");
    console_print(NEXUS_OS_VERSION);
    console_print(L" (");
    console_print(NEXUS_OS_STAGE);
    console_println(L")");
    console_print(L"Architecture      : ");
    console_println(NEXUS_OS_ARCH);
    console_print(L"Build Date (UTC)  : ");
    console_println(NEXUS_BUILD_DATE);

    if (st == NULL) {
        console_set_attr(NEXUS_ERROR_ATTR);
        console_println(L"Error: EFI_SYSTEM_TABLE is NULL");
        console_set_attr(NEXUS_DEFAULT_ATTR);
        return;
    }

    console_print(L"UEFI Revision     : ");
    print_uefi_spec_version(st->Hdr.Revision);
    console_print(L" (");
    console_print_hex((UINT64)st->Hdr.Revision, 8);
    console_println(L")");

    console_print(L"Firmware Vendor   : ");
    console_println(st->FirmwareVendor != NULL ? st->FirmwareVendor : L"(null)");

    console_print(L"Firmware Revision : ");
    console_print_hex((UINT64)st->FirmwareRevision, 8);
    console_println(L"");

    console_print(L"SystemTable Addr  : ");
    console_print_hex((UINT64)(UINTN)st, 16);
    console_println(L"");

    console_print(L"BootServices Addr : ");
    console_print_hex((UINT64)(UINTN)st->BootServices, 16);
    console_println(L"");

    console_print(L"RuntimeServ Addr  : ");
    console_print_hex((UINT64)(UINTN)st->RuntimeServices, 16);
    console_println(L"");

    console_print(L"Config Tables     : ");
    console_print_dec((UINT64)st->NumberOfTableEntries);
    console_println(L"");

    if (st->ConOut != NULL && st->ConOut->Mode != NULL) {
        UINTN cols = 0;
        UINTN rows = 0;
        INT32 mode = st->ConOut->Mode->Mode;
        status = st->ConOut->QueryMode(st->ConOut, (UINTN)mode, &cols, &rows);
        console_print(L"Console Mode      : #");
        console_print_dec((UINT64)mode);
        if (!EFI_ERROR(status)) {
            console_print(L" (");
            console_print_dec((UINT64)cols);
            console_print(L"x");
            console_print_dec((UINT64)rows);
            console_println(L")");
        } else {
            console_println(L" (dimensions unavailable)");
        }
    }

    if (st->BootServices != NULL && image_handle != NULL) {
        status = st->BootServices->HandleProtocol(
            image_handle,
            &loaded_image_guid,
            (VOID **)&loaded_image
        );
        if (!EFI_ERROR(status) && loaded_image != NULL) {
            console_print(L"EFI Image Base    : ");
            console_print_hex((UINT64)(UINTN)loaded_image->ImageBase, 16);
            console_println(L"");
            console_print(L"EFI Image Size    : ");
            console_print_dec(loaded_image->ImageSize);
            console_println(L" bytes");
        } else {
            console_print(L"EFI LoadedImage   : unavailable (");
            console_print_status(status);
            console_println(L")");
        }
    }

    if (st->BootServices != NULL) {
        status = st->BootServices->LocateProtocol(
            &gop_guid,
            NULL,
            (VOID **)&gop
        );
        if (!EFI_ERROR(status) && gop != NULL && gop->Mode != NULL && gop->Mode->Info != NULL) {
            EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *info = gop->Mode->Info;
            console_print(L"Graphics (GOP)    : ");
            console_print_dec((UINT64)info->HorizontalResolution);
            console_print(L"x");
            console_print_dec((UINT64)info->VerticalResolution);
            console_print(L", ");
            console_println(gop_pixel_format_name(info->PixelFormat));

            if (info->PixelFormat != PixelBltOnly) {
                console_print(L"Framebuffer Base  : ");
                console_print_hex(gop->Mode->FrameBufferBase, 16);
                console_println(L"");
                console_print(L"Framebuffer Size  : ");
                console_print_dec((UINT64)gop->Mode->FrameBufferSize);
                console_println(L" bytes");
            }
        } else {
            console_println(L"Graphics (GOP)    : not present (text/serial console)");
        }
    }
}

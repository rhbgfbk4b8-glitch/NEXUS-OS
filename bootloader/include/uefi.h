#ifndef NEXUS_UEFI_H
#define NEXUS_UEFI_H

#include <stddef.h>
#include <stdint.h>

/*
 * Calling convention:
 * On AArch64, both UEFI and Microsoft ARM64 use AAPCS64.
 */
#if defined(__aarch64__)
#define EFIAPI
#elif defined(__x86_64__)
#define EFIAPI __attribute__((ms_abi))
#else
#error "Unsupported architecture for NEXUS OS UEFI bootloader"
#endif

/* Basic UEFI types (UEFI Specification 2.10, Table 2.3). */
typedef uint8_t   BOOLEAN;
typedef int64_t   INTN;
typedef uint64_t  UINTN;
typedef int8_t    INT8;
typedef uint8_t   UINT8;
typedef int16_t   INT16;
typedef uint16_t  UINT16;
typedef int32_t   INT32;
typedef uint32_t  UINT32;
typedef int64_t   INT64;
typedef uint64_t  UINT64;
typedef char      CHAR8;
typedef uint16_t  CHAR16;
typedef void      VOID;
typedef UINT64    EFI_PHYSICAL_ADDRESS;
typedef UINT64    EFI_VIRTUAL_ADDRESS;
typedef UINTN     EFI_STATUS;
typedef VOID     *EFI_HANDLE;
typedef VOID     *EFI_EVENT;
typedef UINTN     EFI_TPL;

#ifndef TRUE
#define TRUE  ((BOOLEAN)1)
#endif
#ifndef FALSE
#define FALSE ((BOOLEAN)0)
#endif

/* Status codes. */
#define EFI_ERROR_BIT          (1ULL << 63)
#define EFI_ERROR(status)      (((status) & EFI_ERROR_BIT) != 0)

#define EFI_SUCCESS            0ULL
#define EFI_LOAD_ERROR         (EFI_ERROR_BIT | 1ULL)
#define EFI_INVALID_PARAMETER  (EFI_ERROR_BIT | 2ULL)
#define EFI_UNSUPPORTED        (EFI_ERROR_BIT | 3ULL)
#define EFI_BAD_BUFFER_SIZE    (EFI_ERROR_BIT | 4ULL)
#define EFI_BUFFER_TOO_SMALL   (EFI_ERROR_BIT | 5ULL)
#define EFI_NOT_READY          (EFI_ERROR_BIT | 6ULL)
#define EFI_DEVICE_ERROR       (EFI_ERROR_BIT | 7ULL)
#define EFI_NOT_FOUND          (EFI_ERROR_BIT | 14ULL)

/* Table signatures. */
#define EFI_SYSTEM_TABLE_SIGNATURE      0x5453595320494249ULL /* "IBI SYST" */
#define EFI_BOOT_SERVICES_SIGNATURE     0x56524553544F4F42ULL /* "BOOTSERV" */
#define EFI_RUNTIME_SERVICES_SIGNATURE  0x56524553544E5552ULL /* "RUNTSERV" */

/* Console color attributes (UEFI Spec 12.4). */
#define EFI_BLACK         0x00
#define EFI_BLUE          0x01
#define EFI_GREEN         0x02
#define EFI_CYAN          0x03
#define EFI_RED           0x04
#define EFI_MAGENTA       0x05
#define EFI_BROWN         0x06
#define EFI_LIGHTGRAY     0x07
#define EFI_DARKGRAY      0x08
#define EFI_LIGHTBLUE     0x09
#define EFI_LIGHTGREEN    0x0A
#define EFI_LIGHTCYAN     0x0B
#define EFI_LIGHTRED      0x0C
#define EFI_LIGHTMAGENTA  0x0D
#define EFI_YELLOW        0x0E
#define EFI_WHITE         0x0F

#define EFI_BACKGROUND_BLACK      0x00
#define EFI_BACKGROUND_BLUE       0x10
#define EFI_BACKGROUND_GREEN      0x20
#define EFI_BACKGROUND_CYAN       0x30
#define EFI_BACKGROUND_RED        0x40
#define EFI_BACKGROUND_MAGENTA    0x50
#define EFI_BACKGROUND_BROWN      0x60
#define EFI_BACKGROUND_LIGHTGRAY  0x70

#define EFI_TEXT_ATTR(fg, bg) ((UINTN)((fg) | (bg)))

/* Common scan codes for EFI_INPUT_KEY. */
#define SCAN_NULL   0x0000
#define SCAN_UP     0x0001
#define SCAN_DOWN   0x0002
#define SCAN_RIGHT  0x0003
#define SCAN_LEFT   0x0004
#define SCAN_HOME   0x0005
#define SCAN_END    0x0006
#define SCAN_DELETE 0x0008
#define SCAN_ESC    0x0017

typedef struct {
    UINT32 Data1;
    UINT16 Data2;
    UINT16 Data3;
    UINT8  Data4[8];
} EFI_GUID;

typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize;
    UINT32 CRC32;
    UINT32 Reserved;
} EFI_TABLE_HEADER;

typedef enum {
    EfiResetCold,
    EfiResetWarm,
    EfiResetShutdown,
    EfiResetPlatformSpecific
} EFI_RESET_TYPE;

/* Simple Text Input Protocol. */
typedef struct {
    UINT16 ScanCode;
    CHAR16 UnicodeChar;
} EFI_INPUT_KEY;

typedef struct _EFI_SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_INPUT_RESET)(
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,
    BOOLEAN ExtendedVerification
);

typedef EFI_STATUS (EFIAPI *EFI_INPUT_READ_KEY)(
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,
    EFI_INPUT_KEY *Key
);

struct _EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    EFI_INPUT_RESET    Reset;
    EFI_INPUT_READ_KEY ReadKeyStroke;
    EFI_EVENT          WaitForKey;
};

/* Simple Text Output Protocol. */
typedef struct {
    INT32   MaxMode;
    INT32   Mode;
    INT32   Attribute;
    INT32   CursorColumn;
    INT32   CursorRow;
    BOOLEAN CursorVisible;
} EFI_SIMPLE_TEXT_OUTPUT_MODE;

typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_TEXT_RESET)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    BOOLEAN ExtendedVerification
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_STRING)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    CHAR16 *String
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_TEST_STRING)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    CHAR16 *String
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_QUERY_MODE)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    UINTN ModeNumber,
    UINTN *Columns,
    UINTN *Rows
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_SET_MODE)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    UINTN ModeNumber
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_SET_ATTRIBUTE)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    UINTN Attribute
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_CLEAR_SCREEN)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_SET_CURSOR_POSITION)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    UINTN Column,
    UINTN Row
);

typedef EFI_STATUS (EFIAPI *EFI_TEXT_ENABLE_CURSOR)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    BOOLEAN Visible
);

struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    EFI_TEXT_RESET                Reset;
    EFI_TEXT_STRING               OutputString;
    EFI_TEXT_TEST_STRING          TestString;
    EFI_TEXT_QUERY_MODE           QueryMode;
    EFI_TEXT_SET_MODE             SetMode;
    EFI_TEXT_SET_ATTRIBUTE        SetAttribute;
    EFI_TEXT_CLEAR_SCREEN         ClearScreen;
    EFI_TEXT_SET_CURSOR_POSITION  SetCursorPosition;
    EFI_TEXT_ENABLE_CURSOR        EnableCursor;
    EFI_SIMPLE_TEXT_OUTPUT_MODE  *Mode;
};

/* Boot Services function pointer types used in v0.1. */
typedef EFI_STATUS (EFIAPI *EFI_WAIT_FOR_EVENT)(
    UINTN NumberOfEvents,
    EFI_EVENT *Event,
    UINTN *Index
);

typedef EFI_STATUS (EFIAPI *EFI_HANDLE_PROTOCOL)(
    EFI_HANDLE Handle,
    EFI_GUID *Protocol,
    VOID **Interface
);

typedef EFI_STATUS (EFIAPI *EFI_SET_WATCHDOG_TIMER)(
    UINTN Timeout,
    UINT64 WatchdogCode,
    UINTN DataSize,
    CHAR16 *WatchdogData
);

typedef EFI_STATUS (EFIAPI *EFI_LOCATE_PROTOCOL)(
    EFI_GUID *Protocol,
    VOID *Registration,
    VOID **Interface
);

/* EFI_BOOT_SERVICES (exact UEFI 2.x slot ordering). */
typedef struct {
    EFI_TABLE_HEADER Hdr;

    /* Task Priority Services */
    VOID *RaiseTPL;
    VOID *RestoreTPL;

    /* Memory Services */
    VOID *AllocatePages;
    VOID *FreePages;
    VOID *GetMemoryMap;
    VOID *AllocatePool;
    VOID *FreePool;

    /* Event & Timer Services */
    VOID *CreateEvent;
    VOID *SetTimer;
    EFI_WAIT_FOR_EVENT WaitForEvent;
    VOID *SignalEvent;
    VOID *CloseEvent;
    VOID *CheckEvent;

    /* Protocol Handler Services */
    VOID *InstallProtocolInterface;
    VOID *ReinstallProtocolInterface;
    VOID *UninstallProtocolInterface;
    EFI_HANDLE_PROTOCOL HandleProtocol;
    VOID *Reserved;
    VOID *RegisterProtocolNotify;
    VOID *LocateHandle;
    VOID *LocateDevicePath;
    VOID *InstallConfigurationTable;

    /* Image Services */
    VOID *LoadImage;
    VOID *StartImage;
    VOID *Exit;
    VOID *UnloadImage;
    VOID *ExitBootServices;

    /* Miscellaneous Services */
    VOID *GetNextMonotonicCount;
    VOID *Stall;
    EFI_SET_WATCHDOG_TIMER SetWatchdogTimer;

    /* DriverSupport Services */
    VOID *ConnectController;
    VOID *DisconnectController;

    /* Open and Close Protocol Services */
    VOID *OpenProtocol;
    VOID *CloseProtocol;
    VOID *OpenProtocolInformation;

    /* Library Services */
    VOID *ProtocolsPerHandle;
    VOID *LocateHandleBuffer;
    EFI_LOCATE_PROTOCOL LocateProtocol;
    VOID *InstallMultipleProtocolInterfaces;
    VOID *UninstallMultipleProtocolInterfaces;

    /* 32-bit CRC Services */
    VOID *CalculateCrc32;

    /* Miscellaneous Services (cont.) */
    VOID *CopyMem;
    VOID *SetMem;
    VOID *CreateEventEx;
} EFI_BOOT_SERVICES;

/* Runtime Services function pointer types used in v0.1. */
typedef VOID (EFIAPI *EFI_RESET_SYSTEM)(
    EFI_RESET_TYPE ResetType,
    EFI_STATUS ResetStatus,
    UINTN DataSize,
    VOID *ResetData
);

/* EFI_RUNTIME_SERVICES (exact UEFI 2.x slot ordering). */
typedef struct {
    EFI_TABLE_HEADER Hdr;

    /* Time Services */
    VOID *GetTime;
    VOID *SetTime;
    VOID *GetWakeupTime;
    VOID *SetWakeupTime;

    /* Virtual Memory Services */
    VOID *SetVirtualAddressMap;
    VOID *ConvertPointer;

    /* Variable Services */
    VOID *GetVariable;
    VOID *GetNextVariableName;
    VOID *SetVariable;

    /* Miscellaneous Services */
    VOID *GetNextHighMonotonicCount;
    EFI_RESET_SYSTEM ResetSystem;

    /* UEFI 2.0 Capsule Services */
    VOID *UpdateCapsule;
    VOID *QueryCapsuleCapabilities;

    /* Miscellaneous UEFI 2.0 Service */
    VOID *QueryVariableInfo;
} EFI_RUNTIME_SERVICES;

/* EFI_SYSTEM_TABLE. */
typedef struct {
    EFI_TABLE_HEADER                Hdr;
    CHAR16                         *FirmwareVendor;
    UINT32                          FirmwareRevision;
    EFI_HANDLE                      ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn;
    EFI_HANDLE                      ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE                      StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *StdErr;
    EFI_RUNTIME_SERVICES           *RuntimeServices;
    EFI_BOOT_SERVICES              *BootServices;
    UINTN                           NumberOfTableEntries;
    VOID                           *ConfigurationTable;
} EFI_SYSTEM_TABLE;

/* EFI_LOADED_IMAGE_PROTOCOL. */
#define EFI_LOADED_IMAGE_PROTOCOL_GUID \
    { 0x5B1B31A1, 0x9562, 0x11D2, { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }

typedef struct {
    UINT32            Revision;
    EFI_HANDLE        ParentHandle;
    EFI_SYSTEM_TABLE *SystemTable;
    EFI_HANDLE        DeviceHandle;
    VOID             *FilePath;
    VOID             *Reserved;
    UINT32            LoadOptionsSize;
    VOID             *LoadOptions;
    VOID             *ImageBase;
    UINT64            ImageSize;
    UINT32            ImageCodeType;
    UINT32            ImageDataType;
    VOID             *Unload;
} EFI_LOADED_IMAGE_PROTOCOL;

/* EFI_GRAPHICS_OUTPUT_PROTOCOL. */
#define EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID \
    { 0x9042A9DE, 0x23DC, 0x4A38, { 0x96, 0xFB, 0x7A, 0xDE, 0xD0, 0x80, 0x51, 0x6A } }

typedef enum {
    PixelRedGreenBlueReserved8BitPerColor = 0,
    PixelBlueGreenRedReserved8BitPerColor = 1,
    PixelBitMask = 2,
    PixelBltOnly = 3,
    PixelFormatMax = 4
} EFI_GRAPHICS_PIXEL_FORMAT;

typedef struct {
    UINT32 RedMask;
    UINT32 GreenMask;
    UINT32 BlueMask;
    UINT32 ReservedMask;
} EFI_PIXEL_BITMASK;

typedef struct {
    UINT32                    Version;
    UINT32                    HorizontalResolution;
    UINT32                    VerticalResolution;
    EFI_GRAPHICS_PIXEL_FORMAT PixelFormat;
    EFI_PIXEL_BITMASK         PixelInformation;
    UINT32                    PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef struct {
    UINT32                                MaxMode;
    UINT32                                Mode;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *Info;
    UINTN                                 SizeOfInfo;
    EFI_PHYSICAL_ADDRESS                  FrameBufferBase;
    UINTN                                 FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

typedef struct {
    VOID                              *QueryMode;
    VOID                              *SetMode;
    VOID                              *Blt;
    EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE *Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;

/* Compile-time ABI and layout verification against UEFI 2.x (AArch64). */
_Static_assert(sizeof(UINT8)  == 1, "UINT8 must be 1 byte");
_Static_assert(sizeof(UINT16) == 2, "UINT16 must be 2 bytes");
_Static_assert(sizeof(CHAR16) == 2, "CHAR16 must be 2 bytes");
_Static_assert(sizeof(UINT32) == 4, "UINT32 must be 4 bytes");
_Static_assert(sizeof(UINT64) == 8, "UINT64 must be 8 bytes");
_Static_assert(sizeof(UINTN)  == 8, "UINTN must be 8 bytes");
_Static_assert(sizeof(EFI_TABLE_HEADER) == 24, "EFI_TABLE_HEADER size mismatch");
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, ConIn) == 0x30, "ST.ConIn offset mismatch");
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, ConOut) == 0x40, "ST.ConOut offset mismatch");
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, RuntimeServices) == 0x58, "ST.RuntimeServices offset mismatch");
_Static_assert(__builtin_offsetof(EFI_SYSTEM_TABLE, BootServices) == 0x60, "ST.BootServices offset mismatch");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, WaitForEvent) == 0x60, "BS.WaitForEvent offset mismatch");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, HandleProtocol) == 0x98, "BS.HandleProtocol offset mismatch");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, SetWatchdogTimer) == 0x100, "BS.SetWatchdogTimer offset mismatch");
_Static_assert(__builtin_offsetof(EFI_BOOT_SERVICES, LocateProtocol) == 0x140, "BS.LocateProtocol offset mismatch");
_Static_assert(__builtin_offsetof(EFI_RUNTIME_SERVICES, ResetSystem) == 0x68, "RS.ResetSystem offset mismatch");

#endif /* NEXUS_UEFI_H */

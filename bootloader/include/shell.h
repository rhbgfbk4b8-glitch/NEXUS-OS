#ifndef NEXUS_SHELL_H
#define NEXUS_SHELL_H

#include "uefi.h"

#define NEXUS_CMD_BUF_SIZE 128

EFI_STATUS nexus_shell_run(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE *st);

#endif /* NEXUS_SHELL_H */

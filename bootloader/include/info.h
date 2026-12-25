#ifndef NEXUS_INFO_H
#define NEXUS_INFO_H

#include "uefi.h"

void nexus_print_banner(EFI_SYSTEM_TABLE *st);
void nexus_print_info(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE *st);

#endif /* NEXUS_INFO_H */

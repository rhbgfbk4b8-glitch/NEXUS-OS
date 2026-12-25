#!/usr/bin/env bash
set -euo pipefail

EFI_FILE="${1:-output/BOOTAA64.EFI}"
DISK_IMG="${2:-output/nexus-os-v0.1.img}"
QCOW2_IMG="${3:-output/nexus-os-v0.1.qcow2}"

if [[ ! -f "${EFI_FILE}" ]]; then
    echo "Error: EFI binary not found at ${EFI_FILE}" >&2
    exit 1
fi

OUT_DIR="$(dirname "${DISK_IMG}")"
mkdir -p "${OUT_DIR}"

# 64 MiB GPT disk with a 62 MiB FAT32 EFI System Partition at offset 1 MiB.
# Sector size: 512 bytes.
DISK_SIZE_MB=64
PART_START_SECTOR=2048
PART_SIZE_SECTORS=$(( (DISK_SIZE_MB * 1024 * 1024 / 512) - PART_START_SECTOR - 2048 ))
PART_END_SECTOR=$(( PART_START_SECTOR + PART_SIZE_SECTORS - 1 ))

ESP_IMG="$(mktemp --suffix=.esp.img)"
trap 'rm -f "${ESP_IMG}"' EXIT

# Create FAT32 filesystem image with 1 sector/cluster so cluster count > 65525.
truncate -s $(( PART_SIZE_SECTORS * 512 )) "${ESP_IMG}"
mkfs.fat -F 32 -s 1 -n "NEXUS_EFI" "${ESP_IMG}" >/dev/null

# Populate standard UEFI removable/default boot path.
mmd -i "${ESP_IMG}" ::/EFI
mmd -i "${ESP_IMG}" ::/EFI/BOOT
mcopy -i "${ESP_IMG}" "${EFI_FILE}" ::/EFI/BOOT/BOOTAA64.EFI

# Build GPT disk image without requiring root or loop mounts.
rm -f "${DISK_IMG}" "${QCOW2_IMG}"
truncate -s "${DISK_SIZE_MB}M" "${DISK_IMG}"
sgdisk -Z "${DISK_IMG}" >/dev/null
sgdisk \
    -n "1:${PART_START_SECTOR}:${PART_END_SECTOR}" \
    -t "1:EF00" \
    -c "1:EFI System Partition" \
    "${DISK_IMG}" >/dev/null

# Write FAT32 ESP into partition 1.
dd if="${ESP_IMG}" of="${DISK_IMG}" bs=512 seek="${PART_START_SECTOR}" conv=notrunc status=none

# Also export QCOW2 for optional convenience in UTM SE / QEMU.
if command -v qemu-img >/dev/null 2>&1; then
    qemu-img convert -f raw -O qcow2 "${DISK_IMG}" "${QCOW2_IMG}"
fi

echo "=== Created ${DISK_IMG} (${DISK_SIZE_MB} MiB GPT + FAT32 ESP) ==="
sgdisk -p "${DISK_IMG}"
echo "=== ESP Contents ==="
mdir -i "${ESP_IMG}" -/ ::
if [[ -f "${QCOW2_IMG}" ]]; then
    echo "=== Created ${QCOW2_IMG} ==="
    qemu-img info "${QCOW2_IMG}" | head -n 5
fi

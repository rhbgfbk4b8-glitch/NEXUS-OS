#!/usr/bin/env bash
set -euo pipefail

DISK_IMG="${1:-output/nexus-os-v0.1.img}"
MODE="${2:-serial}"

if [[ ! -f "${DISK_IMG}" ]]; then
    echo "Error: disk image not found at ${DISK_IMG}" >&2
    exit 1
fi

if [[ -f /usr/share/AAVMF/AAVMF_CODE.no-secboot.fd && -f /usr/share/AAVMF/AAVMF_VARS.fd ]]; then
    FW_CODE="/usr/share/AAVMF/AAVMF_CODE.no-secboot.fd"
    FW_VARS_SRC="/usr/share/AAVMF/AAVMF_VARS.fd"
elif [[ -f /usr/share/qemu-efi-aarch64/QEMU_EFI.fd ]]; then
    FW_CODE="/usr/share/qemu-efi-aarch64/QEMU_EFI.fd"
    FW_VARS_SRC=""
else
    echo "Error: AAVMF/QEMU_EFI ARM64 firmware not found." >&2
    exit 1
fi

VARS_TMP=""
cleanup() {
    if [[ -n "${VARS_TMP}" && -f "${VARS_TMP}" ]]; then
        rm -f "${VARS_TMP}"
    fi
}
trap cleanup EXIT

DRIVE_ARGS=(
    -drive "if=virtio,file=${DISK_IMG},format=raw"
)

COMMON_ARGS=(
    -machine virt
    -cpu cortex-a57
    -m 256M
    -net none
    "${DRIVE_ARGS[@]}"
)

if [[ -n "${FW_VARS_SRC}" ]]; then
    VARS_TMP="$(mktemp --suffix=.vars.fd)"
    cp "${FW_VARS_SRC}" "${VARS_TMP}"
    FW_ARGS=(
        -drive "if=pflash,format=raw,readonly=on,file=${FW_CODE}"
        -drive "if=pflash,format=raw,file=${VARS_TMP}"
    )
else
    FW_ARGS=(
        -bios "${FW_CODE}"
    )
fi

if [[ "${MODE}" == "gui" ]]; then
    exec qemu-system-aarch64 "${COMMON_ARGS[@]}" "${FW_ARGS[@]}" \
        -device virtio-gpu-pci \
        -device qemu-xhci \
        -device usb-kbd \
        -serial stdio
else
    exec qemu-system-aarch64 "${COMMON_ARGS[@]}" "${FW_ARGS[@]}" \
        -nographic
fi

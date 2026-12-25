# Kiến trúc NEXUS OS v0.1

## 1. Phạm vi v0.1
Phiên bản **v0.1** chỉ xây dựng **UEFI Terminal** (`BOOTAA64.EFI`):
- Hiển thị tên hệ điều hành (`NEXUS OS`), phiên bản (`v0.1`), kiến trúc và thông tin UEFI thực từ firmware.
- Nhận dữ liệu bàn phím qua `EFI_SIMPLE_TEXT_INPUT_PROTOCOL` (kèm `WaitForEvent` để tiết kiệm CPU trên UTM SE).
- Hiển thị dấu nhắc `NEXUS:/ > `.
- Hỗ trợ 4 lệnh: `help`, `clear`, `info`, `reboot`.

Chưa triển khai trong v0.1: kernel, BootInfo handoff, đọc file từ FAT (cho lệnh `boot`), quản lý RAM, timer/driver riêng, GUI.

## 2. Cấu trúc thư mục
```text
NEXUS-OS/
├── Makefile                    # Quy trình build, image, verify, run, test, clean
├── bootloader/
│   ├── include/
│   │   ├── uefi.h              # Định nghĩa kiểu, GUID, bảng và protocol UEFI 2.x (có _Static_assert offset)
│   │   ├── console.h           # Giao diện I/O terminal UEFI
│   │   ├── info.h              # Banner và đọc thông tin UEFI/GOP/LoadedImage
│   │   └── shell.h             # Trình thông dịch lệnh v0.1
│   ├── main.c                  # Entry point efi_main, kiểm tra bảng UEFI, tắt watchdog
│   ├── console.c               # OutputString, ClearScreen, ReadKeyStroke + WaitForEvent, DEL/CRLF
│   ├── info.c                  # Truy vấn thực từ SystemTable, LoadedImageProtocol, GOP
│   └── shell.c                 # Vòng lặp prompt và thực thi help/clear/info/reboot
├── common/
│   ├── include/
│   │   ├── nexus_version.h     # Tên, phiên bản, prompt, ngày build
│   │   └── string.h            # Hàm bộ nhớ & chuỗi UTF-16 (CHAR16)
│   └── string.c                # Cài đặt freestanding: memcpy, memmove, memset, memcmp, str16_*
├── kernel/                     # Chừa cấu trúc cho các giai đoạn sau (chưa có code)
│   ├── arch/aarch64/
│   ├── core/
│   ├── drivers/
│   ├── console/
│   └── memory/
├── applications/               # Chừa cấu trúc cho giai đoạn ứng dụng
├── scripts/
│   ├── build-image.sh          # Đóng gói GPT 64 MiB + FAT32 ESP + QCOW2
│   └── run-qemu.sh             # Chạy thử trên QEMU ARM64 + AAVMF
├── tests/
│   └── test_qemu.py            # Kiểm thử tự động boot & lệnh qua serial trên QEMU
├── docs/                       # Tài liệu kỹ thuật, hướng dẫn UTM SE, nhật ký lỗi
└── output/                     # BOOTAA64.EFI, nexus-os-v0.1.img, nexus-os-v0.1.qcow2
```

## 3. Cấu trúc ảnh đĩa khởi động
- Tổng kích thước: **64 MiB** (`131072` sector × `512` byte).
- Bảng phân vùng: **GPT**.
- Phân vùng 1:
  - Bắt đầu: sector `2048` (offset `1 MiB`).
  - Kết thúc: sector `129023` (dung lượng `62 MiB`).
  - Mã phân vùng: `EF00` (`EFI System Partition`, GUID `C12A7328-F81F-11D2-BA4B-00A0C93EC93B`).
  - Hệ thống tệp: **FAT32** (`-s 1`, > 65.525 clusters đạt chuẩn FAT32).
  - File boot chuẩn: `/EFI/BOOT/BOOTAA64.EFI`.

## 4. Lộ trình tổng thể
- **v0.1**: UEFI Terminal (`BOOTAA64.EFI`) ← *hiện tại*
- **v0.2**: Kernel Boot (bàn giao từ UEFI sang bare-metal kernel qua `BootInfo`)
- **v0.3**: Recovery Environment (đọc file FAT, lệnh `boot`)
- **v0.4**: Memory Management
- **v0.5**: Hardware Input & Timer
- **v0.6**: Native Shell
- **v0.7**: Text Applications
- **v0.8**: Graphics System
- **v0.9**: Graphical User Interface
- **v1.0**: Mini Operating System hoàn chỉnh

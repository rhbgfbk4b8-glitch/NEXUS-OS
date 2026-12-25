# NEXUS OS

Hệ điều hành mini kiến trúc **ARM64 (AArch64)** hướng tới khả năng khởi động thực tế trên **UTM SE (iOS)**.

## Trạng thái hiện tại: `v0.1` — UEFI Terminal

Phiên bản `v0.1` cung cấp ứng dụng UEFI ARM64 (`BOOTAA64.EFI`) với:
- Hiển thị tên hệ điều hành (`NEXUS OS`), phiên bản (`v0.1`), kiến trúc và thông tin UEFI thực từ firmware.
- Nhận dữ liệu bàn phím qua UEFI `SimpleTextInputProtocol` (dùng `WaitForEvent` tiết kiệm CPU).
- Dấu nhắc lệnh `NEXUS:/ > `.
- Các lệnh hỗ trợ:
  - `help` — Hiển thị danh sách lệnh.
  - `clear` — Xóa màn hình.
  - `info` — Hiển thị thông tin hệ thống, UEFI revision, firmware vendor/revision, địa chỉ các bảng UEFI, console mode, `LoadedImage`, và `GOP` framebuffer (nếu có).
  - `reboot` — Khởi động lại máy (cold reset) qua `RuntimeServices->ResetSystem`.

## Yêu cầu công cụ
- `clang`, `lld-link`, `llvm-readobj`, `make`
- `dosfstools` (`mkfs.fat`), `mtools` (`mmd`, `mcopy`, `mdir`), `gdisk` (`sgdisk`)
- Tùy chọn để kiểm thử: `qemu-system-aarch64`, `qemu-efi-aarch64` (`AAVMF`), `python3`, `qemu-img`

## Build & Kiểm thử
```bash
# Xóa bản build cũ và build lại từ đầu (BOOTAA64.EFI + ảnh đĩa GPT/FAT32 + QCOW2)
make clean && make

# Kiểm tra định dạng PE32+ và bảng phân vùng GPT
make verify

# Chạy kiểm thử tự động trên QEMU ARM64 (Serial + GPU ramfb)
make test

# Chạy tương tác trong terminal
./scripts/run-qemu.sh output/nexus-os-v0.1.img serial
```

## File đầu ra
- `output/BOOTAA64.EFI` — UEFI Application ARM64 (PE32+).
- `output/nexus-os-v0.1.img` — Ảnh đĩa raw GPT 64 MiB với phân vùng ESP FAT32 chứa `/EFI/BOOT/BOOTAA64.EFI`.
- `output/nexus-os-v0.1.qcow2` — Bản nén QCOW2 tiện chuyển sang iPhone/iPad cho UTM SE.

## Tài liệu
- [docs/ENVIRONMENT.md](docs/ENVIRONMENT.md) — Phân tích môi trường và toolchain.
- [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) — Kiến trúc v0.1 và lộ trình dự án.
- [docs/UTM_SE_GUIDE.md](docs/UTM_SE_GUIDE.md) — Hướng dẫn đưa ảnh đĩa vào UTM SE trên iOS.
- [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) — Nhật ký kỹ thuật, lỗi đã phòng ngừa và phạm vi chưa kiểm thử.

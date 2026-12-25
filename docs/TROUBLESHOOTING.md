# Nhật ký kỹ thuật & xử lý lỗi (NEXUS OS v0.1)

## 1. Các vấn đề gặp phải trong giai đoạn thiết lập
| Vấn đề | Nguyên nhân | Cách khắc phục |
|---|---|---|
| Thiếu toolchain UEFI ARM64 và công cụ FAT/QEMU trên môi trường gốc | Ubuntu devbox ban đầu chỉ có `clang`, `gcc` (x86_64), `make`, `python3` | Cài đặt `lld`, `llvm`, `dosfstools`, `mtools`, `gdisk`, `qemu-system-arm`, `qemu-efi-aarch64`, `file` qua `apt-get` |

## 2. Các lỗi tiềm ẩn UEFI ARM64 / UTM SE đã phòng ngừa ngay trong v0.1
| Vấn đề kỹ thuật | Hậu quả nếu bỏ qua | Biện pháp xử lý thực tế trong code |
|---|---|---|
| UEFI Watchdog Timer mặc định 5 phút | Firmware tự động reset máy ảo khi dừng ở prompt | Gọi `BootServices->SetWatchdogTimer(0, 0, 0, NULL)` trong [`efi_main`](file:///home/antigravity/NEXUS-OS/bootloader/main.c) |
| Busy-polling `ReadKeyStroke` | Tốn 100% CPU trên UTM SE (TCG không JIT, nóng máy / hao pin iPhone) | Dùng `BootServices->WaitForEvent(1, &g_in->WaitForKey, &index)` trong [`console_read_line`](file:///home/antigravity/NEXUS-OS/bootloader/console.c) |
| Phím Backspace trên bàn phím iOS / Serial gửi `0x7F` (DEL) thay vì `0x08` (BS) | Không xóa được ký tự khi gõ sai | Xử lý cả `0x0008`, `0x007F`, và `SCAN_DELETE`; đã kiểm thử tự động trong `tests/test_qemu.py` |
| Serial terminal gửi `\r\n` khi nhấn Enter | In ra hai dấu nhắc lệnh liên tiếp | Lưu cờ `g_last_was_cr` để bỏ qua `\n` đi ngay sau `\r` |
| FAT32 từ chối ảnh quá nhỏ | Một số firmware UEFI kén FAT12/FAT16 | Dùng đĩa GPT `64 MiB`, phân vùng ESP `62 MiB` với `mkfs.fat -F 32 -s 1` (> 65.525 clusters chuẩn FAT32) |
| Sai lệch offset struct UEFI / sai GUID | Crash hoặc gọi nhầm hàm firmware | Đặt `_Static_assert` kiểm tra kích thước kiểu dữ liệu và offset của `EFI_SYSTEM_TABLE`, `EFI_BOOT_SERVICES`, `EFI_RUNTIME_SERVICES` trong [`uefi.h`](file:///home/antigravity/NEXUS-OS/bootloader/include/uefi.h); kiểm chứng `GOP` GUID trực tiếp với EDK II trên QEMU (`800x600, BGRX 8-bit`) |
| Thanh ghi nền tảng `x18` và lệnh SIMD/NEON | Có thể phá ngữ cảnh firmware hoặc lỗi exception | Biên dịch với `-ffixed-x18 -mgeneral-regs-only -mno-stack-arg-probe` |

## 3. Hạng mục chưa được kiểm thử (cần người dùng xác nhận trên thiết bị thật)
- Khởi động và nhập lệnh trực tiếp trên **UTM SE (iOS)** bằng bàn phím ảo iOS và bàn phím Bluetooth.
- Hiển thị đồ họa qua **virtio-gpu-pci** / **virtio-ramfb** trong giao diện GUI của UTM SE trên iPhone/iPad (hiện mới kiểm thử `ramfb` + `serial` headless qua QEMU trên Linux).
- Thời gian khởi động thực tế trên CPU di động với chế độ thông dịch (TCG không JIT) của UTM SE.

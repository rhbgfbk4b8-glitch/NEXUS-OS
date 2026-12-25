# Hướng dẫn chạy NEXUS OS v0.1 trên UTM SE (iOS)

## 1. File đầu ra cần chuyển sang iPhone/iPad
Sau khi build trong `NEXUS-OS/output/`, bạn có thể dùng một trong hai file đĩa:
- `nexus-os-v0.1.img` (64 MiB, raw GPT + FAT32 ESP) — khuyến nghị mặc định, phổ biến nhất.
- `nexus-os-v0.1.qcow2` (~584 KiB thực tế, dung lượng ảo 64 MiB) — rất nhẹ để chuyển qua AirDrop / iCloud Drive / Files app!

> Lưu ý: `BOOTAA64.EFI` đã được đặt sẵn bên trong `/EFI/BOOT/BOOTAA64.EFI` của cả hai file ảnh đĩa trên.

## 2. Chuyển file vào iOS
1. Sao chép `nexus-os-v0.1.qcow2` (hoặc `nexus-os-v0.1.img`) vào ứng dụng **Files (Tệp)** trên iPhone/iPad (qua AirDrop, iCloud Drive, hoặc USB/Finder).

## 3. Tạo máy ảo trong UTM SE
1. Mở **UTM SE** trên iOS → nhấn nút **`+`** (Create a New Virtual Machine).
2. Chọn **Emulate** (UTM SE chỉ hỗ trợ giả lập CPU).
3. Chọn **Other**.
4. Ở bước chọn ISO/Boot Image: chọn **Skip ISO boot** (ta sẽ gắn đĩa khởi động trực tiếp).
5. **Hardware**:
   - **Architecture**: `ARM64 (aarch64)`
   - **System**: `QEMU ARM Virtual Machine (alias of virt)` (mặc định của ARM64)
   - **Memory**: `256 MB` (đủ rộng cho UEFI + terminal)
   - **CPU Cores**: `1`
6. **Storage**:
   - Bỏ qua ổ mặc định hoặc xóa ổ trống 64GB sau khi tạo.
7. Mở phần **Settings** (chỉnh sửa máy ảo vừa tạo):
   - **QEMU**:
     - Đảm bảo **UEFI Boot** đang **BẬT (ON)**.
   - **Display**:
     - Chọn `virtio-ramfb` (hoặc `ramfb` / `virtio-gpu-pci`). UTM SE mặc định dùng `virtio-ramfb` — hiển thị văn bản UEFI rất ổn định.
   - **Drives**:
     - Xóa ổ đĩa trống mặc định (nếu có).
     - Nhấn **New...** → **Import** → chọn file `nexus-os-v0.1.qcow2` (hoặc `.img`).
     - Đặt **Interface**: `VirtIO` (nếu thiết bị không boot được, thử đổi sang `NVMe` hoặc `USB`).
   - *(Tùy chọn)* **Serial**:
     - Có thể thêm một thiết bị Serial để xem song song log text hoặc nhập lệnh từ chế độ Terminal thuần trên iPhone.
8. Lưu cấu hình (**Save**).

## 4. Khởi động và kiểm tra trên UTM SE
1. Nhấn nút **Play (Chạy)**.
2. UTM SE sẽ chạy firmware UEFI ARM64 (EDK2/AAVMF) và tự động tìm `\EFI\BOOT\BOOTAA64.EFI`.
3. Kiểm tra các mục sau:
   - Màn hình hiển thị banner **NEXUS OS v0.1**, thông tin `UEFI Spec`, `Firmware`.
   - Xuất hiện dấu nhắc `NEXUS:/ > `.
   - Thử bàn phím ảo/bàn phím Bluetooth:
     - Gõ `help` → Enter
     - Gõ sai rồi nhấn nút **Delete / Backspace** → ký tự bị xóa đúng cách
     - Gõ `info` → Enter (kiểm tra `Graphics (GOP)` và `Framebuffer Base` trên UTM SE)
     - Gõ `clear` → Enter
     - Gõ `reboot` → Enter (máy ảo khởi động lại về banner)

## 5. Nếu UTM SE rơi vào UEFI Shell hoặc Boot Manager
1. Gõ `map -r` trong UEFI Shell để xem danh sách thiết bị (`FS0:`, `BLK0:`...).
2. Nếu thấy `FS0:`, gõ:
   ```text
   FS0:\EFI\BOOT\BOOTAA64.EFI
   ```
3. Nếu không thấy `FS0:`, kiểm tra lại mục **Drives → Interface** (thử `VirtIO`, `NVMe`, hoặc `USB`) và chắc chắn file ảnh đĩa được import đúng định dạng (`qcow2` hoặc `raw`).

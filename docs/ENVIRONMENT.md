# Môi trường phát triển (NEXUS OS v0.1)

## 1. Hệ thống chủ (Host)
- **OS**: Ubuntu 24.04.5 LTS (`x86_64`)
- **Kernel**: Linux `6.18.65`

## 2. Toolchain biên dịch UEFI ARM64
| Công cụ | Phiên bản | Vai trò |
|---|---|---|
| `clang` | 18.1.3 | Biên dịch C → COFF AArch64 (`-target aarch64-unknown-windows`) |
| `lld-link` | 18.1.3 | Link trực tiếp thành PE32+ EFI Application (`/subsystem:efi_application /machine:arm64`) |
| `llvm-readobj` / `llvm-objdump` | 18.1.3 | Kiểm tra PE32+ header, sections, relocations, disassembly |
| `make` | 4.3 | Tự động hóa build |
| `python3` | 3.12.16 | Chạy kiểm thử tự động trên QEMU |

### Vì sao chọn `clang` + `lld-link` thay vì `gcc` + `gnu-efi`?
- `clang` hỗ trợ sẵn target `aarch64-unknown-windows` (AAPCS64, `wchar_t` 16-bit UTF-16LE tương thích trực tiếp `CHAR16` của UEFI).
- `lld-link` tạo thẳng PE32+ chuẩn (`IMAGE_FILE_MACHINE_ARM64 = 0xAA64`, `IMAGE_SUBSYSTEM_EFI_APPLICATION = 10`) kèm bảng `.reloc` hợp lệ, **không cần** thủ thuật chuyển đổi ELF → PE hoặc linker script phức tạp.
- Kết hợp `-ffreestanding -fno-builtin -fno-stack-protector -mno-stack-arg-probe -fshort-wchar -ffixed-x18 -mgeneral-regs-only` giúp:
  - Không phụ thuộc Windows SDK hay C runtime.
  - Không chạm vào thanh ghi `x18` (platform register có thể được firmware sử dụng).
  - Không vô tình sinh lệnh NEON/SIMD khi firmware chưa bật/quản lý ngữ cảnh FP.
  - Không phát sinh gọi `__chkstk` từ compiler.

## 3. Công cụ đóng gói đĩa FAT / ESP
| Công cụ | Vai trò |
|---|---|
| `mkfs.fat` (`dosfstools`) | Định dạng phân vùng FAT32 (`-F 32 -s 1`) |
| `mmd`, `mcopy`, `mdir` (`mtools`) | Tạo thư mục `/EFI/BOOT`, chép và kiểm tra `BOOTAA64.EFI` không cần `root`/`mount` |
| `sgdisk` (`gdisk`) | Tạo bảng phân vùng GPT với mã kiểu `EF00` (EFI System Partition) |
| `qemu-img` | Xuất thêm bản nén `QCOW2` |

## 4. Môi trường kiểm thử giả lập
| Công cụ | Phiên bản / Đường dẫn |
|---|---|
| `qemu-system-aarch64` | 8.2.2 (`-machine virt -cpu cortex-a57 -m 256M`) |
| Firmware UEFI | `/usr/share/AAVMF/AAVMF_CODE.no-secboot.fd` + `AAVMF_VARS.fd` (dự phòng: `/usr/share/qemu-efi-aarch64/QEMU_EFI.fd`) |

> Lưu ý: Kiểm thử trên QEMU không thay thế hoàn toàn việc kiểm thử trực tiếp trên **UTM SE (iOS)** do khác biệt về cấu hình thiết bị mặc định, chế độ hiển thị và bàn phím ảo trên iOS.

CC       := clang
LD       := lld-link
OBJDUMP  := llvm-objdump
READOBJ  := llvm-readobj

BUILD_DIR  := build
OUTPUT_DIR := output
EFI_TARGET := $(OUTPUT_DIR)/BOOTAA64.EFI
DISK_IMG   := $(OUTPUT_DIR)/nexus-os-v0.1.img
QCOW2_IMG  := $(OUTPUT_DIR)/nexus-os-v0.1.qcow2

BUILD_DATE := $(shell date -u +"%Y-%m-%d %H:%M:%S")

INCLUDES := \
	-Icommon/include \
	-Ibootloader/include

CFLAGS := \
	-target aarch64-unknown-windows \
	-std=c11 \
	-ffreestanding \
	-fno-builtin \
	-fno-strict-aliasing \
	-fno-stack-protector \
	-mno-stack-arg-probe \
	-fshort-wchar \
	-ffixed-x18 \
	-mgeneral-regs-only \
	-O2 \
	-Wall -Wextra -Werror \
	-DNEXUS_BUILD_DATE="L\"$(BUILD_DATE)\"" \
	$(INCLUDES)

LDFLAGS := \
	/subsystem:efi_application \
	/entry:efi_main \
	/machine:arm64 \
	/nodefaultlib \
	/base:0 \
	/opt:ref \
	/opt:icf

SRCS := \
	common/string.c \
	bootloader/console.c \
	bootloader/info.c \
	bootloader/shell.c \
	bootloader/main.c

OBJS := $(patsubst %.c,$(BUILD_DIR)/%.obj,$(SRCS))

.PHONY: all efi image verify run test clean

all: efi image

efi: $(EFI_TARGET)

$(BUILD_DIR)/%.obj: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(EFI_TARGET): $(OBJS)
	@mkdir -p $(OUTPUT_DIR)
	$(LD) $(LDFLAGS) /out:$@ $(OBJS)

image: $(EFI_TARGET)
	./scripts/build-image.sh $(EFI_TARGET) $(DISK_IMG) $(QCOW2_IMG)

verify: $(EFI_TARGET) $(DISK_IMG)
	@echo "=== File Type ==="
	file $(EFI_TARGET)
	@echo "=== PE32+ Headers ==="
	$(READOBJ) --file-headers --sections $(EFI_TARGET) | head -n 65
	@echo "=== Image Layout ==="
	sgdisk -p $(DISK_IMG)

run: image
	./scripts/run-qemu.sh $(DISK_IMG)

test: image
	python3 tests/test_qemu.py $(DISK_IMG)

clean:
	rm -rf $(BUILD_DIR) $(OUTPUT_DIR)/*

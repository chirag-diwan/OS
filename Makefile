.PHONY: build iso run clean run-monitor debug

CC := x86_64-elf-gcc
LD := x86_64-elf-ld

BUILD_DIR := build
ISO_DIR := iso
OUT_DIR := $(ISO_DIR)/boot

C_SOURCES := $(wildcard src/*.c)
ASM_SOURCES := $(wildcard src/*.s)

C_OBJECTS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
ASM_OBJECTS := $(patsubst src/%.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))

OBJECTS := $(C_OBJECTS) $(ASM_OBJECTS)

TARGET := $(BUILD_DIR)/kernel
LINKER_SCRIPT := linker.ld

CFLAGS :=  -g \
					-m64\
					-ffreestanding \
					-fno-stack-protector \
					-fno-PIE \
					-mno-sse \
					-mno-sse2 \
					-mno-avx \
					-mno-red-zone 


ASMFLAGS := \
						-m64

LDFLAGS := \
					 -T $(LINKER_SCRIPT) \
					 -n\
					 -m elf_x86_64\
					 -nostdlib \
					 -no-pie

build: $(TARGET)
	grub-mkrescue -o bootable.iso $(ISO_DIR)

$(TARGET): $(OBJECTS)
	mkdir -p $(BUILD_DIR) $(OUT_DIR)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@
	cp $@ $(OUT_DIR)/kernel

$(BUILD_DIR)/%.o: src/%.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: src/%.s
	mkdir -p $(BUILD_DIR)
	$(CC) $(ASMFLAGS) -c $< -o $@

run: build
	qemu-system-x86_64 -m 64M -cdrom bootable.iso -device virtio-gpu-pci

run-monitor: build
	qemu-system-x86_64 -m 64M -cdrom bootable.iso -monitor stdio

debug:build
	qemu-system-x86_64 -m 64M -cdrom bootable.iso -device virtio-gpu-pci -S -s &
	gdb build/kernel

clean:
	rm -rf $(BUILD_DIR) bootable.iso

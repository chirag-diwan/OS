.PHONY: all build iso run clean run-monitor debug

# Cross compiler
CC  := x86_64-elf-gcc
CXX := x86_64-elf-g++
LD  := x86_64-elf-ld

# Directories
BUILD_DIR := build
ISO_DIR   := iso
OUT_DIR   := $(ISO_DIR)/boot

# Sources
C_SOURCES   := $(shell find src -type f -name '*.c')
CPP_SOURCES := $(shell find src -type f -name '*.cpp')
ASM_SOURCES := $(shell find src -type f -name '*.s')

# Objects
C_OBJECTS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
CPP_OBJECTS := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(CPP_SOURCES))
ASM_OBJECTS := $(patsubst src/%.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))

OBJECTS := $(C_OBJECTS) $(CPP_OBJECTS) $(ASM_OBJECTS)

# Output
TARGET := $(BUILD_DIR)/kernel
ISO    := bootable.iso

# Linker script
LINKER_SCRIPT := linker.ld

# Compiler flags
COMMON_FLAGS := \
	-g \
	-m64 \
	-ffreestanding \
	-fno-stack-protector \
	-fno-PIE \
	-mno-sse \
	-mno-sse2 \
	-mno-avx \
	-mno-red-zone

CFLAGS := $(COMMON_FLAGS)
CXXFLAGS := $(COMMON_FLAGS)

# Assembly flags
ASMFLAGS := -m64

# Linker flags
LDFLAGS := \
	-T $(LINKER_SCRIPT) \
	-n \
	-m elf_x86_64 \
	-nostdlib \
	-no-pie

# Default target
all: build

# Build kernel and ISO
build: $(ISO)

# Create bootable ISO
$(ISO): $(TARGET)
	mkdir -p $(OUT_DIR)
	cp $(TARGET) $(OUT_DIR)/kernel
	grub-mkrescue -o $@ $(ISO_DIR)

# Link kernel
$(TARGET): $(OBJECTS) $(LINKER_SCRIPT)
	mkdir -p $(BUILD_DIR)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

# Compile C
$(BUILD_DIR)/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C++
$(BUILD_DIR)/%.o: src/%.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Assemble
$(BUILD_DIR)/%.o: src/%.s
	mkdir -p $(dir $@)
	$(CC) $(ASMFLAGS) -c $< -o $@

# Run kernel
run: build
	qemu-system-x86_64 \
		-m 64M \
		-cdrom $(ISO) \
		-device virtio-gpu-pci

# Run with QEMU monitor
run-monitor: build
	qemu-system-x86_64 \
		-m 64M \
		-cdrom $(ISO) \
		-monitor stdio

# Run QEMU waiting for GDB
debug: build
	qemu-system-x86_64 \
		-m 64M \
		-cdrom $(ISO) \
		-device virtio-gpu-pci \
		-S \
		-s &
	gf2 ./build/kernel

# Clean build files
clean:
	rm -rf $(BUILD_DIR) $(ISO)

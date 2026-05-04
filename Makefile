SHELL := /bin/bash
CC    := i686-elf-gcc
AS    := nasm
QEMU  := qemu-system-i386

BUILD_DIR  := build
KERNEL     := myos.elf
DISK_IMAGE := disk.img

CFLAGS  := -ffreestanding -O2 -Wall -Wextra -fno-builtin -fno-stack-protector -fno-omit-frame-pointer -m32 -Iinclude
ASFLAGS := -f elf32
LDFLAGS := -T linker.ld -ffreestanding -O2 -nostdlib -m32

# ── Sources ──────────────────────────────────────────────
SRCS_C   := $(shell find src -name '*.c'   | sort)
SRCS_ASM := $(shell find src/as -name '*.asm' | sort)

# ── Objects ──────────────────────────────────────────────
OBJS_C   := $(patsubst src/%.c,  $(BUILD_DIR)/%.o, $(SRCS_C))
OBJS_ASM := $(patsubst src/as/%.asm, $(BUILD_DIR)/as/%.o, $(SRCS_ASM))

OBJS := $(OBJS_C) $(OBJS_ASM)

# ── Targets ──────────────────────────────────────────────
.PHONY: all run clean

all: $(KERNEL)

$(KERNEL): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ -lgcc

# ── C files ──────────────────────────────────────────────
$(BUILD_DIR)/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# ── ASM files (src/as/) ──────────────────────────────────
$(BUILD_DIR)/as/%.o: src/as/%.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

# ── Run ──────────────────────────────────────────────────
run:
	$(QEMU) -drive format=raw,file=$(DISK_IMAGE)

# ── Clean ────────────────────────────────────────────────
clean:
	rm -rf $(BUILD_DIR) $(KERNEL)

# WIP, everything should be changed
# PLEASE, update this file every time you adding new scripts!!
#
# Shina kernel, a unix-like kernel, written in C.

MAIN_VERSION = 0
PATCH_VERSION = 1
EXTRA_VERSION = 0

NAME := shina.bin
ISO := shina.iso

SRC_DIR := src
BUILD_DIR := build
ISO_DIR := $(BUILD_DIR)/isodir

CC := clang
AS := nasm
LD := ld
GRUB_MKRESCUE := grub-mkrescue
QEMU := qemu-system-i386

CFLAGS := -m32 -std=gnu99 -ffreestanding -O2 -Wall -Wextra -fno-exceptions -fno-stack-protector
ASFLAGS := -f elf32
LDFLAGS := -m elf_i386 -T $(SRC_DIR)/linker.ld -nostdlib

C_SOURCES := $(shell find $(SRC_DIR) -name '*.c' 2>/dev/null)
ASM_SOURCES := $(shell find $(SRC_DIR) -name '*.asm' 2>/dev/null)

OBJS := $(patsubst $(SRC_DIR)/%, $(BUILD_DIR)/%.o, $(C_SOURCES) $(ASM_SOURCES))

.PHONY: all iso run clean

all: $(BUILD_DIR)/$(NAME)

$(BUILD_DIR)/$(NAME): $(OBJS)
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/%.c.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.asm.o: $(SRC_DIR)/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

iso: $(BUILD_DIR)/$(NAME)
	@mkdir -p $(ISO_DIR)/boot/grub
	cp $(BUILD_DIR)/$(NAME) $(ISO_DIR)/boot/$(NAME)
	cp $(SRC_DIR)/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	$(GRUB_MKRESCUE) -o $(BUILD_DIR)/$(ISO) $(ISO_DIR)

run: iso
	$(QEMU) -cdrom $(BUILD_DIR)/$(ISO)

clean:
	rm -rf $(BUILD_DIR)


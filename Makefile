CROSS ?= i686-elf-
CC := $(CROSS)gcc
LD := $(CROSS)ld

BUILD := build
ISO_ROOT := $(BUILD)/iso
KERNEL := $(BUILD)/nexus.elf
ISO := $(BUILD)/nexus.iso

CFLAGS := -m32 -std=gnu11 -O2 -Wall -Wextra -Werror \
          -ffreestanding -fno-stack-protector -fno-pie \
          -fno-pic -fno-builtin -fno-asynchronous-unwind-tables \
          -fno-unwind-tables -Ikernel/include
ASFLAGS := -m32 -ffreestanding -fno-pie -fno-pic
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib

C_SOURCES := kernel/kernel.c kernel/terminal.c kernel/keyboard.c
OBJECTS := $(patsubst %.c,$(BUILD)/%.o,$(C_SOURCES)) $(BUILD)/boot/boot.o

.PHONY: all iso clean run check-tools

all: $(KERNEL)

iso: $(ISO)

$(BUILD)/boot/boot.o: boot/boot.S
	@mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD)/kernel/%.o: kernel/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)
	grub-file --is-x86-multiboot $@

$(ISO): $(KERNEL) boot/grub.cfg
	mkdir -p $(ISO_ROOT)/boot/grub
	cp $(KERNEL) $(ISO_ROOT)/boot/nexus.elf
	cp boot/grub.cfg $(ISO_ROOT)/boot/grub/grub.cfg
	grub-mkrescue -o $@ $(ISO_ROOT)

check-tools:
	@command -v $(CC) >/dev/null || (echo "Missing compiler: $(CC)"; exit 1)
	@command -v $(LD) >/dev/null || (echo "Missing linker: $(LD)"; exit 1)
	@command -v grub-file >/dev/null || (echo "Missing grub-file"; exit 1)
	@command -v grub-mkrescue >/dev/null || (echo "Missing grub-mkrescue"; exit 1)

run: $(ISO)
	qemu-system-i386 -cdrom $(ISO)

clean:
	rm -rf $(BUILD)

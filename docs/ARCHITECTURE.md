# NEXUS OS Architecture

## Current boot path

1. BIOS starts the GRUB bootloader.
2. GRUB loads the ELF kernel using the Multiboot v1 protocol.
3. The assembly entry point installs a 16 KiB stack.
4. The entry point passes the Multiboot magic value and information pointer to `kernel_main`.
5. The kernel initializes VGA text output and validates the boot signature.
6. The kernel enters a polling loop for PS/2 keyboard input.

## Current kernel components

- `boot/boot.S`: Multiboot header and x86 entry point.
- `kernel/kernel.c`: kernel initialization and main loop.
- `kernel/terminal.c`: VGA text-mode output, scrolling, and cursor.
- `kernel/keyboard.c`: polling PS/2 keyboard input and a small command interpreter.
- `kernel/include/nexus/io.h`: x86 port I/O primitives.

## Current shell commands

- `help`
- `clear`
- `about`
- `echo <text>`

## Not implemented yet

Physical memory management, paging, GDT/IDT setup, interrupt-driven input, multitasking, storage drivers, a filesystem, userspace isolation, and native executable loading are future work. The current kernel is an early bootable foundation, not a complete general-purpose operating system.

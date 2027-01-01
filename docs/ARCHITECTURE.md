# NEXUS OS Architecture

## Project status

NEXUS OS is an experimental 32-bit x86 operating-system project. The repository contains an early bootable kernel foundation and initial hardware-enumeration code. It is not yet a general-purpose OS, and planned features must not be described as implemented until they are built and tested.

## Boot path

1. BIOS starts GRUB.
2. GRUB loads the ELF kernel through the Multiboot v1 protocol.
3. The assembly entry point establishes the kernel stack and transfers control to `kernel_main`.
4. The kernel initializes terminal output and validates the Multiboot boot signature.
5. The kernel initializes the GDT and interrupt-controller/IDT support.
6. The PIT timer is configured, keyboard IRQ handling is installed, and PCI enumeration is started.
7. The kernel enters its main input loop and shell.

## Current kernel components

- `boot/boot.S`: Multiboot header and x86 kernel entry point.
- `boot/gdt_flush.S`: loads the GDT and reloads segment registers.
- `boot/interrupts.S`: interrupt/IRQ entry stubs and common dispatch path.
- `boot/grub.cfg`: GRUB menu configuration.
- `kernel/kernel.c`: kernel initialization and main loop.
- `kernel/terminal.c`: VGA text terminal.
- `kernel/keyboard.c`: PS/2 keyboard input and early shell command handling.
- `kernel/gdt.c`: Global Descriptor Table setup.
- `kernel/interrupts.c`: IDT/PIC setup and IRQ dispatch.
- `kernel/timer.c`: Programmable Interval Timer setup.
- `kernel/pci.c`: basic PCI configuration-space enumeration.
- `kernel/include/nexus/io.h`: x86 port-I/O helpers, including PCI configuration access.
- `kernel/include/nexus/*.h`: public kernel component interfaces.

## PCI hardware enumeration

The current PCI code uses legacy PCI configuration mechanism #1 (ports CF8/CFC) to enumerate buses, devices, and functions and read basic identification/class information. It reports devices with the PCI network-controller class code.

This is hardware enumeration only. It does not initialize a network adapter, load a driver or firmware, configure DMA/BAR resources, or provide Ethernet/Wi-Fi connectivity. Some wireless devices may not be identifiable solely by the generic network class code. PCIe ECAM/ACPI support and a broader device-ID/driver matching system are future work.

## Current shell commands

- `help`
- `clear`
- `about`
- `echo <text>`

The shell is an early kernel-level command interpreter, not yet a userspace process environment.

## Planned subsystems

The following are not complete and must not be treated as working OS features:

- physical memory management and paging;
- robust CPU exception handling and full interrupt coverage;
- storage controllers and persistent block-device I/O;
- filesystem and VFS;
- process isolation, multitasking, and userspace executable loading;
- complete device-driver framework and firmware loading;
- Ethernet and Wi-Fi drivers;
- network stack (ARP, IPv4, DHCP, DNS, TCP, TLS/HTTPS);
- graphical environment and web browser;
- native package manager and package database.

## Package manager direction

The intended `nexus` command-line interface is documented in [CLI_SPEC.md](CLI_SPEC.md). That file is a design specification, not an implementation claim. Package installation depends on persistent storage, a filesystem, a package database, and working network/security services. Debian `.deb` support is explicitly out of scope.

## Build

The repository's Makefile builds the 32-bit kernel and ISO target. The GitHub Actions workflow is intended to build and validate the Multiboot kernel and publish the ISO as a workflow artifact. A successful CI build validates compilation and packaging only; it does not prove that all hardware drivers or OS features work on physical machines.

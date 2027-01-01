# NEXUS OS
*//made with chatgpt, directed and tested by: eewooouriyo*

*// i made this only for fun*

**An independent operating system built from scratch.**

NEXUS OS is an experimental 32-bit x86 operating system developed in C and Assembly. Its goal is to provide a custom kernel, native system components, and a standalone bootable ISO.

## Project Goals

- [ ] Custom kernel architecture
- [ ] GRUB bootloader integration
- [ ] Hardware interrupts and CPU management
- [ ] Physical and virtual memory management
- [ ] Process management and scheduling
- [ ] Native filesystem
- [ ] Hardware drivers
- [ ] Interactive command-line shell
- [ ] Native applications
- [ ] Bootable ISO image

## Technology Stack

| Technology | Purpose |
|---|---|
| C | Kernel and system components |
| x86 Assembly | Low-level hardware operations |
| GRUB | Bootloader |
| GCC Cross Compiler | Kernel compilation |
| NASM | Assembly compilation |
| Make | Build automation |
| xorriso | ISO generation |

## Architecture

NEXUS OS targets the **32-bit x86 architecture**, initially using BIOS boot through GRUB.

## Building

The project requires:

- An i686-elf GCC cross-compiler
- NASM
- GNU Make
- GRUB utilities
- xorriso

Build instructions will be documented as the build system is implemented.

## Running

The intended output is a bootable ISO image, suitable for testing in virtual machines or compatible hardware.

## Development Status

**Early development.**

NEXUS OS is under active development. Features listed above are project goals and should not be considered implemented until they are completed and tested.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.

## Authors

**eewooouriyo**

*//and ChatGPT*

## Contributors

none

---

*Built from scratch. Designed to evolve.*

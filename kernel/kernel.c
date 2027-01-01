#include <nexus/gdt.h>
#include <nexus/interrupts.h>
#include <nexus/keyboard.h>
#include <nexus/pci.h>
#include <nexus/terminal.h>
#include <nexus/timer.h>
#include <stdint.h>

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002u

void kernel_main(uint32_t magic, uint32_t multiboot_info)
{
    (void)multiboot_info;
    __asm__ volatile ("cli");

    terminal_initialize();
    terminal_set_color(11, 0);
    terminal_writeline("NEXUS OS");
    terminal_set_color(7, 0);
    terminal_writeline("Independent 32-bit x86 operating system");
    terminal_writeline("Booted through GRUB / Multiboot v1.");
    terminal_writeline("");

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        terminal_set_color(12, 0);
        terminal_writeline("ERROR: invalid Multiboot boot signature.");
        terminal_set_color(7, 0);
        for (;;)
            __asm__ volatile ("cli; hlt");
    }

    gdt_initialize();
    interrupts_initialize();
    timer_initialize(100);
    keyboard_initialize();
    pci_initialize();

    terminal_writeline("GDT: initialized");
    terminal_writeline("IDT/PIC: initialized");
    terminal_writeline("PIT: 100 Hz");
    terminal_writeline("PS/2 keyboard: IRQ1 enabled");
    terminal_writeline("PCI: automatic hardware enumeration completed");
    terminal_writeline("Type 'help' to see available commands.");
    terminal_writeline("");

    terminal_set_color(10, 0);
    terminal_write("nexus");
    terminal_set_color(15, 0);
    terminal_write("> ");

    __asm__ volatile ("sti");
    for (;;)
        __asm__ volatile ("hlt");
}

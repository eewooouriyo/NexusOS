#include <nexus/terminal.h>
#include <stdint.h>

extern void keyboard_poll(void);

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002u

void kernel_main(uint32_t magic, uint32_t multiboot_info)
{
    (void)multiboot_info;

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

    terminal_writeline("Kernel initialization complete.");
    terminal_writeline("Type 'help' to see available commands.");
    terminal_writeline("");

    terminal_set_color(10, 0);
    terminal_write("nexus");
    terminal_set_color(15, 0);
    terminal_write("> ");

    /* Interrupts are not configured yet: keep polling the keyboard. */
    for (;;) {
        keyboard_poll();
        __asm__ volatile ("pause");
    }
}

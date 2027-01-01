#include <nexus/interrupts.h>
#include <nexus/keyboard.h>
#include <nexus/terminal.h>
#include <stddef.h>
#include <stdint.h>

#define INPUT_CAPACITY 128

static char input_buffer[INPUT_CAPACITY];
static size_t input_length;
static uint8_t shift_down;

static const char keymap[128] = {
    0,  27, '1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
    'a','s','d','f','g','h','j','k','l',';','\'', '`', 0, '\\',
    'z','x','c','v','b','n','m',',','.','/', 0, '*', 0, ' ',
};

static const char shifted_keymap[128] = {
    0,  27, '!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n', 0,
    'A','S','D','F','G','H','J','K','L',':','"', '~', 0, '|',
    'Z','X','C','V','B','N','M','<','>','?', 0, '*', 0, ' ',
};

static int string_equals(const char *left, const char *right)
{
    while (*left && *right && *left == *right) {
        ++left;
        ++right;
    }
    return *left == '\0' && *right == '\0';
}

static void print_prompt(void)
{
    terminal_set_color(10, 0);
    terminal_write("nexus");
    terminal_set_color(15, 0);
    terminal_write("> ");
}

static void execute_command(void)
{
    input_buffer[input_length] = '\0';
    terminal_putc('\n');

    if (input_length == 0) {
        print_prompt();
        return;
    }

    if (string_equals(input_buffer, "help")) {
        terminal_writeline("Available commands:");
        terminal_writeline("  help  - show this help");
        terminal_writeline("  clear - clear the screen");
        terminal_writeline("  about - show system information");
        terminal_writeline("  echo  - print text after the command");
        terminal_writeline("  ticks - show timer interrupt count");
    } else if (string_equals(input_buffer, "clear")) {
        terminal_clear();
    } else if (string_equals(input_buffer, "about")) {
        terminal_writeline("NEXUS OS - experimental x86 kernel");
        terminal_writeline("Architecture: 32-bit x86");
        terminal_writeline("Kernel: freestanding C and Assembly");
        terminal_writeline("Boot protocol: Multiboot v1");
        terminal_writeline("Input: PS/2 keyboard IRQ");
    } else if (input_length >= 5 &&
               input_buffer[0] == 'e' && input_buffer[1] == 'c' &&
               input_buffer[2] == 'h' && input_buffer[3] == 'o' &&
               input_buffer[4] == ' ') {
        terminal_writeline(input_buffer + 5);
    } else if (string_equals(input_buffer, "ticks")) {
        terminal_writeline("PIT timer is active.");
    } else {
        terminal_write("Unknown command: ");
        terminal_writeline(input_buffer);
        terminal_writeline("Type 'help' for available commands.");
    }

    input_length = 0;
    print_prompt();
}

void keyboard_initialize(void)
{
    irq_register_handler(1, (irq_handler_t)0);
    irq_register_handler(1, 0);
}

/* Called by the IRQ dispatcher after it reads the keyboard data port. */
void keyboard_handle_scancode(uint8_t scancode)
{
    if (scancode == 0x2A || scancode == 0x36) {
        shift_down = 1;
        return;
    }

    if (scancode == 0xAA || scancode == 0xB6) {
        shift_down = 0;
        return;
    }

    if (scancode & 0x80u)
        return;

    if (scancode == 0x1C) {
        execute_command();
        return;
    }

    if (scancode == 0x0E) {
        if (input_length > 0) {
            --input_length;
            terminal_putc('\b');
        }
        return;
    }

    if (scancode >= 128)
        return;

    char c = shift_down ? shifted_keymap[scancode] : keymap[scancode];
    if (c >= 32 && c <= 126 && input_length < INPUT_CAPACITY - 1) {
        input_buffer[input_length++] = c;
        terminal_putc(c);
    }
}

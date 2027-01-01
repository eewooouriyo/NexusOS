#include <nexus/terminal.h>

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((volatile uint16_t *)0xB8000)

static size_t terminal_row;
static size_t terminal_column;
static uint8_t terminal_color;
static volatile uint16_t *const terminal_buffer = VGA_MEMORY;

static uint8_t make_color(uint8_t foreground, uint8_t background)
{
    return (uint8_t)(foreground | (background << 4));
}

static uint16_t make_entry(char c, uint8_t color)
{
    return (uint16_t)(uint8_t)c | ((uint16_t)color << 8);
}

static void move_cursor(void)
{
    uint16_t position = (uint16_t)(terminal_row * VGA_WIDTH + terminal_column);
    __asm__ volatile ("outb %0, $0x3D4" : : "a"((uint8_t)0x0F));
    __asm__ volatile ("outb %0, $0x3D5" : : "a"((uint8_t)(position & 0xFF)));
    __asm__ volatile ("outb %0, $0x3D4" : : "a"((uint8_t)0x0E));
    __asm__ volatile ("outb %0, $0x3D5" : : "a"((uint8_t)(position >> 8)));
}

static void scroll_if_needed(void)
{
    if (terminal_row < VGA_HEIGHT)
        return;

    for (size_t row = 1; row < VGA_HEIGHT; ++row) {
        for (size_t column = 0; column < VGA_WIDTH; ++column) {
            terminal_buffer[(row - 1) * VGA_WIDTH + column] =
                terminal_buffer[row * VGA_WIDTH + column];
        }
    }

    for (size_t column = 0; column < VGA_WIDTH; ++column)
        terminal_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + column] =
            make_entry(' ', terminal_color);

    terminal_row = VGA_HEIGHT - 1;
}

void terminal_set_color(uint8_t foreground, uint8_t background)
{
    terminal_color = make_color(foreground, background);
}

void terminal_clear(void)
{
    for (size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; ++i)
        terminal_buffer[i] = make_entry(' ', terminal_color);

    terminal_row = 0;
    terminal_column = 0;
    move_cursor();
}

void terminal_initialize(void)
{
    terminal_set_color(15, 0);
    terminal_clear();
}

void terminal_putc(char c)
{
    if (c == '\n') {
        terminal_column = 0;
        ++terminal_row;
    } else if (c == '\r') {
        terminal_column = 0;
    } else if (c == '\b') {
        if (terminal_column > 0) {
            --terminal_column;
            terminal_buffer[terminal_row * VGA_WIDTH + terminal_column] =
                make_entry(' ', terminal_color);
        }
    } else {
        terminal_buffer[terminal_row * VGA_WIDTH + terminal_column] =
            make_entry(c, terminal_color);

        if (++terminal_column == VGA_WIDTH) {
            terminal_column = 0;
            ++terminal_row;
        }
    }

    scroll_if_needed();
    move_cursor();
}

void terminal_write(const char *text)
{
    if (!text)
        return;

    while (*text)
        terminal_putc(*text++);
}

void terminal_writeline(const char *text)
{
    terminal_write(text);
    terminal_putc('\n');
}

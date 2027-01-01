#ifndef NEXUS_TERMINAL_H
#define NEXUS_TERMINAL_H

#include <stddef.h>
#include <stdint.h>

void terminal_initialize(void);
void terminal_clear(void);
void terminal_write(const char *text);
void terminal_writeline(const char *text);
void terminal_putc(char c);
void terminal_set_color(uint8_t foreground, uint8_t background);

#endif

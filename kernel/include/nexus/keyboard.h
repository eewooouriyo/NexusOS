#ifndef NEXUS_KEYBOARD_H
#define NEXUS_KEYBOARD_H
#include <stdint.h>
void keyboard_initialize(void);
void keyboard_handle_scancode(uint8_t scancode);
#endif

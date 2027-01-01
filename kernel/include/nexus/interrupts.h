#ifndef NEXUS_INTERRUPTS_H
#define NEXUS_INTERRUPTS_H
#include <stdint.h>
typedef void (*irq_handler_t)(void);
void interrupts_initialize(void);
void irq_register_handler(uint8_t irq, irq_handler_t handler);
void irq_dispatch(uint32_t irq);
#endif

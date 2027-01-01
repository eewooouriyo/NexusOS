#include <nexus/interrupts.h>
#include <nexus/io.h>
#include <nexus/timer.h>

static volatile uint32_t ticks;

static void timer_irq(void)
{
    ++ticks;
}

void timer_initialize(uint32_t frequency)
{
    if (frequency == 0)
        return;

    uint32_t divisor = 1193180u / frequency;
    irq_register_handler(0, timer_irq);
    outb(0x43, 0x36);
    outb(0x40, (uint8_t)(divisor & 0xFF));
    outb(0x40, (uint8_t)((divisor >> 8) & 0xFF));
}

uint32_t timer_ticks(void)
{
    return ticks;
}

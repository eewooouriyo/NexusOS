#ifndef NEXUS_TIMER_H
#define NEXUS_TIMER_H
#include <stdint.h>
void timer_initialize(uint32_t frequency);
uint32_t timer_ticks(void);
#endif

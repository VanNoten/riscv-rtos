#ifndef DEFS_H
#define DEFS_H

#include <stdint.h>
#include "platform.h"

#define TIMER_INTERVAL (CLINT_FREQ / 1000UL)  // 1 ms per tick

void kprintf(const char* fmt, ...);
void trap_init(void);
void timer_init(void);

#endif
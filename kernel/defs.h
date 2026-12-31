#ifndef DEFS_H
#define DEFS_H

#include <stdint.h>

#define TIMER_INTERVAL 10000000

void kprintf(const char* fmt, ...);
void trap_init(void);
void timer_init(void);

#endif
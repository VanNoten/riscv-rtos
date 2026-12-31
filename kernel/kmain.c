#include "defs.h"

__attribute__((aligned (16))) char stack[4096];

void kmain(void) {
    trap_init();
    timer_init();
    asm volatile("ebreak");
}

#include "defs.h"
#include "drivers/uart.h"

__attribute__((aligned (16))) char stack[4096];

void kmain(void) {
    trap_init();

    asm volatile("ebreak");
}

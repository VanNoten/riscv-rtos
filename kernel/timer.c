#include "platform.h"
#include "stdint.h"
#include "defs.h"
#include "riscv.h"

void timer_init(void) {
    volatile uint64_t *mtime    = (volatile uint64_t *)CLINT_MTIME;
    volatile uint64_t *mtimecmp = (volatile uint64_t *)CLINT_MTIMECMP;
    *mtimecmp = *mtime + TIMER_INTERVAL;

    w_mie(r_mie() | (1 << 7)); // enable timer interrupts
    w_mstatus(r_mstatus() | (1 << 3)); // enable global interrupts
}
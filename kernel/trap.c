#include "defs.h"
#include "riscv.h"
#include "platform.h"
#include "task.h"

// in trap.S
void trap_vector();

void trap_init(void) {
    w_mtvec((uint32_t)trap_vector);
}

uint32_t trap_handler(uint32_t mepc) {
    uint32_t mcause         = r_mcause();
    uint32_t is_interrupt   = mcause >> 31;
    uint32_t exception_code = mcause & 0x7FFFFFFF;

    if (is_interrupt) {
        // Machine timer interrupt
        if (exception_code == 7) {
            volatile uint64_t *mtime    = (volatile uint64_t *)CLINT_MTIME;
            volatile uint64_t *mtimecmp = (volatile uint64_t *)CLINT_MTIMECMP;
            *mtimecmp = *mtime + TIMER_INTERVAL;

            schedule_tick();
        }
        return mepc; // don't modify mepc for interrupts
    }

    // advance mepc past the trapping instruction
    uint32_t mtval = r_mtval();

    kprintf("Exception Cause: %u, Trap Value: %u\n", exception_code, mtval);
    return mepc + 4;
}

#include "defs.h"
#include "riscv.h"
#include "platform.h"

// in trap.S
void trap_vector();

void trap_init(void) {
    w_mtvec((uint32_t)trap_vector);
}

void trap_handler(void) {
    uint32_t mcause         = r_mcause();
    uint32_t is_interrupt   = mcause >> 31;
    uint32_t exception_code = mcause & 0x7FFFFFFF;

    if (is_interrupt) {
        // Machine timer interrupt
        if (exception_code == 7) {
            volatile uint64_t *mtime    = (volatile uint64_t *)CLINT_MTIME;
            volatile uint64_t *mtimecmp = (volatile uint64_t *)CLINT_MTIMECMP;
            *mtimecmp = *mtime + TIMER_INTERVAL;

            kprintf("tick\n");
        }
        return; // don't modify mepc for interrupts
    }

    // advance mepc past the trapping instruction
    uint32_t mepc  = r_mepc();
    uint32_t mtval = r_mtval();
    w_mepc(mepc + 4);

    kprintf("Exception Cause: %u, Trap Value: %u\n", exception_code, mtval);
}
#include "defs.h"
#include "riscv.h"

// in trap.S
void trap_vector();

void trap_init() {
    w_mtvec((uint32_t)trap_vector);
}

void trap_handler(void) {
    uint32_t mepc = r_mepc();
    w_mepc(mepc + 4);

    uint32_t mcause = r_mcause();
    uint32_t mtval = r_mtval();

    kprintf("Trap Cause: %u, Trap Value: %u", mcause, mtval);
}
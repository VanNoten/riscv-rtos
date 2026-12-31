#ifndef RISCV_H
#define RISCV_H

static inline void w_mtvec(uint32_t x) {
    asm volatile("csrw mtvec, %0" : : "r"(x));
}

static inline uint32_t r_mepc(void) {
    uint32_t x;
    asm volatile("csrr %0, mepc" : "=r"(x));
    return x;
}

static inline void w_mepc(uint32_t x) {
    asm volatile("csrw mepc, %0" : : "r"(x));
}

static inline uint32_t r_mcause(void) {
    uint32_t x;
    asm volatile("csrr %0, mcause" : "=r"(x));
    return x;
}

static inline uint32_t r_mtval(void) {
    uint32_t x;
    asm volatile("csrr %0, mtval" : "=r"(x));
    return x;
}

static inline uint32_t r_mie(void) {
    uint32_t x;
    asm volatile("csrr %0, mie" : "=r"(x));
    return x;
}

static inline void w_mie(uint32_t x) {
    asm volatile("csrw mie, %0" : : "r"(x));
}

static inline uint32_t r_mstatus(void) {
    uint32_t x;
    asm volatile("csrr %0, mstatus" : "=r"(x));
    return x;
}

static inline void w_mstatus(uint32_t x) {
    asm volatile("csrw mstatus, %0" : : "r"(x));
}

#endif
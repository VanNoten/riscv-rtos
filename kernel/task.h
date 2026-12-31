#ifndef TASK_H
#define TASK_H

#include <stdint.h>

#define MAX_TASKS    10
#define TIME_QUANTUM 100 // 100 ticks per time slice

struct context {
    uint32_t ra;
    uint32_t sp;

    uint32_t s0, s1, s2, s3, s4, s5;
    uint32_t s6, s7, s8, s9, s10, s11;
};

typedef struct {
    struct context ctx;
    void (*entry)(void);
    uint32_t ticks_left;
} tcb_t;

void schedule_tick();
void schedule();
void yield();
void task_create(void (*entry)(void), uint8_t *stack, uint32_t stack_size);
void tasks_start();

#endif

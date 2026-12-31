#include "task.h"
#include <stdint.h>

static tcb_t tasks[MAX_TASKS];
static int num_tasks = 0;
static int current = 0;

static struct context boot_ctx;

// in swtch.S
void swtch(struct context *old, struct context *new);

static void task_start(void) {
    void (*entry)(void) = tasks[current].entry;
    asm volatile("csrsi mstatus, 8" ::: "memory");
    entry();
    for (;;) yield();
}

void schedule_tick() {
    if (tasks[current].ticks_left > 0) tasks[current].ticks_left--;
    if (tasks[current].ticks_left == 0) schedule();
}

void schedule() {
    uint32_t status;
    asm volatile("csrrci %0, mstatus, 8" : "=r"(status) :: "memory");
    int prev = current;
    current = (current + 1) % num_tasks;

    tasks[current].ticks_left = TIME_QUANTUM;

    if (prev != current) {
        swtch(&tasks[prev].ctx, &tasks[current].ctx);
    }
    if (status & 8) asm volatile("csrsi mstatus, 8" ::: "memory");
}

void yield() {
    schedule();
}

void task_create(void (*entry)(void), uint8_t *stack, uint32_t stack_size) {
    if (num_tasks >= MAX_TASKS) return;

    uint32_t top = ((uint32_t)(stack + stack_size)) & ~0xFU;
    tcb_t *task  = &tasks[num_tasks++];

    task->ctx    = (struct context){0};
    task->entry  = entry;
    task->ticks_left = TIME_QUANTUM;
    task->ctx.ra = (uint32_t)task_start;
    task->ctx.sp = top;
}

void tasks_start() {
    swtch(&boot_ctx, &tasks[0].ctx);
}

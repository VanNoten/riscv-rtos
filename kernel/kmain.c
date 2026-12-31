#include "defs.h"
#include "drivers/uart.h"
#include "task.h"

__attribute__((aligned(16))) uint8_t stack[4096];

#define TASK_STACK_SIZE 1024

static __attribute__((aligned(16))) uint8_t stack_a[TASK_STACK_SIZE];
static __attribute__((aligned(16))) uint8_t stack_b[TASK_STACK_SIZE];

static void print_loop(const char *message) {
    for (;;) {
        uart_puts(message);

        for (unsigned i = 0; i < 500000; i++) {
            asm volatile("nop");
        }
    }
}

static void task_a(void) {
    print_loop("A\n");
}

static void task_b(void) {
    print_loop("B\n");
}

void kmain(void) {
    trap_init();
    task_create(task_a, stack_a, sizeof(stack_a));
    task_create(task_b, stack_b, sizeof(stack_b));
    timer_init();
    tasks_start();
}

# RISC-V RTOS

A work-in-progress real-time operating system written in C and RISC-V assembly for RV32IM with the Zicsr extension. The kernel boots on QEMU's `virt` machine and runs two demo tasks using a preemptive round-robin scheduler.

## Build and run

You'll need GNU Make, `riscv64-unknown-elf-gcc`, and `qemu-system-riscv32`.

```sh
make run
```

The terminal should show alternating groups of `A` and `B` lines. Each task prints repeatedly during its time slice, so the number of lines per group varies. Neither task calls `yield()`. The timer interrupts each task and gives the other one a turn.

Press **Ctrl+A**, then **X** to exit QEMU.

## How scheduling works

1. [kmain.c](kernel/kmain.c) installs the trap vector, creates two tasks with separate 1 KiB stacks, and starts the timer and scheduler.
2. The CLINT timer interrupts the CPU every 1 ms. The [trap handler](kernel/trap.c) rearms the timer and calls `schedule_tick()`.
3. After 100 ticks (about 100 ms), the [scheduler](kernel/task.c) selects the next task. [swtch.S](kernel/swtch.S) saves the outgoing task's return address, stack pointer, and callee-saved registers, then restores the incoming task's context.
4. A new task starts in `task_start()`, which enables interrupts and calls its entry function. A preempted task resumes in the scheduler and returns through `mret` to the interrupted instruction.

To change the time slice, edit `TIME_QUANTUM` in [task.h](kernel/task.h). For example, 10 ticks gives each task about 10 ms. Run `make -B run` after changing a header so Make recompiles all affected files.

## Other Make targets

- `make` builds `build/kernel.elf`.
- `make debug` starts QEMU paused and waits for GDB on port 1234.
- `make clean` removes the build directory.

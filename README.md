# RISC-V RTOS

A work-in-progress real-time operating system written in C and RISC-V assembly for RV32IM with the Zicsr extension. The kernel boots on QEMU's `virt` machine and reports machine-mode traps over UART.

## Build and run

You'll need GNU Make, `riscv64-unknown-elf-gcc`, and `qemu-system-riscv32`.

```sh
make run
```

At boot, the kernel installs a trap vector and executes `ebreak` to test the handler. You should see this line in the terminal.

```text
Trap Cause: 3, Trap Value: 0
```

Cause `3` means the processor hit the intentional breakpoint. The handler advances `mepc` by four bytes so execution resumes after `ebreak`.

Press **Ctrl+A**, then **X** to exit QEMU.

## Other Make targets

- `make` builds `build/kernel.elf`.
- `make debug` starts QEMU paused and waits for GDB on port 1234.
- `make clean` removes the build directory.

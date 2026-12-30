# RISC-V RTOS

A work-in-progress real-time operating system for RV32IM, written in C and RISC-V assembly. The kernel currently boots on QEMU's `virt` machine and prints `kprintf` test output over UART.

## Run

You'll need GNU Make, `riscv64-unknown-elf-gcc`, and `qemu-system-riscv32`.

```sh
make run
```

Press **Ctrl+A**, then **X** to exit QEMU.

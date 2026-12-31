#ifndef PLATFORM_H
#define PLATFORM_H

// QEMU 'virt' machine memory map
#define UART0_BASE      0x10000000UL

#define CLINT_BASE      0x02000000UL
#define CLINT_MTIMECMP  (CLINT_BASE + 0x4000)   // hart 0 (64-bit)
#define CLINT_MTIME     (CLINT_BASE + 0xBFF8)   // (64-bit)
#define CLINT_FREQ      10000000UL              // 10 MHz

#define PLIC_BASE       0x0C000000UL

#endif
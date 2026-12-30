#include "drivers/uart.h"

__attribute__((aligned (16))) char stack[4096];

void kmain(void) {
    kprintf("=== rv32-os kprintf test ===\n");

    // 1. Strings & NULL guard
    kprintf("str:  %s\n", "hello world");
    kprintf("null: %s\n", (const char *)0);

    // 2. Signed integers (%d) - including 0 and INT32_MIN/MAX
    kprintf("int+: %d\n", 42);
    kprintf("int0: %d\n", 0);
    kprintf("int-: %d\n", -42);
    kprintf("min:  %d\n", -2147483648);
    kprintf("max:  %d\n", 2147483647);

    // 3. Unsigned integers (%u)
    kprintf("uint: %u\n", 4294967295u);

    // 4. Hexadecimal (%x)
    kprintf("hex:  0x%x\n", 0xdeadbeef);
    kprintf("hex0: 0x%x\n", 0);

    // 5. Pointers (%p)
    int x = 123;
    kprintf("ptr:  %p\n", &x);
    kprintf("fn:   %p\n", (void *)kmain);

    // 6. Chars (%c), literal %%, and unknown specifier
    kprintf("char: %c%c%c\n", 'R', 'V', '!');
    kprintf("pct:  100%%\n");
    kprintf("unk:  %q\n");

    // 7. Trailing % at end of string
    kprintf("trail: %");
    kprintf("\n=== test done ===\n");
}

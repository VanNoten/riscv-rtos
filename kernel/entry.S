.section .text
.global _entry

_entry:
        # set up 4096-byte stack
        la sp, stack
        li t0, 4096
        add sp, sp, t0

        # zero .bss
        la t0, _bss_start
        la t1, _bss_end
bss_loop:
        bgeu t0, t1, jmp_main
        sw zero, 0(t0)
        addi t0, t0, 4
        j bss_loop
jmp_main:
        call kmain
halt:
        wfi
        j halt
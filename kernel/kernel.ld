OUTPUT_ARCH("riscv")
ENTRY(_entry)

MEMORY {
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

SECTIONS {
    . = 0x80000000;

    .text : {
        build/entry.o(.text)
        *(.text*)
    } > RAM
    
    .rodata : {
        *(.rodata*)
    } > RAM

    .data : {
        *(.data*)
    } > RAM

    .bss : {
        _bss_start = .;
        *(.bss*)
        _bss_end = .;
    } > RAM
}
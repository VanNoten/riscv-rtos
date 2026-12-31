OUTPUT_ARCH("riscv")
ENTRY(_entry)

MEMORY {
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

PHDRS {
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS {
    . = 0x80000000;

    .text : {
        build/entry.o(.text)
        *(.text*)
    } > RAM :text
    
    .rodata : {
        *(.rodata*)
    } > RAM :text

    .data : {
        *(.data*)
    } > RAM :data

    .bss : {
        _bss_start = .;
        *(.bss*)
        _bss_end = .;
    } > RAM :data
}
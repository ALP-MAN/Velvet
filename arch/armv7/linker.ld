/* arch/armv7/linker.ld */
ENTRY(_start)
SECTIONS {
    . = 0x40008000;

    .text ALIGN(4K) : {
        *(.text.boot)
        *(.text*)
    }
    .rodata ALIGN(4K) : { *(.rodata*) }
    .data ALIGN(4K) : { *(.data*) }
    .bss ALIGN(4K) : {
        __bss_start = .;
        *(COMMON)
        *(.bss*)
        __bss_end = .;
    }
}
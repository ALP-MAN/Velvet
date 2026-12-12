/* arch/aarch64/linker.ld */
ENTRY(_start)
SECTIONS {
    . = 0x40080000;

    .text ALIGN(64K) : {
        *(.text.boot)
        *(.text*)
    }
    .rodata ALIGN(64K) : { *(.rodata*) }
    .data ALIGN(64K) : { *(.data*) }
    .bss ALIGN(64K) : {
        __bss_start = .;
        *(COMMON)
        *(.bss*)
        __bss_end = .;
    }
}
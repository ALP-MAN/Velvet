/* arch/aarch64/boot.S - Velvet 1.0 ARM64 (AArch64) Entry */
.section .text.boot
.global _start

_start:
    /* Sadece Core 0 devam etsin, diger cekirdekleri uykuya al */
    mrs x1, mpidr_el1
    and x1, x1, #3
    cbz x1, core_zero

halt_secondary:
    wfe
    b halt_secondary

core_zero:
    /* 64-bit yigin isaretcisini (stack pointer) kur */
    ldr x1, =stack_top
    mov sp, x1

    /* BSS bolumunu sifirla */
    ldr x1, =__bss_start
    ldr x2, =__bss_end
clear_bss:
    cmp x1, x2
    b.ge run_kernel
    str xzr, [x1], #8
    b clear_bss

run_kernel:
    /* kernel_main(0, 0) cagir */
    mov x0, #0
    mov x1, #0
    bl kernel_main

halt_loop:
    wfe
    b halt_loop

.section .bss
.align 16
stack_bottom:
    .skip 16384 /* 16 KB ARM64 cekirdek yigini */
stack_top:
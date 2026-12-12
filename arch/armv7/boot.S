/* arch/armv7/boot.S - Velvet 1.0 ARMv7 (32-bit ARM) Entry */
.section .text.boot
.global _start

_start:
    /* Sadece birincil cekirdek (CPU 0) devam etsin */
    mrc p15, 0, r1, c0, c0, 5
    and r1, r1, #3
    cmp r1, #0
    beq core_zero

halt_secondary:
    wfe
    b halt_secondary

core_zero:
    /* 32-bit stack pointer (sp) kur */
    ldr sp, =stack_top

    /* BSS bolumunu sifirla */
    ldr r1, =__bss_start
    ldr r2, =__bss_end
    mov r3, #0
clear_bss:
    cmp r1, r2
    bge run_kernel
    str r3, [r1], #4
    b clear_bss

run_kernel:
    /* kernel_main(0, 0) cagir */
    mov r0, #0
    mov r1, #0
    bl kernel_main

halt_loop:
    wfe
    b halt_loop

.section .bss
.align 8
stack_bottom:
    .skip 16384 /* 16 KB ARMv7 cekirdek yigini */
stack_top:
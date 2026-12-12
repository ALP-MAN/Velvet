/* arch/ia32/boot.S - Velvet 1.0 IA_32 (Pentium 4 / Multiboot) Entry */
.set ALIGN,    1<<0
.set MEMINFO,  1<<1
.set FLAGS,    ALIGN | MEMINFO
.set MAGIC,    0x1BADB002
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

.section .bss
.align 16
stack_bottom:
.skip 16384 /* 16 KB cekirdek yigini (stack) */
stack_top:

.section .text
.global _start
.type _start, @function
_start:
    /* Kesmeleri kapat ve 32-bit stack isaretcisini kur */
    cli
    mov $stack_top, %esp

    /* Multiboot bilgi yapisi (EBX) ve sihirli sayi (EAX) argumanlarini gonder */
    push %ebx
    push %eax

    /* Ortak C cekirdek girisine atla */
    call kernel_main

    /* Cekirdek donerse islemciyi guvenle durdur */
halt_loop:
    cli
    hlt
    jmp halt_loop
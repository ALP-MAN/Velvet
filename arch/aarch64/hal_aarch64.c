/* arch/aarch64/hal_aarch64.c - Velvet 1.0 ARM64 Hardware Abstraction Layer */
#include "../../include/arch.h"

/* Standart ARM64 PL011 UART MMIO Adresleri */
#define UART0_BASE 0x09000000UL
#define UART0_DR   (*(volatile uint32_t *)(UART0_BASE + 0x00))
#define UART0_FR   (*(volatile uint32_t *)(UART0_BASE + 0x18))
#define UART_FR_TXFF (1 << 5)

void arch_early_init(void) {
    /* PL011 UART0 erken donanim baslatma */
}

void arch_serial_putc(char c) {
    if (c == '\n') {
        while (UART0_FR & UART_FR_TXFF);
        UART0_DR = '\r';
    }
    while (UART0_FR & UART_FR_TXFF);
    UART0_DR = (uint32_t)c;
}

void arch_halt(void) {
    while (1) {
        __asm__ volatile ("wfe");
    }
}

char arch_getc(void) { return 0; }
int arch_mouse_poll(int32_t* dx, int32_t* dy, int* left_btn) { (void)dx; (void)dy; (void)left_btn; return 0; }
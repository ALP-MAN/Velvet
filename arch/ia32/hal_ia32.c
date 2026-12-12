/* arch/ia32/hal_ia32.c - Velvet 1.0 IA_32 Hardware Abstraction Layer */
#include "../../include/arch.h"

#define COM1_PORT 0x3F8
#define VGA_MEMORY ((volatile uint16_t *)0xB8000)
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

static uint8_t vga_row = 0;
static uint8_t vga_col = 0;

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

void arch_early_init(void) {
    /* COM1 Seri Port (115200 baud, 8N1) baslat */
    outb(COM1_PORT + 1, 0x00);
    outb(COM1_PORT + 3, 0x80);
    outb(COM1_PORT + 0, 0x01);
    outb(COM1_PORT + 1, 0x00);
    outb(COM1_PORT + 3, 0x03);
    outb(COM1_PORT + 2, 0xC7);
    outb(COM1_PORT + 4, 0x0B);

    /* VGA ekranini Kadikoy koyu temaya yakin temizle */
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA_MEMORY[i] = (uint16_t)' ' | (0x0E << 8); /* Siyah zemin uzerine kehribar/sari yazi */
    }
}

void arch_serial_putc(char c) {
    /* 1. Seri porta gonder */
    while ((inb(COM1_PORT + 5) & 0x20) == 0);
    outb(COM1_PORT, (uint8_t)c);

    /* 2. Pentium 4 VGA ekranina yaz */
    if (c == '\n') {
        vga_col = 0;
        if (++vga_row >= VGA_HEIGHT) vga_row = 0;
        return;
    }
    const uint16_t attr = (0x0E << 8);
    VGA_MEMORY[vga_row * VGA_WIDTH + vga_col] = (uint16_t)c | attr;
    if (++vga_col >= VGA_WIDTH) {
        vga_col = 0;
        if (++vga_row >= VGA_HEIGHT) vga_row = 0;
    }
}

void arch_halt(void) {
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}

char arch_getc(void) { return 0; }
int arch_mouse_poll(int32_t* dx, int32_t* dy, int* left_btn) { (void)dx; (void)dy; (void)left_btn; return 0; }
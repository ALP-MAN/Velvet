/* include/arch.h - Velvet 1.0 Hardware Abstraction Layer */
#ifndef VELVET_ARCH_H
#define VELVET_ARCH_H

#include <stdint.h>

int arch_mouse_poll(int32_t* dx, int32_t* dy, int* left_btn);

#if defined(__x86_64__)
#define VELVET_CURRENT_ARCH_CODE 0x01
#define VELVET_CURRENT_ARCH_NAME "x86_64"
#elif defined(__i386__)
#define VELVET_CURRENT_ARCH_CODE 0x02
#define VELVET_CURRENT_ARCH_NAME "ia32"
#elif defined(__arm__)
#define VELVET_CURRENT_ARCH_CODE 0x03
#define VELVET_CURRENT_ARCH_NAME "armv7"
#elif defined(__aarch64__)
#define VELVET_CURRENT_ARCH_CODE 0x04
#define VELVET_CURRENT_ARCH_NAME "aarch64"
#else
#define VELVET_CURRENT_ARCH_CODE 0x00
#define VELVET_CURRENT_ARCH_NAME "unknown"
#endif

void arch_early_init(void);
void arch_serial_putc(char c);
char arch_getc(void);
void arch_halt(void);

#endif
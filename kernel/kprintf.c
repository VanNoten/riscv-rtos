#include "drivers/uart.h"
#include <stdarg.h>
#include <stdint.h>

static const char digits[] = "0123456789abcdef";

static void print_uint(uint32_t num, uint32_t base) {
    char buf[16];
    int i = 0;

    if (num == 0) {
        uart_putc('0');
        return;
    }

    while (num > 0) {
        buf[i++] = digits[num % base];
        num /= base;
    }

    while (i > 0) {
        uart_putc(buf[--i]);
    }
}

static void print_int(int32_t num) {
    if (num < 0) {
        uart_putc('-');
        print_uint((uint32_t)(-(int64_t)num), 10);
    } else {
        print_uint((uint32_t)num, 10);
    }
}

void kprintf(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    for (const char* p = fmt; *p != '\0'; p++) {
        if (*p != '%') {
            uart_putc(*p);
            continue;
        }

        p++;
        switch (*p) {
            case 's': {
                const char* s = va_arg(args, const char*);
                uart_puts(s ? s : "(null)");
                break;
            }
            case 'd': {
                int val = va_arg(args, int);
                print_int(val);
                break;
            }
            case 'u': {
                unsigned int val = va_arg(args, unsigned int);
                print_uint(val, 10);
                break;
            }
            case 'x': {
                unsigned int val = va_arg(args, unsigned int);
                print_uint(val, 16);
                break;
            }
            case 'p': {
                uintptr_t val = (uintptr_t)va_arg(args, void*);
                uart_puts("0x");
                print_uint((uint32_t)val, 16);
                break;
            }
            case 'c': {
                char c = (char)va_arg(args, int);
                uart_putc(c);
                break;
            }
            case '%': {
                uart_putc('%');
                break;
            }
            case '\0':
                va_end(args);
                return;
            default:
                uart_putc('%');
                uart_putc(*p);
                break;
        }
    }
    va_end(args);
}
// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "dw4/sony/libkernl.h"

typedef unsigned long u_long;

typedef char *va_list;
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - (8 - __builtin_args_info(0)) * 8)
#define va_arg(ap, type) (*(type *)((ap += 8) - 8))

#define SIO_ISR (*(volatile int *)0x1000F130)
#define SIO_TXFIFO (*(volatile char *)0x1000F180)
#define SIO_ISR_TX_FULL 0x8000

#define DECI2_LINE_MAX 128

#define PAD_MAX 31

void serialPutchar(int c);

extern int count;
extern void (*putchar_hook)(int c);

extern char linebuf[DECI2_LINE_MAX];

int kputchar(int c);

void deci2Putchar(int c);

void serialPutchar(int c);

int ftoi(u_long bits);

void printfloat(double value);

// src: DW4 src/sony/libkernl/kprintf2.c kvprintf
void kvprintf(const char *fmt, va_list ap) {
    char buf[PAD_MAX + 1];
    char *p;
    char *pad;
    char *str;
    int width;
    char length;
    long long v;
    unsigned long long u;
    int intr = DIntr();

    while (*fmt) {
        pad = 0;
        length = 0;
        if (*fmt == '%') {
        next:
            fmt++;
            switch (*fmt) {
            case '0': {
                char tens = fmt[1];
                char ones = fmt[2];

                width = tens - '0';
                if (tens >= '0' && tens <= '9') {
                    if (ones >= '0' && ones <= '9') {
                        width = width * 10 + (ones - '0');
                        if (width > PAD_MAX) {
                            width = PAD_MAX;
                        }
                        fmt += 2;
                    } else {
                        fmt++;
                    }
                    pad = &buf[PAD_MAX - width];
                    while (width > 0) {
                        buf[PAD_MAX - width] = '0';
                        width--;
                    }
                }
                goto next;
            }
            case 'l':
                length = 'l';
                goto next;
            case 'h':
                length = 'h';
                goto next;
            case 'o':
                if (length == 'l') {
                    u = va_arg(ap, unsigned long long);
                } else if (length == 'h') {
                    u = va_arg(ap, unsigned short);
                } else {
                    u = va_arg(ap, unsigned int);
                }
                p = &buf[PAD_MAX];
                *p = 0;
                if (u == 0) {
                    *--p = '0';
                } else {
                    do {
                        *--p = '0' + (u & 7);
                        u >>= 3;
                    } while (u);
                }
                if (pad && pad < p) {
                    p = pad;
                }
                while (*p) {
                    putchar_hook(*p++);
                }
                break;
            case 'x':
                if (length == 'l') {
                    u = va_arg(ap, unsigned long long);
                } else if (length == 'h') {
                    u = va_arg(ap, unsigned short);
                } else {
                    u = va_arg(ap, unsigned int);
                }
                p = &buf[PAD_MAX];
                *p = 0;
                if (u == 0) {
                    *--p = '0';
                } else {
                    do {
                        unsigned long long digit = u & 0xF;

                        if (digit < 10) {
                            *--p = '0' + digit;
                        } else {
                            *--p = 'a' + digit - 10;
                        }
                        u >>= 4;
                    } while (u);
                }
                if (pad && pad < p) {
                    p = pad;
                }
                while (*p) {
                    putchar_hook(*p++);
                }
                break;
            case 'd':
                if (length == 'l') {
                    v = va_arg(ap, long long);
                } else if (length == 'h') {
                    v = va_arg(ap, short);
                } else {
                    v = va_arg(ap, int);
                }
                p = &buf[PAD_MAX];
                *p = 0;
                if (v == 0) {
                    *--p = '0';
                } else {
                    if (v < 0) {
                        v = -v;
                        putchar_hook('-');
                    }
                    while (v) {
                        *--p = '0' + v % 10;
                        v /= 10;
                    }
                }
                if (pad && pad < p) {
                    p = pad;
                }
                while (*p) {
                    putchar_hook(*p++);
                }
                break;
            case 'u':
                if (length == 'l') {
                    u = va_arg(ap, unsigned long long);
                } else if (length == 'h') {
                    u = va_arg(ap, unsigned short);
                } else {
                    u = va_arg(ap, unsigned int);
                }
                p = &buf[PAD_MAX];
                *p = 0;
                if (u == 0) {
                    *--p = '0';
                } else {
                    do {
                        *--p = '0' + u % 10;
                        u /= 10;
                    } while (u);
                }
                if (pad && pad < p) {
                    p = pad;
                }
                while (*p) {
                    putchar_hook(*p++);
                }
                break;
            case 'e':
            case 'f': {
                float f = va_arg(ap, double);

                if (f == 0.0f) {
                    putchar_hook('0');
                } else {
                    printfloat(f);
                }
                break;
            }
            case 's':
                str = va_arg(ap, char *);
                if (*str == 0) {
                    putchar_hook('(');
                    putchar_hook('n');
                    putchar_hook('u');
                    putchar_hook('l');
                    putchar_hook('l');
                    putchar_hook(')');
                } else {
                    p = str;
                    do {
                        putchar_hook(*p++);
                    } while (*p);
                }
                break;
            case 'c':
                v = va_arg(ap, char);
                putchar_hook(v);
                break;
            }
        } else {
            putchar_hook(*fmt);
        }
        fmt++;
    }
    if (intr) {
        EIntr();
    }
}

void kprintf(const char *format, ...);

void scePrintf(const char *format, ...);

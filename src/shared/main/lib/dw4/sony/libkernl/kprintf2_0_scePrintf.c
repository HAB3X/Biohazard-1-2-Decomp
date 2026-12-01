// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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

void kvprintf(const char *fmt, va_list ap);

void kprintf(const char *format, ...);


// src: DW4 src/sony/libkernl/kprintf2.c scePrintf
void scePrintf(const char *format, ...) {
    void (*saved)(int c) = putchar_hook;
    va_list ap;

    putchar_hook = deci2Putchar;
    va_start(ap, format);
    kvprintf(format, ap);
    putchar_hook = saved;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef char *va_list;

#define va_arg(ap, type) (*(type *)((ap += 8) - 8))
#define PAD_MAX 31

void serialPutchar();

/* the function that prints one character */
void (*putchar_hook)(int c) = (void (*)(int c))serialPutchar;

void printfloat(double value);

/* Builds a line of debug text from a pattern and a list of values, and sends it out one character at a time. Sony's
   libraries report problems this way; a player never sees the text. In: `fmt`, the pattern, where "%d" stands for a
   whole number, "%x" for a number in hexadecimal (counting in sixteens, with a to f for ten to fifteen), "%s" for a
   text and so on; `ap`, the values.
   Step map: for each character of the pattern, either send it as it is, or, after a "%", read the code that follows
   and send the next value in that form. Interruptions are off for the whole line.
   kprintf and scePrintf call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/kprintf2.c kvprintf
void kvprintf(const char *fmt, va_list ap)  {
    char buf[PAD_MAX + 1];
    char *p;
    char *pad;
    char *str;
    int width;
    char length;
    long long v;
    unsigned long long u;
    int intr = DIntr();

    /* Go through the pattern one character at a time. */
    while (*fmt) {
        pad = 0;
        length = 0;
        /* A "%" starts a code. Each case below is one code letter. */
        if (*fmt == '%') {
        next:
            fmt++;
            switch (*fmt) {
            /* "0" and up to two digits: pad the number to that many places with zeros. The zeros are laid down now,
               and the number is written over their end later. */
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
            /* "l" and "h": the value is long (8 bytes) or short (2 bytes). Noted for the letter that follows. */
            case 'l':
                length = 'l';
                goto next;
            case 'h':
                length = 'h';
                goto next;
            /* "o": a number in octal (counting in eights, with digits 0 to 7). The digits are worked out from the last
               to the first, then sent. */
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
            /* "x": a number in hexadecimal, using a to f for ten to fifteen. */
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
            /* "d": a whole number with a sign. A minus sign is sent first for a negative number. */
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
            /* "u": a whole number without a sign. */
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
            /* "e" and "f": a decimal number. Zero is sent as "0"; anything else goes through printfloat. */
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
            /* "s": a text. An empty text is sent as "(null)". */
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
            /* "c": a single character. */
            case 'c':
                v = va_arg(ap, char);
                putchar_hook(v);
                break;
            }
        } else {
            /* Any other character is sent as it is. */
            putchar_hook(*fmt);
        }
        fmt++;
    }
    /* Allow interruptions again, if they were allowed when we came in. */
    if (intr) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9E0B0.c */
/* NETHTTP.BIN: library code: a2d_ASN1_OBJECT.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E0B0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef unsigned int size_t;

/* match: the calls go through other names (such as memcpy_call) so the compiler cannot put its own built-in copies
   of those functions in their place, which would change the code. */
size_t strlen_call(const char *) __asm__("strlen");

extern size_t strlen_call(const char *);

/* Turns a name record's identifier written as dotted numbers (such as "1.2.840.113549") into its packed bytes, into
   `out` (room for `olen` bytes). The first two numbers share one byte (first times 40 plus second), and each later
   number takes 7 bits a byte. Out: the number of bytes, or 0 with an error noted (for a first number other than 0,
   1 or 2, a missing second number, a bad character or separator, a second number too big, or too little room).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9E0B0.c func_00B9E0B0
int a2d_ASN1_OBJECT(unsigned char *out, int olen, char *buf, int num) {
    int i;
    int first;
    int len = 0;
    int c;
    char tmp[24];
    char *p;
    unsigned long l;
    if (num == 0) {
        return 0;
    } else if (num == (-1)) {
        num = strlen_call(buf);
    }
    p = buf;
    c = *(p++);
    num--;
    if ((c >= '0') && (c <= '2')) {
        first = (c - '0') * 40;
    } else {
        ERR_put_error(13, 100, 119, (void *)0, 0);
        goto err;
    }
    if (num <= 0) {
        ERR_put_error(13, 100, 126, (void *)0, 0);
        goto err;
    }
    c = *(p++);
    num--;
    for (;;) {
        if (num <= 0) {
            break;
        }
        if ((c != '.') && (c != ' ')) {
            ERR_put_error(13, 100, 122, (void *)0, 0);
            goto err;
        }
        l = 0;
        for (;;) {
            if (num <= 0) {
                break;
            }
            num--;
            c = *(p++);
            if ((c == ' ') || (c == '.')) {
                break;
            }
            if ((c < '0') || (c > '9')) {
                ERR_put_error(13, 100, 121, (void *)0, 0);
                goto err;
            }
            l = (l * 10L) + ((long)(c - '0'));
        }

        if (len == 0) {
            if ((first < 2) && (l >= 40)) {
                ERR_put_error(13, 100, 132, (void *)0, 0);
                goto err;
            }
            l += (long)first;
        }
        i = 0;
        for (;;) {
            tmp[i++] = ((unsigned char)l) & 0x7f;
            l >>= 7L;
            if (l == 0L) {
                break;
            }
        }

        if (out != ((void *)0)) {
            if ((len + i) > olen) {
                ERR_put_error(13, 100, 16, (void *)0, 0);
                goto err;
            }
            while ((--i) > 0) {
                out[len++] = tmp[i] | 0x80;
            }

            out[len++] = tmp[0];
        } else {
            len += i;
        }
    }

    return len;
err:
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > sceurl_escapen.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). URL percent-encoding and decoding.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/http/scehttp.h"
#include "http/sceurl.h"

int url_encoded_lenN(const unsigned char *s, int n);

extern char enlen[256];

int url_encoded_lenN(const unsigned char *s, int n);

/* The address of the text "0123456789ABCDEF", the 16 hexadecimal digits (counting in sixteens: A is 10, F is 15). It
   has no symbol name, so it keeps its address name. */
extern const char *D_00715104;

/* Copies the first `n` characters of a text, writing each character not allowed in a web address as "%" and two
   hexadecimal digits. Form data sent to a server is written this way. In: `s`, `n`. Out: the copy in newly got memory,
   or 0 when memory ran out. sceHTTPSetOption calls it for the form data the game sends.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/sceurl.c sceURLLibEscapeN
char *sceURLLibEscapeN(const unsigned char *s, int n) {
    char *buf = xmalloc(url_encoded_lenN(s, n) + 1);
    char *out;

    if (!buf) {
        return 0;
    }

    out = buf;
    /* Count down; the count runs out when it passes 0 (0xffffffff is -1 read as a whole number with no sign). */
    n--;
    while (n != 0xffffffffU) {
        /* enlen gives 3 for a character that must be written as "%" and two digits (its high and low halves). */
        if (enlen[*s] == 3) {
            *out = '%';
            out[1] = D_00715104[*s >> 4];
            out[2] = D_00715104[*s & 0xF];
            out += 3;
        } else {
            *out = *s;
            out += 1;
        }
        s++;
        n--;
    }

    *out = 0;
    return buf;
}

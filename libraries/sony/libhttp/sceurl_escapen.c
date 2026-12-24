// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > sceurl_escapen.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). URL percent-encoding and decoding.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_urlCharClass enlen
#define url_escaped_len_n url_encoded_lenN
#include "nethttp/http/scehttp.h"
#include "http/sceurl.h"

int url_escaped_len_n(const unsigned char *s, int n);

extern char g_urlCharClass[256];

int url_escaped_len_n(const unsigned char *s, int n);

/* a static of sceURLLibEscapeN in the donor; it stays in the game's data */
extern const char *D_00715104;

/* Copies the first `n` characters of a text, writing each character not allowed in a web address as "%" and two
   hexadecimal digits. Form data sent to a server is written this way. In: `s`, `n`. Out: the copy in newly got memory,
   or 0 when memory ran out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/sceurl.c sceURLLibEscapeN
char *sceURLLibEscapeN(const unsigned char *s, int n) {
    char *buf = xmalloc(url_escaped_len_n(s, n) + 1);
    char *out;

    if (!buf) {
        return 0;
    }

    out = buf;
    n--;
    while (n != 0xffffffffU) {
        if (g_urlCharClass[*s] == 3) {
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

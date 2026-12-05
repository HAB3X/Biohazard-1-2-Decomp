// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). */
#define g_urlCharClass enlen
#define url_escaped_len_n url_encoded_lenN
/*
 * URL percent-encoding and decoding.
 */

#include "nethttp/http/scehttp.h"
#include "openbn/http/sceurl.h"

int url_escaped_len(const unsigned char *s);
int url_escaped_len_n(const unsigned char *s, int n);

extern char g_urlCharClass[256];

int url_escaped_len(const unsigned char *s);

int url_escaped_len_n(const unsigned char *s, int n);

/* a static of sceURLLibEscapeN in the donor; it stays in the game's data */
extern const char * D_00715104;

// src: OPENBN src/http/sceurl.c sceURLLibEscapeN
char *sceURLLibEscapeN(const unsigned char *s, int n) {

    char *buf = xmalloc(url_escaped_len_n(s, n) + 1);
    char *out;

    if (!buf)
        return 0;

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

// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). */
#define g_urlCharClass enlen
/*
 * URL percent-encoding and decoding.
 */

#include "openbn/http/scehttp.h"
#include "openbn/http/sceurl.h"

int url_encoded_len(const unsigned char *s);
int url_escaped_len_n(const unsigned char *s, int n);

extern char g_urlCharClass[256];

/* clang-format on */

/* Returns the length of s once percent-encoded. */
// src: OPENBN src/http/sceurl.c url_escaped_len
int url_encoded_len(const unsigned char *s) {
    int len = 0;

    if (*s != 0) {
        do {
            len += g_urlCharClass[*s];
            s++;
        } while (*s != 0);
    }
    return len;
}

int url_escaped_len_n(const unsigned char *s, int n);

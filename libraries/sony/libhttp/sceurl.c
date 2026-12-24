// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > sceurl.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). URL percent-encoding and decoding.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_urlCharClass enlen
#include "http/scehttp_2.h"
#include "http/sceurl.h"

int url_encoded_len(const unsigned char *s);

extern char g_urlCharClass[256];

/* clang-format on */

/* Works out how long a text becomes once every character not allowed in a web address is written as "%" and two
   digits. In: `s`, the text. Out: the new length.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9DAC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DAC0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

/* Copies a record by packing it (with its writer, `i2d`) and unpacking the bytes again (with its reader, `d2i`). The
   bytes go in a memory area 10 bytes longer than needed, a margin SSLeay leaves. Out: the copy, or nothing.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9DAC0.c func_00B9DAC0
char *ASN1_dup(int (*i2d)(), char *(*d2i)(), char *x) {
    unsigned char *b;
    unsigned char *p;
    long i;
    char *ret;
    if (x == ((void *)0)) {
        return (void *)0;
    }
    i = (long)i2d(x, (void *)0);
    b = (unsigned char *)R_malloc(((unsigned int)i) + 10);
    if (b == ((void *)0)) {
        ERR_put_error(13, 106, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    p = b;
    i = i2d(x, &p);
    p = b;
    ret = d2i((void *)0, &p, i);
    R_free((char *)((char *)b));
    return ret;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA93A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   file_write: the file BIO's write; reports all of the bytes or none.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA93A8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern size_t Libc_Fwrite(const void *, size_t _size, size_t _n, FILE *);

/* Writes bytes to a file channel's file. Out: the number written, or 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA93A8.c func_00BA93A8
int file_write(BIO *b, char *in, int inl) {
    int ret = 0;
    if (b->init && (in != 0)) {
        if (Libc_Fwrite(in, (int)inl, 1, (FILE *)b->ptr)) {
            ret = inl;
        }
    }
    return ret;
}

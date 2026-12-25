// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA1ED8.c */
/* NETHTTP.BIN: library code: buffer_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1ED8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

typedef struct bio_f_buffer_ctx_struct {
    int ibuf_size;
    int obuf_size;
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    char *obuf;
    int obuf_len;
    int obuf_off;
} BIO_F_BUFFER_CTX;

/* Frees a holding channel's parts: its two holding areas (the memory where reads and writes gather) and its record.
   The holding channel is a data channel that sits before another and gathers reads and writes into bigger pieces.
   Out: 1; 0 for no channel.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA1ED8.c func_00BA1ED8
int buffer_free(BIO *a) {
    BIO_F_BUFFER_CTX *b;
    if (a == 0) {
        return 0;
    }
    b = (BIO_F_BUFFER_CTX *)a->ptr;
    if (b->ibuf != 0) {
        R_free((char *)b->ibuf);
    }
    if (b->obuf != 0) {
        R_free((char *)b->obuf);
    }
    R_free((char *)a->ptr);
    a->ptr = (void *)0;
    a->init = 0;
    a->flags = 0;
    return 1;
}

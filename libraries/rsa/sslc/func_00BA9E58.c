// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9E58.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   mem_write: appends bytes to the memory BIO's buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9E58.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

extern int BUF_MEM_grow(BUF_MEM *str, int len);

typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    unsigned char reserved_24[36];
} BIO;

extern void BIO_clear_retry_flags(BIO *);

/* Adds `inl` bytes to the end of a memory channel's area, growing it. Out: the number added; -1 with an error noted
   when no bytes are given; -1 with no error of its own when the area cannot grow.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA9E58.c func_00BA9E58
int mem_write(BIO *b, char *in, int inl) {
    int ret = -1;
    int blen;
    BUF_MEM *bm;
    bm = (BUF_MEM *)b->ptr;
    if (in == ((void *)0)) {
        ERR_put_error(32, 111, 109, (void *)0, 0);
        goto end;
    }
    BIO_clear_retry_flags(b);
    blen = bm->length;
    if (BUF_MEM_grow(bm, blen + inl) != (blen + inl)) {
        goto end;
    }
    memcpy(&bm->data[blen], in, inl);
    ret = inl;
end:
    return ret;
}

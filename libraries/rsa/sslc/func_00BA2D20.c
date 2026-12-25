// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA2D20.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2D20.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - watcher function (callback): a function handed in by the caller for the library to call at certain steps.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st {
    unsigned char reserved_00[8];
    int (*bwrite)();
    unsigned char reserved_0c[24];
} BIO_METHOD;

typedef struct bio_st {
    BIO_METHOD *method;
    long (*callback)(struct bio_st *, int, char *, int, long, long);
    unsigned char reserved_08[4];
    int init;
    unsigned char reserved_10[4];
    int flags;
    unsigned char reserved_18[20];
    int references;
    unsigned char reserved_30[8];
    unsigned long num_write;
    unsigned char reserved_40[8];
} BIO;

extern long BIO_ctrl(BIO *, int, long, void *);

/* Writes `inl` bytes to a data channel, through its kind's own write function. A watcher function, when there is one,
   is told before (and can stop the write) and after. When the channel's mark 0x10 is set it then sends on what is
   held (command 11). A channel nobody holds any more is refused with an error. Out: the bytes written; 0 or -1 when
   nothing went; -2 when the channel cannot write or is not set up.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA2D20.c func_00BA2D20
int BIO_write(BIO *b, char *in, int inl) {
    int i;
    long (*cb)();
    if (b == ((void *)0)) {
        return 0;
    }
    cb = b->callback;
    if ((b->method == ((void *)0)) || (b->method->bwrite == ((void *)0))) {
        ERR_put_error(32, 106, 111, (void *)0, 0);
        return -2;
    }
    if ((cb != ((void *)0)) && ((i = (int)cb(b, 0x03, in, inl, 0L, 1L)) <= 0)) {
        return i;
    }
    if (!b->init) {
        ERR_put_error(32, 106, 110, (void *)0, 0);
        return -2;
    }
    i = b->method->bwrite(b, in, inl);
    if (i > 0) {
        b->num_write += (unsigned long)i;
    }
    if (b->flags & 0x10) {
        if ((i = BIO_ctrl(b, 11, 0, 0)) <= 0) {
            return i;
        }
    }
    if (b->references <= 0) {
        ERR_put_error(32, 106, 42, 0, 0);
        return 0;
    }
    if (cb != ((void *)0)) {
        i = (int)cb(b, 0x03 | 0x80, in, inl, 0L, (long)i);
    }
    return i;
}

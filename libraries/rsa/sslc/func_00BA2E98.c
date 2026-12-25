// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA2E98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_gets.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2E98.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - watcher function (callback): a function handed in by the caller for the library to call at certain steps.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/stack.h"

typedef struct crypto_ex_data_st {
    STACK *sk;
    int dummy;
} CRYPTO_EX_DATA;

typedef struct bio_method_st {
    int type;
    char *name;
    int (*bwrite)();
    int (*bread)();
    int (*bputs)();
    int (*bgets)();
    long (*ctrl)();
    int (*create)();
    int (*destroy)();
} BIO_METHOD;

typedef struct bio_st {
    BIO_METHOD *method;
    long (*callback)(struct bio_st *, int, char *, int, long, long);
    char *cb_arg;
    int init;
    int shutdown;
    int flags;
    int retry_reason;
    int num;
    char *ptr;
    struct bio_st *next_bio;
    struct bio_st *prev_bio;
    int references;
    unsigned long num_read;
    unsigned long num_write;
    CRYPTO_EX_DATA ex_data;
} BIO;

/* Reads one line from a data channel into `in` (room for `inl` characters), through its kind's own function, telling
   a watcher function before and after when there is one. Out: its length; -2 when the channel cannot do this or is
   not set up.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA2E98.c func_00BA2E98
int BIO_gets(BIO *b, char *in, int inl) {
    int i;
    long (*cb)();
    if (((b == ((void *)0)) || (b->method == ((void *)0))) || (b->method->bgets == ((void *)0))) {
        ERR_put_error(32, 102, 111, (void *)0, 0);
        return -2;
    }
    cb = b->callback;
    if ((cb != ((void *)0)) && ((i = (int)cb(b, 0x05, in, inl, 0L, 1L)) <= 0)) {
        return i;
    }
    if (!b->init) {
        ERR_put_error(32, 102, 110, (void *)0, 0);
        return -2;
    }
    i = b->method->bgets(b, in, inl);
    if (cb != ((void *)0)) {
        i = (int)cb(b, 0x05 | 0x80, in, inl, 0L, (long)i);
    }
    return i;
}

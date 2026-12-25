// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCF088.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl_init_wbio_buffer: creates or resets the buffering BIO used during handshakes and puts it on or takes it off
   the write chain.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF088.c.
   Words: BIO: SSL-C's stand-in for a file or a network line, so code reads and writes without caring which; SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions; error report a/b/c: a note kept in a list for a developer (no
   player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up
   from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st BIO_METHOD;

typedef struct bio_st BIO;

extern BIO *BIO_new(BIO_METHOD *type);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

extern long BIO_int_ctrl(BIO *bp, int cmd, long larg, int iarg);

extern BIO *BIO_push(BIO *b, BIO *append);

extern BIO *BIO_pop(BIO *b);

extern BIO_METHOD *BIO_f_buffer(void);

typedef struct ssl_st SSL;

extern struct ssl_st {
    unsigned char reserved_00[16];
    BIO *wbio;
    BIO *bbio;
    unsigned char reserved_18[216];
};

/* Puts a holding channel before a connection's write channel, so the small messages of the opening exchange go out
   together. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCF088.c func_00BCF088
int ssl_init_wbio_buffer(SSL *s, int push) {
    BIO *bbio;
    /* Make the write buffer (a BIO that holds data back until it is flushed) on first use; when it is already in the
       write chain, take it out for now. */
    if (s->bbio == 0) {
        bbio = BIO_new(BIO_f_buffer());
        if (bbio == 0) {
            return 0;
        }
        s->bbio = bbio;
    } else {
        bbio = s->bbio;
        if (s->bbio == s->wbio) {
            s->wbio = BIO_pop(s->wbio);
        }
    }
    /* Empty it (command 1, reset) and give it room for 2048 bytes (command 117); when that fails, try 1 byte. */
    (int)BIO_ctrl(bbio, 1, 0, 0);
    if ((!BIO_int_ctrl(bbio, 117, 2048, 1)) && (!BIO_int_ctrl(bbio, 117, 1, 0))) {
        /* Error report 20/184/2055 (SSL): the memory blocks code it called failed. */
        ERR_put_error(20, 184, 2055, 0, 0);
        return 0;
    }
    /* Put the buffer in front of the write channel when asked, or take it out. */
    if (push) {
        if (s->wbio != bbio) {
            s->wbio = BIO_push(bbio, s->wbio);
        }
    } else {
        if (s->wbio == bbio) {
            s->wbio = BIO_pop(bbio);
        }
    }
    return 1;
}

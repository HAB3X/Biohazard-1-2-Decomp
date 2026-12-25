// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCDB08.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_set_bio: sets the read and write BIOs, freeing the old ones and detaching the handshake buffer first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDB08.c.
   Words: BIO: SSL-C's stand-in for a file or a network line, so code reads and writes without caring which; SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct bio_st {
    unsigned char reserved_00[36];
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;

extern void BIO_free_all(BIO *a);

typedef struct ssl_st {
    unsigned char reserved_00[12];
    BIO *rbio;
    BIO *wbio;
    BIO *bbio;
    unsigned char reserved_18[152];
} SSL;

/* Gives a secure connection the data channels it reads from and writes to, freeing the old ones.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sceHTTPSOpen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCDB08.c func_00BCDB08
void SSL_set_bio(SSL *s, BIO *rbio, BIO *wbio) {
    if (s->bbio != ((void *)0)) {
        if (s->wbio == s->bbio) {
            s->wbio = s->wbio->next_bio;
            s->bbio->next_bio = (void *)0;
        }
    }
    if ((s->rbio != ((void *)0)) && (s->rbio != rbio)) {
        BIO_free_all(s->rbio);
    }
    if (((s->wbio != ((void *)0)) && (s->wbio != wbio)) && (s->rbio != s->wbio)) {
        BIO_free_all(s->wbio);
    }
    s->rbio = rbio;
    s->wbio = wbio;
}

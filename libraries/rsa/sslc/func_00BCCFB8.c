// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCCFB8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_peek: returns buffered application data without consuming it, reading a record first if none is held.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCCFB8.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct ssl_st {
    unsigned char reserved_00[84];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;

typedef struct ssl3_record_st {
    int type;
    unsigned int length;
    unsigned int off;
    unsigned char *data;
    unsigned char *input;
    unsigned char *comp;
} SSL3_RECORD;

typedef struct ssl3_ctx_st {
    unsigned char reserved_00[180];
    SSL3_RECORD rrec;
    unsigned char reserved_cc[660];
} SSL3_CTX;

extern int ssl3_read(SSL *s, char *buf, int len);

/* Looks at waiting application data on an SSL 3 or TLS connection without taking it. Out: the bytes copied.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   sslc_extra_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCCFB8.c func_00BCCFB8
int ssl3_peek(SSL *s, char *buf, int len) {
    SSL3_RECORD *rr;
    int n;
    rr = &s->s3->rrec;
    if ((rr->length == 0) || (rr->type != 23)) {
        n = ssl3_read(s, buf, 1);
        if (n <= 0) {
            return n;
        }
        rr->length++;
        rr->off--;
    }
    if (((unsigned int)len) > rr->length) {
        n = rr->length;
    } else {
        n = len;
    }
    memcpy(buf, &rr->data[rr->off], (unsigned int)n);
    return n;
}

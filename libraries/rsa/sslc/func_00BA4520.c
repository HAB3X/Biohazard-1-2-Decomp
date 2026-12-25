// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4520.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_CTX_init: clears a context of scratch numbers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4520.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct bignum_ctx {
    int tos;
    unsigned char reserved_0004[260];
    int flags;
    unsigned char reserved_010c[4];
} BN_CTX;

/* Clears a pool of 12 scratch big numbers (see BN_CTX_new): every number empty, none borrowed, no marks.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4520.c func_00BA4520
void BN_CTX_init(BN_CTX *ctx) {
    memset(ctx, 0, sizeof(BN_CTX));
    ctx->tos = 0;
    ctx->flags = 0;
}

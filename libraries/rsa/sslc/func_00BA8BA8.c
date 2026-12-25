// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA8BA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_mod_mul: (a * b) mod m through a scratch number, squaring when both operands are the same.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA8BA8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int BN_mod(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);

extern int BN_mul(BIGNUM *r, BIGNUM *a, BIGNUM *b, BN_CTX *ctx);

extern int BN_sqr(BIGNUM *r, BIGNUM *a, BN_CTX *ctx);

/* Multiplies two big numbers and takes the remainder by a third (`m`), using a scratch number from the pool `ctx`;
   when both numbers are the same one, it squares instead, which is faster. Out: 1, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA8BA8.c func_00BA8BA8
int BN_mod_mul(BIGNUM *ret, BIGNUM *a, BIGNUM *b, BIGNUM *m, BN_CTX *ctx) {
    BIGNUM *t;
    int r = 0;
    t = &ctx->bn[ctx->tos++];
    if (a == b) {
        if (!BN_sqr(t, a, ctx)) {
            goto err;
        }
    } else {
        if (!BN_mul(t, a, b, ctx)) {
            goto err;
        }
    }
    if (!BN_mod(ret, t, m, ctx)) {
        goto err;
    }
    r = 1;
err:
    ctx->tos--;

    return r;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA3648.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_sub: signed r = a - b, choosing BN_uadd or BN_usub (larger magnitude first) from the two signs.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3648.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int BN_ucmp(BIGNUM *a, BIGNUM *b);

extern BIGNUM *bn_expand2(BIGNUM *b, int bits);

extern int BN_uadd(BIGNUM *r, BIGNUM *a, BIGNUM *b);

extern int BN_usub(BIGNUM *r, BIGNUM *a, BIGNUM *b);

/* Subtracts big number `b` from `a` into `r`, taking their plus or minus signs into account: when the signs differ it
   adds the sizes (BN_uadd) and takes `a`'s sign; when they match it subtracts the smaller size from the larger
   (BN_usub) and sets the sign by which was larger. Out: 1, or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA3648.c func_00BA3648
int BN_sub(BIGNUM *r, BIGNUM *a, BIGNUM *b) {
    int max;
    int add = 0;
    int neg = 0;
    BIGNUM *tmp;
    if (a->neg) {
        if (b->neg) {
            tmp = a;
            a = b;
            b = tmp;
        } else {
            add = 1;
            neg = 1;
        }
    } else {
        if (b->neg) {
            add = 1;
            neg = 0;
        }
    }
    if (add) {
        if (!BN_uadd(r, a, b)) {
            return 0;
        }
        r->neg = neg;
        return 1;
    }
    max = (a->top > b->top) ? (a->top) : (b->top);
    if (((max <= r->max) ? (r) : (bn_expand2(r, max))) == 0) {
        return 0;
    }
    if (BN_ucmp(a, b) < 0) {
        if (!BN_usub(r, b, a)) {
            return 0;
        }
        r->neg = 1;
    } else {
        if (!BN_usub(r, a, b)) {
            return 0;
        }
        r->neg = 0;
    }
    return 1;
}

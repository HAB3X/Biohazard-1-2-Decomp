// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4AE0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_cmp: signed comparison of two numbers; a null number sorts after a real one.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4AE0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Compares two big numbers, taking their plus or minus signs into account; a missing number counts as the largest.
   Out: 1 when `a` is bigger, 0 when equal, -1 when `b` is bigger.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4AE0.c func_00BA4AE0
int BN_cmp(BIGNUM *a, BIGNUM *b) {
    int i;
    int gt;
    int lt;
    unsigned long t1;
    unsigned long t2;
    if ((a == 0) || (b == 0)) {
        if (a != 0) {
            return -1;
        } else if (b != 0) {
            return 1;
        } else {
            return 0;
        }
    };
    if (a->neg != b->neg) {
        if (a->neg) {
            return -1;
        } else {
            return 1;
        }
    }
    if (a->neg == 0) {
        gt = 1;
        lt = -1;
    } else {
        gt = -1;
        lt = 1;
    }
    if (a->top > b->top) {
        return gt;
    }
    if (a->top < b->top) {
        return lt;
    }
    for (i = a->top - 1; i >= 0; i--) {
        t1 = a->d[i];
        t2 = b->d[i];
        if (t1 > t2) {
            return gt;
        }
        if (t1 < t2) {
            return lt;
        }
    }

    return 0;
}

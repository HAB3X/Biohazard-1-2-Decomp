// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4A70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_ucmp: compares two magnitudes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4A70.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Compares the sizes of two big numbers (as if both were positive). Out: 0 when equal. When they have different
   numbers of pieces, the difference in pieces (any number, above 0 when `a` is bigger); else 1 when `a` is bigger and
   -1 when `b` is.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4A70.c func_00BA4A70
int BN_ucmp(BIGNUM *a, BIGNUM *b) {
    int i;
    unsigned long t1;
    unsigned long t2;
    unsigned long *ap;
    unsigned long *bp;
    i = a->top - b->top;
    if (i != 0) {
        return i;
    }
    ap = a->d;
    bp = b->d;
    for (i = a->top - 1; i >= 0; i--) {
        t1 = ap[i];
        t2 = bp[i];
        if (t1 != t2) {
            return (t1 > t2) ? (1) : (-1);
        }
    }

    return 0;
}

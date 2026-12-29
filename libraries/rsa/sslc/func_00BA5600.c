// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA5600.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_MONT_CTX_new: allocates and initialises a Montgomery context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5600.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - Montgomery speed-up: a way of doing many multiply-and-take-remainder sums against the same number quickly.
   Longer explanations: libraries/README.md. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

typedef struct bn_mont_ctx_st {
    int use_word;
    int ri;
    unsigned char reserved_08[4];
    BIGNUM RR;                  /* 0x0C */
    BIGNUM N;                   /* 0x20 */
    BIGNUM Ni;                  /* 0x34 */
    unsigned long n0;           /* 0x48 */
    int flags;                  /* 0x50 */
} BN_MONT_CTX;

extern void BN_MONT_CTX_init(BN_MONT_CTX *ctx);

/* Makes an empty record for the Montgomery speed-up (a way of doing many multiply-and-take-remainder steps quickly).
   Out: the record, or nothing when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen. */
// src: PES6 src/overlays/https/func_00BA5600.c func_00BA5600
BN_MONT_CTX *BN_MONT_CTX_new() {
    BN_MONT_CTX *ret;
    if ((ret = (BN_MONT_CTX *)R_malloc(sizeof(BN_MONT_CTX))) == 0) {
        return (void *)0;
    }
    BN_MONT_CTX_init(ret);
    ret->flags = 0x01;
    return ret;
}

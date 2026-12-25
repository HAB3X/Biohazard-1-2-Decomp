// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4558.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_CTX_free: wipes the context's scratch numbers and frees the context if it was allocated.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4558.c.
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

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void BN_clear_free(BIGNUM *a);

/* Wipes and frees the 12 scratch big numbers of a pool; the pool's own record is freed only when mark 1 says BN_CTX_new
   made it.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4558.c func_00BA4558
void BN_CTX_free(BN_CTX *c) {
    int i;
    for (i = 0; i < 12; i++) {
        BN_clear_free(&c->bn[i]);
    }

    if (c->flags & 0x01) {
        R_free((char *)c);
    }
}

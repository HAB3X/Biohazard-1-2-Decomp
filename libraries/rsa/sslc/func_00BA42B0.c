// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA42B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_clear_free: wipes a number's words and its header, then frees whichever of the two the number owns.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA42B0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);

/* Wipes a big number's pieces to zero, then frees it, so no secret is left in memory. The pieces' memory is freed
   unless mark 0x02 says it is fixed memory the number does not own; the number's record is wiped and freed only when
   mark 0x01 says the library made it.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA42B0.c func_00BA42B0
void BN_clear_free(BIGNUM *a) {
    int i;
    if (a == 0) {
        return;
    }
    if (a->d != 0) {
        memset(a->d, 0, a->max * (sizeof(a->d[0])));
        if (!(a->flags & 0x02)) {
            R_free((char *)a->d);
        }
    }
    i = a->flags & 0x01;
    memset(a, 0, sizeof(BIGNUM));
    if (i) {
        R_free((char *)a);
    }
}

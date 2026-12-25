// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA8FA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_default_init: initialises the big number library once, guarded by a flag it clears.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA8FA8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

M2C_UNK BN_library_init(M2C_UNK *);

extern s32 D_007153D0;

extern char D_0071B500[];

/* Runs the big-number code's set-up once: the first time (while the mark D_007153D0 is still set) it clears the mark
   and hands the default table (D_0071B500, four words) to the set-up, BN_library_init; later calls do nothing. Out: 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA8FA8.c func_00BA8FA8
s32 BN_default_init(void) {
    if (D_007153D0 != 0) {
        D_007153D0 = 0;
        BN_library_init(((void *)D_0071B500));
    }
    return 0;
}

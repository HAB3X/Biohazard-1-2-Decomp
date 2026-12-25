// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BD4F20.c */
/* netdnas: says whether a DES key is one of the sixteen weak or semi-weak keys in the overlay's table. RCOM 1.1.0, the
   crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4F20.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00758990 f2_D_00744790
#endif

#include "http/ssleay_091b_types.h"

extern int memcmp(const void *a, const void *b, size_t length);
extern des_cblock D_00758990[16];                                      /* the weak keys: 0101..01, FEFE..FE, ... */

/* Says whether a DES key (8 bytes) is one of the 16 known weak keys: keys that scramble so poorly that scrambling twice
   gives the original back. Out: 1 when it is, else 0.
   Likely library name: des_is_weak_key (SSLeay's set_key.c function checks the same table of weak keys).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD4F20.c func_00BD4F20
int func_00704B38(des_cblock *key) {
    int i;
    for (i = 0; i < 16; i++) {
        if (memcmp(D_00758990[i], key, sizeof(des_cblock)) == 0) {
            return 1;
        }
    }

    return 0;
}

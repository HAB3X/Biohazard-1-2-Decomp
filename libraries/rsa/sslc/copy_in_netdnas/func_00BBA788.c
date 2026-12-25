// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BBA788.c */
/* netdnas: drops one reference to a public or private key object and frees it with its key when none is left. The
   source path is ./evp/p_lib.c. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA788.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - lock: a mark that stops two jobs changing the same record at once.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0A40 func_006E0178
#define D_007770E0 f2_D_0074D3E0
#define func_006EA7E0 func_006D9F18
#define func_006F0730 func_006DFE68
#endif

#include "ssl/netdnas_sslc.h"

extern void func_006EA7E0(EVP_PKEY *pkey); /* likely EVP_PKEY_free_it */
extern char D_007770E0[];                  /* "./evp/../evp/p_lib.c" */

/* Lets go of a key record (a public or private key). The record counts its users: this takes one away, holding the
   key records' lock so no other job changes the count at the same time, and frees the key's parts and the record when
   no user is left.
   Likely library name: EVP_PKEY_free (SSLeay's p_lib.c function, with the user count in the same place).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA788.c func_00BBA788
void func_006EA778(EVP_PKEY *pkey) {
    if (pkey != 0) {
        if (func_006F0730(&pkey->references, -1, 0xA, D_007770E0, 0xF2) <= 0) {
            func_006EA7E0(pkey);
            func_006F0A40(pkey);
        }
    }
}

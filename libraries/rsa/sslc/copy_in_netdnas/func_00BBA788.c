// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BBA788.c */
/* netdnas: drops one reference to a public or private key object and frees it with its key when none is left. The
   source path is ./evp/p_lib.c. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA788.c.
   The words these comments use are explained in libraries/README.md.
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

/* Lets go of a key record. Counts one user of the record out (with the library's lock held) and frees the record
   when nobody is left.
   likely: EVP_PKEY_free (high; counted release in p_lib.c under the EVP_PKEY lock; references at 0x8 as in SSLeay)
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

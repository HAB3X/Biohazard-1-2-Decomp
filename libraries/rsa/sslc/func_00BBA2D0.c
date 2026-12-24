// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA2D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_size: the largest signature or encryption size of an RSA or DSA key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA2D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int RSA_size(RSA *);

extern int DSA_size(DSA *);

/* Gives the most bytes a signature by this key can take; 0 for no key or another kind.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA2D0.c func_00BBA2D0
int EVP_PKEY_size(EVP_PKEY *pkey) {
    if (pkey == 0) {
        return 0;
    }
    if (pkey->type == 6) {
        return RSA_size(pkey->pkey.rsa);
    } else if (pkey->type == 116) {
        return DSA_size(pkey->pkey.dsa);
    }
    return 0;
}

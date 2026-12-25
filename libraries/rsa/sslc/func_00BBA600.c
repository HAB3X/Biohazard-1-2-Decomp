// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA600.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_assign: hands a key structure of the given type to an EVP key, freeing the one it held.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA600.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int EVP_PKEY_type(int type);

extern void EVP_PKEY_free_it(EVP_PKEY *x);

/* Puts a key of a given kind into a key record, freeing any key it held. Out: 1; 0 for no record.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA600.c func_00BBA600
int EVP_PKEY_assign(EVP_PKEY *pkey, int type, char *key) {
    if (pkey == 0) {
        return 0;
    }
    if (pkey->pkey.ptr != 0) {
        EVP_PKEY_free_it(pkey);
    }
    pkey->type = EVP_PKEY_type(type);
    pkey->save_type = type;
    pkey->pkey.ptr = key;
    return 1;
}

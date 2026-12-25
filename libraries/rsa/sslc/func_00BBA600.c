// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA600.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_PKEY_assign: hands a key structure of the given type to an EVP key, freeing the one it held.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA600.c.
   Words: EVP: SSL-C's one front door to every scrambling and fingerprint method. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int EVP_PKEY_type(int type);

extern void EVP_PKEY_free_it(EVP_PKEY *x);

/* Puts a key of a given kind into a key record, freeing any key it held. Out: 1; 0 for no record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by SSL_EVP_PKEY_assign.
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

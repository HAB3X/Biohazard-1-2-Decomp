// cc: ee-gcc2.9-991111 -Os -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDA10.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_CTX_cleanup_ex_data: frees the registered extra-data functions of store contexts.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA10.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void sk_pop_free(void *, void (*)(void *));

extern void *D_00719AB8;

extern s32 D_00719ABC[];

extern void CRYPTO_EX_DATA_FUNCS_free(void *);

/* Drops the reserved extra-data slots of chain-checking records. Out: 1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDDA10.c func_00BDDA10
s32 X509_STORE_CTX_cleanup_ex_data(void) {
    if (D_00719AB8 != 0) {
        sk_pop_free(D_00719AB8, &CRYPTO_EX_DATA_FUNCS_free);
        D_00719AB8 = 0;
        D_00719ABC[0] = 0;
    }
    return 1;
}

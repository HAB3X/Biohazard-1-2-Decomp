// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD8788_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_CTX_get_ex_new_index: registers an extra-data index for certificate store contexts.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8788.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/stack.h"

extern int CRYPTO_get_ex_new_index(int idx, STACK **sk, long argl, char *argp, int (*new_func)(), int (*dup_func)(),
                                   void (*free_func)());

extern int D_00719ABC;

extern STACK *D_00719AB8;

/* Reserves a new extra-data slot on chain-checking records. Out: the slot's number.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8788.c func_00BD8788
int X509_STORE_CTX_get_ex_new_index(long argl, char *argp, int (*new_func)(), int (*dup_func)(), void (*free_func)()) {
    D_00719ABC++;
    return CRYPTO_get_ex_new_index(D_00719ABC - 1, &D_00719AB8, argl, argp, new_func, dup_func, free_func);
}

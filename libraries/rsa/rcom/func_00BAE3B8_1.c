// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BAE3B8_1.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE3B8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

M2C_UNK R_rand_free(s32);

extern s32 R_rand_get_default(void);

/* Frees the library's usual random-byte maker (the routines and state that make random bytes for keys and connections),
   when the library shuts down. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE3B8.c func_00BAE3B8
s32 R_rand_lib_cleanup(void) {
    R_rand_free(R_rand_get_default());
    return 0;
}

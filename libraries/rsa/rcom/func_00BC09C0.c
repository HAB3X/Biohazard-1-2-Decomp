// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC09C0.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The memory routines are the ones
   the library takes, resizes and gives back memory with; the game gives its own when the secure web program starts
   (https_init_common).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC09C0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern s32 D_00718684;

extern s32 D_00718688;

/* Gives the two registered routines for memory that holds secrets (take and give back), each into the caller's place
   when one is given.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC09C0.c func_00BC09C0
void R_get_locked_mem_functions(s32 *mallocOut, s32 *freeOut) {
    if (mallocOut != NULL) {
        *mallocOut = D_00718684;
    }
    if (freeOut != NULL) {
        *freeOut = D_00718688;
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0988.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The memory routines are the ones
   the library takes, resizes and gives back memory with; the game gives its own when the secure web program starts
   (https_init_common).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0988.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern s32 D_0071868C;

extern s32 D_00718690;

extern s32 D_00718694;

/* Gives the three registered memory routines (take, resize, give back), each into the caller's place when one is given.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0988.c func_00BC0988
void R_get_mem_functions(s32 *mallocOut, s32 *reallocOut, s32 *freeOut) {
    if (mallocOut != NULL) {
        *mallocOut = D_0071868C;
    }
    if (reallocOut != NULL) {
        *reallocOut = D_00718690;
    }
    if (freeOut != NULL) {
        *freeOut = D_00718694;
    }
}

// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFBE98_1.c */
/* netdnas: mixes 8 bytes into 8 others. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Mixes 8 bytes into 8 others with "exclusive or" (each bit of the second flips where the first has a 1, so doing it
   twice gives the start back). The chaining rules use it: they mix each block of data with the scrambled block before
   it, so equal blocks do not come out equal. Out: the place of the second 8 bytes, now mixed.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BFBE98.c func_00BFBE98
u8 *func_0073E878(const u8 *source, u8 *destination) {
    s32 i;

    for (i = 0; i < 8; ++i) {
        destination[i] ^= source[i];
    }
    return destination;
}

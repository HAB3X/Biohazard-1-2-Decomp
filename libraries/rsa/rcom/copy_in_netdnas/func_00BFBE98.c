// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFBE98.c */
/* netdnas: XORs eight bytes of a key or block into the destination and returns it.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Mixes 8 bytes into 8 others with "exclusive or"; the chaining rules use it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BFBE98.c func_00BFBE98
u8 *func_0072E540(const u8 *source, u8 *destination) {
    s32 i;

    for (i = 0; i < 8; ++i) {
        destination[i] ^= source[i];
    }
    return destination;
}

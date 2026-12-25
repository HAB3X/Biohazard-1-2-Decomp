// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFBE98_f2.c */
/* insdnas: XORs eight bytes of a key or block into the destination and returns it. File 2's insdnas copy of
   netdnas's func_0072E540.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Mixes 8 bytes into 8 others with "exclusive or"; the chaining rules use it.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BFBE98.c func_00BFBE98
u8 *func_006D39C8(const u8 *source, u8 *destination) {
    s32 i;

    for (i = 0; i < 8; ++i) {
        destination[i] ^= source[i];
    }
    return destination;
}

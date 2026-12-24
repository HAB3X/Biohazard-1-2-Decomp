// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFBE98_1.c */
/* netdnas: XORs eight bytes of a key or block into the destination and returns it.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BFBE98.c func_00BFBE98
u8 *func_0073E878(const u8 *source, u8 *destination) {
    s32 i;

    for (i = 0; i < 8; ++i) {
        destination[i] ^= source[i];
    }
    return destination;
}

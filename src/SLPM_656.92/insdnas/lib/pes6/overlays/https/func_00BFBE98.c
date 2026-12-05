// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/types.h"

// src: PES6 src/overlays/https/func_00BFBE98.c func_00BFBE98
u8 *func_006D39C8(const u8 *source, u8 *destination) {
    s32 i;
    for (i = 0; i < 8; ++i)
        destination[i] ^= source[i];
    return destination;
}

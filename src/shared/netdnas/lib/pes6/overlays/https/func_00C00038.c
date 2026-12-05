// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/types.h"

// src: PES6 src/overlays/https/func_00C00038.c func_00C00038
void func_007326E0(u32 *out, const u8 *in) {
    *out = ((u32)in[0] << 24) | ((u32)in[1] << 16) | ((u32)in[2] << 8) | in[3];
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1128.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC1128 R_DIAG_check_stack
#include "pes6/types.h"

extern u32 D_007186B0;
extern s32 D_00720728;
extern s32 D_0072072C;
extern s32 D_00720730;


// src: PES6 src/overlays/https/func_00BC1128.c func_00BC1128
s32 func_00BC1128(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 < (u32)D_007186B0) {
        D_007186B0 = arg0;
        D_00720730 = arg1;
        D_00720728 = arg2;
        D_0072072C = arg3;
    }
    return 0;
}

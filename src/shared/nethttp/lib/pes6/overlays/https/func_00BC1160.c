// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1160.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC1160 R_DIAG_get_stack_low_water_mark
#include "pes6/types.h"
extern s32 D_007186B4[], D_007186B0[], D_00720730[], D_00720728[], D_0072072C[];

// src: PES6 src/overlays/https/func_00BC1160.c func_00BC1160
s32 func_00BC1160(s32 *span, s32 *first, s32 *second, s32 *third) {
    if (!D_007186B4[0])
        return 0x275d;
    if (span)
        *span = D_007186B4[0] - D_007186B0[0];
    if (first)
        *first = D_00720730[0];
    if (second)
        *second = D_00720728[0];
    if (third)
        *third = D_0072072C[0];
    return 0;
}

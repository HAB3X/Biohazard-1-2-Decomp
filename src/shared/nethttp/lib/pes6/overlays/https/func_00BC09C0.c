// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC09C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3F1C4 D_00718684
#define D_00C3F1C8 D_00718688
#define func_00BC09C0 R_get_locked_mem_functions
#include "pes6/m2c.h"

extern s32 D_00C3F1C4;
extern s32 D_00C3F1C8;


// src: PES6 src/overlays/https/func_00BC09C0.c func_00BC09C0
void func_00BC09C0(s32 *arg0, s32 *arg1) {
    if (arg0 != NULL) {
        *arg0 = D_00C3F1C4;
    }
    if (arg1 != NULL) {
        *arg1 = D_00C3F1C8;
    }
}

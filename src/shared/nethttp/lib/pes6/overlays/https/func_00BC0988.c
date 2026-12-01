// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0988.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3F1CC D_0071868C
#define D_00C3F1D0 D_00718690
#define D_00C3F1D4 D_00718694
#define func_00BC0988 R_get_mem_functions
#include "pes6/m2c.h"

extern s32 D_00C3F1CC;
extern s32 D_00C3F1D0;
extern s32 D_00C3F1D4;


// src: PES6 src/overlays/https/func_00BC0988.c func_00BC0988
void func_00BC0988(s32 *arg0, s32 *arg1, s32 *arg2) {
    if (arg0 != NULL) {
        *arg0 = D_00C3F1CC;
    }
    if (arg1 != NULL) {
        *arg1 = D_00C3F1D0;
    }
    if (arg2 != NULL) {
        *arg2 = D_00C3F1D4;
    }
}

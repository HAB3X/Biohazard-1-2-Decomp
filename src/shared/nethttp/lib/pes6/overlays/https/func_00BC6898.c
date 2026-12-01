// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC6898.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBFE50 R_EITEMS_add
#define func_00BC6898 RSA_set
#include "pes6/m2c.h"

s32 func_00BBFE50(s32, M2C_UNK, s32, M2C_UNK, s32, s32, M2C_UNK);


// src: PES6 src/overlays/https/func_00BC6898.c func_00BC6898
s32 func_00BC6898(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return func_00BBFE50(M2C_FIELD(arg0, s32 *, 4), 0x10, arg1, 0, arg2, arg3, 0x12) == 0;
}

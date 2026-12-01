// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1228.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0358 R_time
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC1228 R_time_new
#include "pes6/m2c.h"

s32 func_00BC0358(s32);
s32 func_00BC0A38(M2C_UNK);
M2C_UNK func_00BC0A88(s32);


// src: PES6 src/overlays/https/func_00BC1228.c func_00BC1228
s32 func_00BC1228(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;

    temp_v0 = func_00BC0A38(0xC);
    var_v0 = 0;
    if (temp_v0 != 0) {
        temp_v0_2 = func_00BC0358(temp_v0);
        var_v0 = temp_v0_2;
        if (temp_v0_2 == 0) {
            func_00BC0A88(temp_v0);
            var_v0 = temp_v0_2;
        }
    }
    return var_v0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD070.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCD070 ssl3_part_read
#include "pes6/m2c.h"


// src: PES6 src/overlays/https/func_00BCD070.c func_00BCD070
s32 func_00BCD070(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = 3;
    if (arg1 < 0) {
        return arg1;
    }
    M2C_FIELD(arg0, s32 *, 0x40) = (s32)(M2C_FIELD(arg0, s32 *, 0x40) + arg1);
    return 0;
}

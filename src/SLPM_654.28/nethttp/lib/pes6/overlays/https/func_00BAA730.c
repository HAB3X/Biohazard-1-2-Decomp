// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA730.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA730 BUF_MEM_consume
#include "pes6/m2c.h"

M2C_UNK func_001C4730__as_memcpy(s32, s32, s32) __asm__("memcpy");
M2C_UNK func_001C4730__as_memcpy(s32, s32, s32);


// src: PES6 src/overlays/https/func_00BAA730.c func_00BAA730
s32 func_00BAA730(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_a2;

    temp_a2 = M2C_FIELD(arg0, s32 *, 0);
    if (arg2 < temp_a2) {
        if (arg1 != 0) {
            func_001C4730__as_memcpy(arg1, M2C_FIELD(arg0, s32 *, 4), arg2);
        }
        temp_a0 = M2C_FIELD(arg0, s32 *, 4);
        func_001C4730__as_memcpy(temp_a0, temp_a0 + arg2, M2C_FIELD(arg0, s32 *, 0) - arg2);
        M2C_FIELD(arg0, s32 *, 0) = (s32)(M2C_FIELD(arg0, s32 *, 0) - arg2);
    } else {
        if (arg1 != 0) {
            func_001C4730__as_memcpy(arg1, M2C_FIELD(arg0, s32 *, 4), temp_a2);
        }
        M2C_FIELD(arg0, s32 *, 0) = 0;
    }
    return arg2;
}

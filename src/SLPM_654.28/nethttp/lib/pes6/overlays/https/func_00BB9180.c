// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9180.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA0E28 BER_ITEMS_encode
#define func_00BA1820 BER_ITEMS_recalc_length
#define func_00BB9180 OP_CTX_encode
#include "pes6/m2c.h"

s32 func_00BA0E28(s32, s32, s64 *, s32);
s64 func_00BA1820(s32);


// src: PES6 src/overlays/https/func_00BB9180.c func_00BB9180
s32 func_00BB9180(void *arg0, s32 arg1, s64 *arg2, s32 arg3) {
    s64 temp_v0;

    temp_v0 = func_00BA1820(M2C_FIELD(arg0, s32 *, 0x10));
    if (arg2 != NULL) {
        *arg2 = temp_v0;
    }
    if (arg1 == 0) {
        return 0;
    }
    return func_00BA0E28(M2C_FIELD(arg0, s32 *, 0x10), arg1, arg2, arg3);
}

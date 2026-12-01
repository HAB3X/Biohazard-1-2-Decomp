// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1678.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA1678 BER_ITEM_set_prefix_byte
#include "pes6/m2c.h"


// src: PES6 src/overlays/https/func_00BA1678.c func_00BA1678
void func_00BA1678(void *arg0, s32 arg1) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0x16);
    if (!(temp_v1 & 4)) {
        M2C_FIELD(arg0, u8 *, 0x16) = (u8)(temp_v1 | 4);
        M2C_FIELD(arg0, s64 *, 0) = (s64)(M2C_FIELD(arg0, s64 *, 0) + 1);
    }
    M2C_FIELD(arg0, s8 *, 0x17) = (s8)arg1;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD99D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A60 R_realloc
#define func_00BD99D8 sk_dup
#define func_00BD9A70 sk_new
#include "pes6/m2c.h"

M2C_UNK func_001C4730__as_memcpy(s32, s32, s32) __asm__("memcpy");
M2C_UNK func_001C4730__as_memcpy(s32, s32, s32);
s32 func_00BC0A60(s32, s32, M2C_UNK);
void *func_00BD9A70(s32);


// src: PES6 src/overlays/https/func_00BD99D8.c func_00BD99D8
void *func_00BD99D8(void *arg0) {
    s32 temp_v0_2;
    void *temp_v0;

    temp_v0 = func_00BD9A70(M2C_FIELD(arg0, s32 *, 0x10));
    if (temp_v0 != NULL) {
        temp_v0_2 = func_00BC0A60(M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(arg0, s32 *, 0xC) * 4, 0);
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0, s32 *, 4) = temp_v0_2;
            M2C_FIELD(temp_v0, s32 *, 0) = (s32)M2C_FIELD(arg0, s32 *, 0);
            func_001C4730__as_memcpy(temp_v0_2, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 0) * 4);
            M2C_FIELD(temp_v0, s32 *, 8) = (s32)M2C_FIELD(arg0, s32 *, 8);
            M2C_FIELD(temp_v0, s32 *, 0xC) = (s32)M2C_FIELD(arg0, s32 *, 0xC);
            M2C_FIELD(temp_v0, s32 *, 0x10) = (s32)M2C_FIELD(arg0, s32 *, 0x10);
            return temp_v0;
        }
    }
    return NULL;
}

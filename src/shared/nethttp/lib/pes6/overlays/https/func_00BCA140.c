// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA140.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A88 R_free
#define func_00BCA140 ssl2_free
#include "pes6/m2c.h"

s32 func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");
extern s32 func_001C48E8__as_memset(s32 *, s32, s32);

M2C_UNK func_00BC0A88(s32 *);


// src: PES6 src/overlays/https/func_00BCA140.c func_00BCA140
void func_00BCA140(void *arg0) {
    s32 *temp_a0;
    s32 *temp_a0_2;
    s32 *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 **, 0x50);
    temp_a0 = M2C_FIELD(temp_s0, s32 **, 0x30);
    if (temp_a0 != NULL) {
        func_00BC0A88(temp_a0);
    }
    temp_a0_2 = M2C_FIELD(temp_s0, s32 **, 0x34);
    if (temp_a0_2 != NULL) {
        func_00BC0A88(temp_a0_2);
    }
    func_001C48E8__as_memset(temp_s0, 0, 0x130);
    func_00BC0A88(temp_s0);
    M2C_FIELD(arg0, s32 **, 0x50) = NULL;
}

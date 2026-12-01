// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5708.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BB5708 HMAC_free
#define func_00BC0A88 R_free
#include "pes6/m2c.h"

s32 func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");
extern s32 func_001C48E8__as_memset(s32 *, s32, s32);

M2C_UNK func_00BB48D0(s32);
M2C_UNK func_00BC0A88(s32 *);


// src: PES6 src/overlays/https/func_00BB5708.c func_00BB5708
void func_00BB5708(s32 *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    temp_a0 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_a0 != 0) {
        func_00BB48D0(temp_a0);
    }
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_a0_2 != 0) {
        func_00BB48D0(temp_a0_2);
    }
    temp_a0_3 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_a0_3 != 0) {
        func_00BB48D0(temp_a0_3);
    }
    func_001C48E8__as_memset(arg0, 0, 0x58);
    func_00BC0A88(arg0);
}

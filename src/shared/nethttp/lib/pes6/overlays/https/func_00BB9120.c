// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9120.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA1198 BER_ITEMS_SK_init
#define func_00BA14B0 BER_ITEMS_SK_free
#define func_00BB9120 OP_CTX_reset
#include "pes6/m2c.h"

s32 func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");
extern s32 func_001C48E8__as_memset(s32 *, s32, s32);
extern void func_00BA1198(void *, s32, s32, s32);

M2C_UNK func_00BA14B0(void *);


// src: PES6 src/overlays/https/func_00BB9120.c func_00BB9120
void func_00BB9120(void *arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 8;
    func_00BA14B0(temp_s1);
    func_00BA1198(temp_s1, 0, 0, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = -1;
    func_001C48E8__as_memset(arg0 + 0x48, 0, 0x80);
}

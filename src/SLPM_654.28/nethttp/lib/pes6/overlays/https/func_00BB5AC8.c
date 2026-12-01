// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5AC8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB47A0 EVP_MD_CTX_init
#define func_00BB5AC8 HMAC_cleanup
#include "pes6/m2c.h"

s32 func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");
extern s32 func_001C48E8__as_memset(s32 *, s32, s32);

M2C_UNK func_00BB47A0(s32);


// src: PES6 src/overlays/https/func_00BB5AC8.c func_00BB5AC8
void func_00BB5AC8(void *arg0) {
    func_00BB47A0(M2C_FIELD(arg0, s32 *, 4));
    func_00BB47A0(M2C_FIELD(arg0, s32 *, 8));
    func_00BB47A0(M2C_FIELD(arg0, s32 *, 0xC));
    func_001C48E8__as_memset(arg0 + 0x18, 0, 0x40);
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDAE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C405F8 D_00719AB8
#define func_00BB5098 CRYPTO_new_ex_data
#define func_00BDDAE8 X509_STORE_CTX_init
#include "pes6/m2c.h"

s32 func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");
extern s32 func_001C48E8__as_memset(s32 *, s32, s32);
extern void func_00BB5098(s32, s32, s32);

extern s32 D_00C405F8;


// src: PES6 src/overlays/https/func_00BDDAE8.c func_00BDDAE8
void func_00BDDAE8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *temp_s1;

    temp_s1 = arg0 + 0x2C;
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 8) = arg2;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = arg3;
    M2C_FIELD(arg0, s32 *, 0x10) = 0xA;
    func_001C48E8__as_memset(temp_s1, 0, 8);
    func_00BB5098(D_00C405F8, arg0, (s32)temp_s1);
}

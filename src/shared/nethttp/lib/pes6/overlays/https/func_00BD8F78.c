// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8F78.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C4048C D_0071994C
#define func_00BABE90 SSLCERT_free
#define func_00BB4FC0 CRYPTO_free_ex_data
#define func_00BC0778 R_locked_add
#define func_00BC0A88 R_free
#define func_00BC1288 R_time_free
#define func_00BCD3E8 ssl_cert_free
#define func_00BD8F78 SSL_SESSION_free
#define func_00BDA038 sk_free
#include "pes6/m2c.h"

M2C_UNK func_001C48E8__as_memset(void *, M2C_UNK, M2C_UNK) __asm__("memset");
M2C_UNK func_001C48E8__as_memset(void *, M2C_UNK, M2C_UNK);
M2C_UNK func_00BABE90(s32);
M2C_UNK func_00BB4FC0(s32, void *, s32);
s32 func_00BC0778(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK func_00BC0A88(void *);
M2C_UNK func_00BC1288(s32);
M2C_UNK func_00BCD3E8(s32);
M2C_UNK func_00BDA038(s32);
extern s32 D_00C4048C;
extern char D_0071F558[];


// src: PES6 src/overlays/https/func_00BD8F78.c func_00BD8F78
void func_00BD8F78(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;

    if (func_00BC0778(arg0 + 0x98, -1, 0xE, ((void *)D_0071F558), 0x172) <= 0) {
        func_00BB4FC0(D_00C4048C, arg0, arg0 + 0xBC);
        func_001C48E8__as_memset(arg0 + 8, 0, 8);
        func_001C48E8__as_memset(arg0 + 0x14, 0, 0x30);
        func_001C48E8__as_memset(arg0 + 0x48, 0, 0x20);
        temp_a0 = M2C_FIELD(arg0, s32 *, 0xA8);
        if (temp_a0 != 0) {
            func_00BC1288(temp_a0);
        }
        temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x90);
        if (temp_a0_2 != 0) {
            func_00BCD3E8(temp_a0_2);
        }
        temp_a0_3 = M2C_FIELD(arg0, s32 *, 0x94);
        if (temp_a0_3 != 0) {
            func_00BABE90(temp_a0_3);
        }
        temp_a0_4 = M2C_FIELD(arg0, s32 *, 0xB8);
        if (temp_a0_4 != 0) {
            func_00BDA038(temp_a0_4);
        }
        func_001C48E8__as_memset(arg0, 0, 0xD0);
        func_00BC0A88(arg0);
    }
}

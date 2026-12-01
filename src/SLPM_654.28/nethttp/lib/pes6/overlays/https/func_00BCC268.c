// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC268.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BC0A88 R_free
#define func_00BCC268 ssl3_free
#define func_00BCC458 ssl3_tmp_free
#include "pes6/m2c.h"
#include "pes6/https/ssl_lifetime.h"

s32 func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");
extern s32 func_001C48E8__as_memset(s32 *, s32, s32);

M2C_UNK func_00BB48D0(s32);
M2C_UNK func_00BC0A88(s32 *);


// src: PES6 src/overlays/https/func_00BCC268.c func_00BCC268
void func_00BCC268(SSL *arg0) {
    s32 *temp_a0;
    s32 *temp_v0_3;
    s32 *temp_v0_4;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x54), s32 *, 0xF8);
    if (temp_v0 != 0) {
        func_00BB48D0(temp_v0);
    }
    temp_v0_2 = M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x54), s32 *, 0xFC);
    if (temp_v0_2 != 0) {
        func_00BB48D0(temp_v0_2);
    }
    temp_v0_3 = M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x54), s32 **, 0x94);
    if (temp_v0_3 != NULL) {
        func_00BC0A88(temp_v0_3);
    }
    temp_v0_4 = M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x54), s32 **, 0xAC);
    if (temp_v0_4 != NULL) {
        func_00BC0A88(temp_v0_4);
    }
    temp_a0 = M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x54), s32 **, 0xC8);
    if (temp_a0 != NULL) {
        func_00BC0A88(temp_a0);
    }
    func_00BCC458(arg0);
    func_001C48E8__as_memset(M2C_FIELD(arg0, s32 **, 0x54), 0, 0x198);
    func_00BC0A88(M2C_FIELD(arg0, s32 **, 0x54));
    M2C_FIELD(arg0, s32 **, 0x54) = NULL;
}

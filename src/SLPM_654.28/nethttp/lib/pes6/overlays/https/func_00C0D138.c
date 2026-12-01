// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0D138.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCD948 SSL_free
#define func_00BCDDA0 SSL_shutdown
#define func_00BCE720 SSL_CTX_free
#define func_00C0D138 sceHTTPSClose
#include "pes6/m2c.h"

M2C_UNK func_00BCD948(s32);
M2C_UNK func_00BCDDA0(s32);
M2C_UNK func_00BCE720(s32);


// src: PES6 src/overlays/https/func_00C0D138.c func_00C0D138
s32 func_00C0D138(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x170);
    if (temp_a0 != 0) {
        func_00BCDDA0(temp_a0);
        func_00BCD948(M2C_FIELD(arg0, s32 *, 0x170));
        M2C_FIELD(arg0, s32 *, 0x170) = 0;
    }
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x16C);
    if (temp_a0_2 != 0) {
        func_00BCE720(temp_a0_2);
        M2C_FIELD(arg0, s32 *, 0x16C) = 0;
    }
    return 0;
}

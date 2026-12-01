// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0D0F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCDD00 SSL_read
#define func_00C0D0F0 sceHTTPSRecv
#include "pes6/m2c.h"

s32 func_00BCDD00(s32);


// src: PES6 src/overlays/https/func_00C0D0F0.c func_00C0D0F0
s32 func_00C0D0F0(void *arg0) {
    s32 temp_v0;

    temp_v0 = func_00BCDD00(M2C_FIELD(arg0, s32 *, 0x170));
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, s32 *, 0x168) = -0x7D2;
    }
    return temp_v0;
}

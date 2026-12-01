// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE1D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAE1D0 crypto_sslc_digest_set_info
#include "pes6/m2c.h"


// src: PES6 src/overlays/https/func_00BAE1D0.c func_00BAE1D0
s32 func_00BAE1D0(void *arg0, s32 arg1, s32 *arg2) {
    s32 var_a3;

    var_a3 = 0;
    if (arg1 == 1) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s32 *, 0x14) = (s32)*arg2;
    } else if (arg1 == 0xB) {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0), s32 *, 8) = (s32)*arg2;
    } else {
        var_a3 = 0x2722;
    }
    return var_a3;
}

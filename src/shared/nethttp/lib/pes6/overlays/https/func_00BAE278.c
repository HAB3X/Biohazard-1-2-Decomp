// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE278.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAE278 crypto_sslc_dh_get_info
#define func_00BBE078 PK_get_info
#include "pes6/m2c.h"

s32 func_00BBE078(s32, M2C_UNK, M2C_UNK, s32);


// src: PES6 src/overlays/https/func_00BAE278.c func_00BAE278
s32 func_00BAE278(void *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 1) {
        return func_00BBE078(M2C_FIELD(arg0, s32 *, 0x1C), 0x103, 0, arg2);
    }
    return 0x2722;
}

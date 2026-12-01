// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD96F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBA328 EVP_PKEY_save_parameters
#define func_00BCF2F8 SSL_feature_test
#define func_00BD96F0 SSL_EVP_PKEY_save_parameters
#include "pes6/m2c.h"

s32 func_00BBA328(s32, s32);
s32 func_00BCF2F8(M2C_UNK);


// src: PES6 src/overlays/https/func_00BD96F0.c func_00BD96F0
s32 func_00BD96F0(s32 arg0, s32 arg1) {
    if (func_00BCF2F8(2) != 0) {
        return func_00BBA328(arg0, arg1);
    }
    return 0;
}

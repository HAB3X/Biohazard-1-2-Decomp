// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD6F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD6F0 crypto_sslc_decrypt
#define func_00BB3F00 EVP_EncryptUpdate
#include "pes6/m2c.h"

M2C_UNK func_00BB3F00(s32, s32, s32, s32, s32);


// src: PES6 src/overlays/https/func_00BAD6F0.c func_00BAD6F0
s32 func_00BAD6F0(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_00BB3F00(M2C_FIELD(arg0, s32 *, 0x1C), arg3, arg4, arg1, arg2);
    return 0;
}

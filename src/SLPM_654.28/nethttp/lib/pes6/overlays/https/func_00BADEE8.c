// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BADEE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BADEE8 crypto_sslc_cipher_ctx_final
#define func_00BB42C0 EVP_CIPHER_CTX_free
#include "pes6/m2c.h"

M2C_UNK func_00BB42C0(s32);


// src: PES6 src/overlays/https/func_00BADEE8.c func_00BADEE8
s32 func_00BADEE8(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x1C);
    if (temp_a0 != 0) {
        func_00BB42C0(temp_a0);
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE248.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAE248 crypto_sslc_rsa_ctx_final
#define func_00BBDD68 PK_CTX_free
#include "pes6/m2c.h"

M2C_UNK func_00BBDD68(s32);


// src: PES6 src/overlays/https/func_00BAE248.c func_00BAE248
s32 func_00BAE248(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x1C);
    if (temp_a0 != 0) {
        func_00BBDD68(temp_a0);
    }
    return 0;
}

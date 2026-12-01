// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE3B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAE3B8 crypto_sslc_random_ctx_final
#define func_00BC0F80 R_rand_free
#define func_00BC1088 R_rand_get_default
#include "pes6/m2c.h"

M2C_UNK func_00BC0F80(s32);
extern s32 func_00BC1088(void);


// src: PES6 src/overlays/https/func_00BAE3B8.c func_00BAE3B8
s32 func_00BAE3B8(void) {
    func_00BC0F80(func_00BC1088());
    return 0;
}

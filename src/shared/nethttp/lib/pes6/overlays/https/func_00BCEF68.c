// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEF68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BCEF68 ssl_bad_method
#include "pes6/m2c.h"

M2C_UNK func_00BB3380(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);


// src: PES6 src/overlays/https/func_00BCEF68.c func_00BCEF68
s32 func_00BCEF68(void) {
    func_00BB3380(0x14, 0xA1, 0x22, 0, 0);
    return 0;
}

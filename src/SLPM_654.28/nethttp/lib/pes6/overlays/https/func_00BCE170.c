// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE170.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCE170 SSL_get_ciphers
#include "pes6/m2c.h"


// src: PES6 src/overlays/https/func_00BCE170.c func_00BCE170
s32 func_00BCE170(void *arg0) {
    s32 var_v0;
    void *temp_a0;

    if ((arg0 == NULL) || (var_v0 = M2C_FIELD(arg0, s32 *, 0x60), (var_v0 == 0))) {
        temp_a0 = M2C_FIELD(arg0, void **, 0xDC);
        var_v0 = 0;
        if (temp_a0 != NULL) {
            var_v0 = M2C_FIELD(temp_a0, s32 *, 0x10);
        }
    }
    return var_v0;
}

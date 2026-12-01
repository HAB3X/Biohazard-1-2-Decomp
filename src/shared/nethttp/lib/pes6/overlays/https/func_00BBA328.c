// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA328.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBA328 EVP_PKEY_save_parameters
#include "pes6/m2c.h"


// src: PES6 src/overlays/https/func_00BBA328.c func_00BBA328
s32 func_00BBA328(void *arg0, s32 arg1) {
    s32 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0) == 0x74) {
        temp_v0 = M2C_FIELD(arg0, s32 *, 0x10);
        if (arg1 >= 0) {
            M2C_FIELD(arg0, s32 *, 0x10) = arg1;
            return temp_v0;
        }
        return temp_v0;
    }
    return 0;
}

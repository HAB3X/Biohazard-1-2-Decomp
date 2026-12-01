// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB640.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAB640 sslcert_name_entry_get_info
#include "pes6/m2c.h"


// src: PES6 src/overlays/https/func_00BAB640.c func_00BAB640
s32 func_00BAB640(void *arg0, void *arg1, void *arg2) {
    s32 var_a3;

    var_a3 = 0;
    if (arg1 != NULL) {
        var_a3 = 1;
        M2C_FIELD(arg1, s32 *, 0) = 6;
        M2C_FIELD(arg1, s32 *, 0x10) = (s32)M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x10);
        M2C_FIELD(arg1, s64 *, 8) = (s64)M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0xC);
    }
    if (arg2 != NULL) {
        var_a3 = 1;
        M2C_FIELD(arg2, s32 *, 0) = (s32)M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4);
        M2C_FIELD(arg2, s32 *, 0x10) = (s32)M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 8);
        M2C_FIELD(arg2, s64 *, 8) = (s64)M2C_FIELD(M2C_FIELD(arg0, void **, 8), u32 *, 0);
    }
    return var_a3;
}

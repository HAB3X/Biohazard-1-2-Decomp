// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD2E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD2E8 crypto_sslc_dh_key_exch_init
#define func_00BBD440 PK_METH_dh
#define func_00BBDDD0 PK_CTX_set
#define func_00BBFE50 R_EITEMS_add
#define func_00BC1088 R_rand_get_default
#include "pes6/m2c.h"

extern s32 func_00BBD440(void);
M2C_UNK func_00BBDDD0(s32, s32, s32, M2C_UNK, M2C_UNK);
M2C_UNK func_00BBFE50(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, M2C_UNK, M2C_UNK);
extern s32 func_00BC1088(void);


// src: PES6 src/overlays/https/func_00BAD2E8.c func_00BAD2E8
s32 func_00BAD2E8(void *arg0, s32 arg1) {
    s32 var_s2;

    var_s2 = 0;
    if (arg1 == 0) {
        var_s2 = 0x2721;
    } else if (M2C_FIELD(arg0, s32 *, 0x1C) == 0) {
        var_s2 = 0x2722;
    } else {
        func_00BBFE50(arg1, 1, 2, 0, func_00BC1088(), 0, 0);
        func_00BBDDD0(M2C_FIELD(arg0, s32 *, 0x1C), func_00BBD440(), arg1, 0, 0);
    }
    return var_s2;
}

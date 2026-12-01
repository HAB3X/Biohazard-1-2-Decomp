// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA84F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA5690 BN_MONT_CTX_free
#define func_00BA84F8 bn_mont_ctx_free_word
#define func_00BC0A88 R_free
#include "pes6/m2c.h"

M2C_UNK func_00BA5690(s32);
M2C_UNK func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BA84F8.c func_00BA84F8
s32 func_00BA84F8(void *arg0) {
    void *temp_a0;
    void *temp_a0_2;

    func_00BA5690(M2C_FIELD(arg0, s32 *, 0x10));
    temp_a0 = M2C_FIELD(arg0, void **, 0x14);
    if (temp_a0 != NULL) {
        func_00BC0A88(temp_a0);
    }
    temp_a0_2 = M2C_FIELD(arg0, void **, 0x18);
    if (temp_a0_2 != NULL) {
        func_00BC0A88(temp_a0_2);
    }
    func_00BC0A88(arg0);
    return 0;
}

// cc: ee-gcc2.9-991111 -Os -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5690.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4338 BN_free
#define func_00BA5690 BN_MONT_CTX_free
#define func_00BC0A88 R_free
#include "pes6/m2c.h"

M2C_UNK func_00BA4338(s32);
M2C_UNK func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BA5690.c func_00BA5690
void func_00BA5690(void *arg0) {
    func_00BA4338(arg0 + 0xC);
    func_00BA4338(arg0 + 0x20);
    func_00BA4338(arg0 + 0x34);
    if (M2C_FIELD(arg0, s32 *, 0x50) & 1) {
        func_00BC0A88(arg0);
    }
}

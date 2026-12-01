// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5648.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4480 BN_init
#define func_00BA5648 BN_MONT_CTX_init
#include "pes6/m2c.h"

extern void func_00BA4480(s32);


// src: PES6 src/overlays/https/func_00BA5648.c func_00BA5648
void func_00BA5648(s32 arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    func_00BA4480(arg0 + 0xC);
    func_00BA4480(arg0 + 0x20);
    func_00BA4480(arg0 + 0x34);
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
}

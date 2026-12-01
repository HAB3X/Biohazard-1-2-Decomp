// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2260.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD1A0 get_common_global
#define func_00BB2260 DSA_free
#define func_00BB3380 ERR_put_error
#include "pes6/m2c.h"

extern void *func_00BAD1A0(void);
extern void func_00BB3380(s32, s32, s32, s32, s32);


// src: PES6 src/overlays/https/func_00BB2260.c func_00BB2260
void func_00BB2260(s32 arg0) {
    M2C_UNK (*temp_v0)(s32);

    temp_v0 = M2C_FIELD(func_00BAD1A0(), M2C_UNK(**)(s32), 0x24);
    if (temp_v0 == NULL) {
        func_00BB3380(0xA, 0x67, 0xE, 0, 0);
        return;
    }
    temp_v0(arg0);
}

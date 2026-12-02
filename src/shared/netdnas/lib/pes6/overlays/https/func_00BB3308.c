// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3308.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C4ACF8 D_00776038
#define func_00BAD1A0 func_006DD668
#define func_00BB6148 func_006E6138
#define func_00BC0748 func_006F0700
#include "pes6/m2c.h"

extern void *func_00BAD1A0(void);

M2C_UNK func_00BB6148(s32);
M2C_UNK func_00BC0748(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
extern char D_00C4ACF8[];


// src: PES6 src/overlays/https/func_00BB3308.c func_00BB3308
void func_006E37D0(void) {
    s32 temp_a0;
    void *temp_s0;

    temp_s0 = func_00BAD1A0();
    func_00BC0748(9, 1, ((void *)D_00C4ACF8), 0x13E);
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_a0 != 0) {
        func_00BB6148(temp_a0);
        M2C_FIELD(temp_s0, s32 *, 4) = 0;
    }
    func_00BC0748(0xA, 1, ((void *)D_00C4ACF8), 0x14D);
}

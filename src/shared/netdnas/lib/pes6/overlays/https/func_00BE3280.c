// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE3280.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C4E660 D_007798C0
#define func_00B9F690 func_006D0028
#define func_00BC0778 func_006F0730
#define func_00BC0A88 func_006F0A40
#define func_00BE0280 func_0070F138
#define func_00BE0BD0 func_0070FA88
#include "pes6/m2c.h"

M2C_UNK func_00B9F690(s32);
s32 func_00BC0778(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK func_00BC0A88(void *);
M2C_UNK func_00BE0280(s32);
M2C_UNK func_00BE0BD0(s32);
extern char D_00C4E660[];


// src: PES6 src/overlays/https/func_00BE3280.c func_00BE3280
void func_00712138(void *arg0) {
    void *temp_a0;

    if (arg0 != NULL) {
        if (func_00BC0778(arg0 + 0x14, -1, 3, ((void *)D_00C4E660), 0x6B) <= 0) {
            func_00BE0BD0(M2C_FIELD(arg0, s32 *, 4));
            func_00BE0280(M2C_FIELD(arg0, s32 *, 8));
            func_00B9F690(M2C_FIELD(arg0, s32 *, 0xC));
            temp_a0 = M2C_FIELD(arg0, void **, 0x18);
            if (temp_a0 != NULL) {
                func_00BC0A88(temp_a0);
            }
            func_00BC0A88(arg0);
        }
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA788.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C4BDD0 D_007770E0
#define func_00BBA7F0 func_006EA7E0
#define func_00BC0778 func_006F0730
#define func_00BC0A88 func_006F0A40
#include "pes6/m2c.h"

M2C_UNK func_00BBA7F0(s32);
s32 func_00BC0778(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK func_00BC0A88(s32);
extern char D_00C4BDD0[];


// src: PES6 src/overlays/https/func_00BBA788.c func_00BBA788
void func_006EA778(s32 arg0) {
    if (arg0 != 0) {
        if (func_00BC0778(arg0 + 8, -1, 0xA, ((void *)D_00C4BDD0), 0xF2) <= 0) {
            func_00BBA7F0(arg0);
            func_00BC0A88(arg0);
        }
    }
}

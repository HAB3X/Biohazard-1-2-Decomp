// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1A28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C4AC80 D_00775FC0
#define func_00BBDD68 func_006EDD20
#define func_00BBFDA0 func_006EFD58
#define func_00BC0778 func_006F0730
#define func_00BC0A88 func_006F0A40
#include "pes6/m2c.h"

M2C_UNK func_00BBDD68(s32);
M2C_UNK func_00BBFDA0(s32);
s32 func_00BC0778(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK func_00BC0A88(void *);
extern char D_00C4AC80[];


// src: PES6 src/overlays/https/func_00BB1A28.c func_00BB1A28
void func_006E1EF0(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;

    if (arg0 != NULL) {
        if (func_00BC0778(arg0 + 0x10, -1, 0x17, ((void *)D_00C4AC80), 0x70) <= 0) {
            temp_a0 = M2C_FIELD(arg0, s32 *, 0xC);
            if (temp_a0 != 0) {
                func_00BBDD68(temp_a0);
            }
            temp_a0_2 = M2C_FIELD(arg0, s32 *, 4);
            if (temp_a0_2 != 0) {
                func_00BBFDA0(temp_a0_2);
            }
            func_00BC0A88(arg0);
        }
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1A28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB1A28 DH_free
#define func_00BBDD68 PK_CTX_free
#define func_00BBFDA0 R_EITEMS_free
#define func_00BC0778 R_locked_add
#define func_00BC0A88 R_free
#include "pes6/m2c.h"

M2C_UNK func_00BBDD68(s32);
M2C_UNK func_00BBFDA0(s32);
s32 func_00BC0778(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK func_00BC0A88(void *);
extern char D_0071C110[];


// src: PES6 src/overlays/https/func_00BB1A28.c func_00BB1A28
void func_00BB1A28(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;

    if (arg0 != NULL) {
        if (func_00BC0778(arg0 + 0x10, -1, 0x17, ((void *)D_0071C110), 0x70) <= 0) {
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

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC05D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3F1BC app_locks
#define func_00BC05D8 R_lock_num
#define func_00BC0748 R_lock_ctrl
#include "pes6/m2c.h"

M2C_UNK func_00BC0748(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
extern s32 *D_00C3F1BC;
extern char D_0071D598[];


// src: PES6 src/overlays/https/func_00BC05D8.c func_00BC05D8
s32 func_00BC05D8(void) {
    s32 var_s0;

    func_00BC0748(9, 0x18, ((void *)D_0071D598), 0xC4);
    var_s0 = 0x1B;
    if (D_00C3F1BC != NULL) {
        var_s0 = *D_00C3F1BC + 0x1B;
    }
    func_00BC0748(0xA, 0x18, ((void *)D_0071D598), 0xCA);
    return var_s0;
}

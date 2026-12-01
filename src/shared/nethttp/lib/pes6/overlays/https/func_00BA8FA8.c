// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA8FA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA7238 BN_library_init
#define func_00BA8FA8 BN_default_init
#include "pes6/m2c.h"

M2C_UNK func_00BA7238(M2C_UNK *);
extern s32 D_007153D0;
extern char D_0071B500[];


// src: PES6 src/overlays/https/func_00BA8FA8.c func_00BA8FA8
s32 func_00BA8FA8(void) {
    if (D_007153D0 != 0) {
        D_007153D0 = 0;
        func_00BA7238(((void *)D_0071B500));
    }
    return 0;
}

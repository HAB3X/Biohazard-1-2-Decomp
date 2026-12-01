// cc: ee-gcc2.9-991111 -O2
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libpad/func_00195960.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005CA9EC D_00718604
#define func_00195960 R_locked_add_set_cb
#include "pes6/m2c.h"

extern char D_005CA9EC[];


// src: PES6 src/overlays/ntgui2eu/sdk/libpad/func_00195960.c func_00195960
s32 func_00195960(s32 arg0) {
    (*(s32 *)D_005CA9EC) = arg0;
    return 1;
}

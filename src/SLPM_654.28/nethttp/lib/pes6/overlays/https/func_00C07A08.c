// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07A08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00C07A08 sceHTTPIsAbsoluteURI
#define func_00C08E60 sceHTTPLibStrcasesub
#include "pes6/types.h"

extern s32 func_00C08E60(s32, s32);

extern char D_0071A338[];


// src: PES6 src/overlays/https/func_00C07A08.c func_00C07A08
s32 func_00C07A08(s32 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return func_00C08E60(arg0, (s32)((void *)D_0071A338)) == 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC8218.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC8218 ssl2_get_client_method
#define func_00BC8248 SSLv2_client_method
#include "pes6/types.h"

extern s32 func_00BC8248(void);


// src: PES6 src/overlays/https/func_00BC8218.c func_00BC8218
s32 func_00BC8218(s32 arg0) {
    if (arg0 == 2) {
        return func_00BC8248();
    }
    return 0;
}

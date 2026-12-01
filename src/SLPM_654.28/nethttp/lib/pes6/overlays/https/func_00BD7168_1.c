// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7168.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001C1AE8 __sceNetGlueErrnoLoc
#define func_00BD7168 SIO_sock_should_retry
#define func_00BD71A8 SIO_sock_non_fatal_error
#include "pes6/types.h"

s32 *func_001C1AE8(s32);
s32 func_00BD71A8(s32);


// src: PES6 src/overlays/https/func_00BD7168.c func_00BD7168
s32 func_00BD7168(s32 arg0) {
    s32 temp_a0;

    temp_a0 = (u32)(arg0 + 1) < 2U;
    if (temp_a0 != 0) {
        return func_00BD71A8(*func_001C1AE8(temp_a0));
    }
    return 0;
}

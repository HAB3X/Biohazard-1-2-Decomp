// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDDA0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCDDA0 SSL_shutdown
#define func_00BCF270 SSL_state
#include "pes6/m2c.h"

extern s32 func_00BCF270(void *);


// src: PES6 src/overlays/https/func_00BCDDA0.c func_00BCDDA0
u32 func_00BCDDA0(s32 arg0) {
    if (arg0 != 0) {
        if (!(func_00BCF270((void *)arg0) & 0x3000) || (M2C_FIELD(arg0, s64 *, 0x100) & 0x40000)) {
            return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32(**)(s32), 0x24)(arg0);
        }
        return 1;
    }
    return 1;
}

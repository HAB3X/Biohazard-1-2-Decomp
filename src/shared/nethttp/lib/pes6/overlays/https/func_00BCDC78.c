// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDC78.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCD5F8 ssl_clear_internal
#define func_00BCDC78 SSL_connect
#define func_00BCF270 SSL_state
#include "pes6/m2c.h"

extern void func_00BCD5F8(s32, s32);
extern s32 func_00BCF270(void *);


// src: PES6 src/overlays/https/func_00BCDC78.c func_00BCDC78
void func_00BCDC78(s32 arg0) {
    if (!(func_00BCF270((void *)arg0) & 0x3000) || (func_00BCF270((void *)arg0) & 0x4000)) {
        func_00BCD5F8(arg0, 0);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 8), M2C_UNK(**)(s32), 0x14)(arg0);
}

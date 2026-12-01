// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BDDA98 X509_STORE_CTX_new
#include "pes6/m2c.h"

extern void func_00BB3380(s32, s32, s32, s32, s32);

s32 func_00BC0A38(M2C_UNK);


// src: PES6 src/overlays/https/func_00BDDA98.c func_00BDDA98
s32 func_00BDDA98(void) {
    s32 temp_v0;

    temp_v0 = func_00BC0A38(0x34);
    if (temp_v0 == 0) {
        func_00BB3380(0xB, 0xEA, 0x21, 0, 0);
    }
    return temp_v0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBFA58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBFA58 R_EITEMS_new
#define func_00BC0A38 R_malloc
#include "pes6/m2c.h"

s32 func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");
extern s32 func_001C48E8__as_memset(s32 *, s32, s32);

s32 *func_00BC0A38(M2C_UNK);


// src: PES6 src/overlays/https/func_00BBFA58.c func_00BBFA58
s32 *func_00BBFA58(void) {
    s32 *temp_v0;

    temp_v0 = func_00BC0A38(0x18);
    if (temp_v0 == NULL) {
        return NULL;
    }
    func_001C48E8__as_memset(temp_v0, 0, 0x18);
    M2C_FIELD(temp_v0, s32 *, 0x14) = 1;
    return temp_v0;
}

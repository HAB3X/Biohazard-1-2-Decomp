// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E8D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E8D0 ASN1_OBJECT_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#include "pes6/m2c.h"

extern void func_00BB3380(s32, s32, s32, s32, s32);

void *func_00BC0A38(M2C_UNK);


// src: PES6 src/overlays/https/func_00B9E8D0.c func_00B9E8D0
void *func_00B9E8D0(void) {
    void *temp_v0;

    temp_v0 = func_00BC0A38(0x18);
    if (temp_v0 == NULL) {
        func_00BB3380(0xD, 0x71, 0x21, 0, 0);
        return NULL;
    }
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 1;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    return temp_v0;
}

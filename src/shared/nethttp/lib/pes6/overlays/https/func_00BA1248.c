// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1248.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA1248 BER_ITEMS_append
#include "pes6/m2c.h"


// src: PES6 src/overlays/https/func_00BA1248.c func_00BA1248
void func_00BA1248(void *arg0, void *arg1) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(arg1, void **, 0x18) = temp_v1;
    if (temp_v1 != NULL) {
        M2C_FIELD(temp_v1, u8 *, 0x16) = (u8)(M2C_FIELD(temp_v1, u8 *, 0x16) | 8);
    }
    M2C_FIELD(arg1, void **, 0x1C) = (void *)M2C_FIELD(arg0, void **, 0x1C);
    M2C_FIELD(arg0, void **, 0x1C) = arg1;
}

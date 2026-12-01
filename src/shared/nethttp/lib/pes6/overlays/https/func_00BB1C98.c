// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1C98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB1C98 DH_generate_key
#define func_00BBDDD0 PK_CTX_set
#define func_00BBDF90 PK_phase1
#include "pes6/m2c.h"

M2C_UNK func_00BBDDD0(s32, s32, s32, M2C_UNK, M2C_UNK);
s32 func_00BBDF90(s32, M2C_UNK);


// src: PES6 src/overlays/https/func_00BB1C98.c func_00BB1C98
s32 func_00BB1C98(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x14);
    if (!(temp_v1 & 0x100)) {
        M2C_FIELD(arg0, s32 *, 0x14) = (s32)(temp_v1 | 0x100);
        func_00BBDDD0(M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, s32 *, 8),
                      M2C_FIELD(arg0, s32 *, 4), 0, 0);
    }
    return func_00BBDF90(M2C_FIELD(arg0, s32 *, 0xC), 0) == 0;
}

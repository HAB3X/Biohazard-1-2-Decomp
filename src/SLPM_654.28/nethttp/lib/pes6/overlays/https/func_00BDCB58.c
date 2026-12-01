// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCB58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDCB58 X509_subject_name_cmp
#define func_00BDCBB0 X509_NAME_cmp
#include "pes6/m2c.h"

extern s32 func_00BDCBB0(s32, s32);


// src: PES6 src/overlays/https/func_00BDCB58.c func_00BDCB58
s32 func_00BDCB58(void *arg0, void *arg1) {
    return func_00BDCBB0(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14),
                         M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 0x14));
}

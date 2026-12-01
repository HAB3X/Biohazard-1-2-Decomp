// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE778.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8168 OBJ_nid2obj
#define func_00BDE778 X509_NAME_get_index_by_NID
#define func_00BDE7C8 X509_NAME_get_index_by_OBJ
#include "pes6/types.h"

s32 func_00BB8168(s32);
s32 func_00BDE7C8(s32, s32, s32);


// src: PES6 src/overlays/https/func_00BDE778.c func_00BDE778
s32 func_00BDE778(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = func_00BB8168(arg1);
    if (temp_v0 == 0) {
        return -2;
    }
    return func_00BDE7C8(arg0, temp_v0, arg2);
}

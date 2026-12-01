// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC150.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCC150 ssl3_get_cipher
#include "pes6/m2c.h"

extern char D_00718C38[];


// src: PES6 src/overlays/https/func_00BCC150.c func_00BCC150
void *func_00BCC150(u32 arg0) {
    if (arg0 < 0x23U) {
        return ((0x22 - arg0) * 0x28) + ((void *)D_00718C38);
    }
    return NULL;
}

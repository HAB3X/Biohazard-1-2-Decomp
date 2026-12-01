// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCE98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDCE98 X509_get_notBefore_str
#define func_00BDD038 X509_get_notBefore
#include "pes6/m2c.h"

extern void *func_00BDD038(void *);


// src: PES6 src/overlays/https/func_00BDCE98.c func_00BDCE98
s32 func_00BDCE98(void *arg0) {
    return M2C_FIELD(func_00BDD038(arg0), s32 *, 8);
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD458.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A88 R_free
#define func_00BDD458 cleanup
#define func_00BE3280 X509_free
#include "pes6/m2c.h"

M2C_UNK func_00BC0A88(void *);
M2C_UNK func_00BE3280(s32);


// src: PES6 src/overlays/https/func_00BDD458.c func_00BDD458
void func_00BDD458(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) == 1) {
        func_00BE3280(M2C_FIELD(arg0, s32 *, 4));
    }
    func_00BC0A88(arg0);
}

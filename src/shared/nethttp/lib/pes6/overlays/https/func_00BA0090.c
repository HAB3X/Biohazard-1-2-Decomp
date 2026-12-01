// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0090.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E938 ASN1_OBJECT_free
#define func_00B9F690 ASN1_STRING_free
#define func_00BA0090 X509_NAME_ENTRY_free
#define func_00BC0A88 R_free
#include "pes6/m2c.h"

M2C_UNK func_00B9E938(s32);
M2C_UNK func_00B9F690(s32);
M2C_UNK func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BA0090.c func_00BA0090
void func_00BA0090(void *arg0) {
    if (arg0 != NULL) {
        func_00B9E938(M2C_FIELD(arg0, s32 *, 4));
        func_00B9F690(M2C_FIELD(arg0, s32 *, 8));
        func_00BC0A88(arg0);
    }
}

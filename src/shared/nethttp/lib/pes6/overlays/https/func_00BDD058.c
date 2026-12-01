// cc: ee-gcc2.96 -O2 -fno-optimize-sibling-calls
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD058.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8398 OBJ_obj2nid
#define func_00BBA6E0 EVP_PKEY_type
#define func_00BDD058 X509_get_signature_type
#include "pes6/m2c.h"

extern s32 func_00BB8398(void *);
extern s32 func_00BBA6E0(s32);


// src: PES6 src/overlays/https/func_00BDD058.c func_00BDD058
void func_00BDD058(void *arg0) {
    func_00BBA6E0(func_00BB8398(*M2C_FIELD(arg0, void ***, 8)));
}

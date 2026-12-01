// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEC18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E938 ASN1_OBJECT_free
#define func_00BB89C8 OBJ_dup
#define func_00BDEC18 X509_EXTENSION_set_object
#include "pes6/m2c.h"

M2C_UNK func_00B9E938(s32);
s32 func_00BB89C8(s32);


// src: PES6 src/overlays/https/func_00BDEC18.c func_00BDEC18
s32 func_00BDEC18(s32 *arg0, s32 arg1) {
    if ((arg0 == NULL) || (arg1 == 0)) {
        return 0;
    }
    func_00B9E938(*arg0);
    *arg0 = func_00BB89C8(arg1);
    return 1;
}

// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB78D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3DACC names_hash
#define func_00BB6818 lh_strhash
#define func_00BB78D0 obj_name_hash

#include "pes6/https/object_names.h"

extern unsigned long func_00BB6818(char *c);
extern STACK *D_00C3DACC;

// src: PES6 src/overlays/https/func_00BB78D0.c func_00BB78D0
unsigned long func_00BB78D0(OBJ_NAME *a) {
    unsigned long ret;
    unsigned long (*hash)();
    if ((D_00C3DACC != 0) && (D_00C3DACC->num > a->type)) {
        hash = (unsigned long (*)())D_00C3DACC->data[a->type];
        ret = hash(a->name);
    } else {
        ret = func_00BB6818(a->name);
    }
    ret ^= a->type;
    return ret;
}

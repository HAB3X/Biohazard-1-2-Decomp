// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDED20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8398 OBJ_obj2nid
#define func_00BDED20 X509v3_data_type_by_OBJ
#define func_00BDED58 X509v3_data_type_by_NID

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BB8398(ASN1_OBJECT *o);
extern int func_00BDED58(int nid);


// src: PES6 src/overlays/https/func_00BDED20.c func_00BDED20
int func_00BDED20(ASN1_OBJECT *obj) {
    int nid;
    nid = func_00BB8398(obj);
    if (nid == (-1))
        return -1;
    return func_00BDED58(nid);
}

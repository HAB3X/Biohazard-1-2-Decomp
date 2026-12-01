// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF6B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8168 OBJ_nid2obj
#define func_00BDF6B8 X509_NAME_get_text_by_NID
#define func_00BDF718 X509_NAME_get_text_by_OBJ

#include "pes6/https/ssleay_091b_types.h"

extern ASN1_OBJECT *func_00BB8168(int n);
typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;
extern int func_00BDF718(X509_NAME *name, ASN1_OBJECT *obj, char *buf, int len);


// src: PES6 src/overlays/https/func_00BDF6B8.c func_00BDF6B8
int func_00BDF6B8(X509_NAME *name, int nid, char *buf, int len) {
    ASN1_OBJECT *obj;
    obj = func_00BB8168(nid);
    if (obj == 0)
        return -1;
    return func_00BDF718(name, obj, buf, len);
}

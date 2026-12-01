// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE7C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8B50 OBJ_cmp
#define func_00BDE7C8 X509v3_get_ext_by_OBJ

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BB8B50(ASN1_OBJECT *a, ASN1_OBJECT *b);


// src: PES6 src/overlays/https/func_00BDE7C8.c func_00BDE7C8
int func_00BDE7C8(STACK *sk, ASN1_OBJECT *obj, int lastpos) {
    int n;
    X509_EXTENSION *ex;
    if (sk == 0)
        return -1;
    lastpos++;
    if (lastpos < 0)
        lastpos = 0;
    n = sk->num;
    for (; lastpos < n; lastpos++) {
        ex = (X509_EXTENSION *)sk->data[lastpos];
        if (func_00BB8B50(ex->object, obj) == 0)
            return lastpos;
    }

    return -1;
}

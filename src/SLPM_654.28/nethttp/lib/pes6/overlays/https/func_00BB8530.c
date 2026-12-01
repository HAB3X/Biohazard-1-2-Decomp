// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8530.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8530 obj_cmp

#include "pes6/https/ssleay_091b_types.h"

int func_001C4698__as_memcmp(const void *, const void *, size_t) __asm__("memcmp");
extern int func_001C4698__as_memcmp(const void *, const void *, size_t);


// src: PES6 src/overlays/https/func_00BB8530.c func_00BB8530
int func_00BB8530(ASN1_OBJECT **ap, ASN1_OBJECT **bp) {
    int j;
    ASN1_OBJECT *a = *ap;
    ASN1_OBJECT *b = *bp;
    j = a->length - b->length;
    if (j)
        return j;
    return func_001C4698__as_memcmp(a->data, b->data, a->length);
}

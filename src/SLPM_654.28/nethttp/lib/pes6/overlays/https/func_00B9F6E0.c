// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F6E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F6E0 ASN1_STRING_cmp

#include "pes6/https/ssleay_091b_types.h"

int func_001C4698__as_memcmp(const void *, const void *, size_t) __asm__("memcmp");
extern int func_001C4698__as_memcmp(const void *, const void *, size_t);


// src: PES6 src/overlays/https/func_00B9F6E0.c func_00B9F6E0
int func_00B9F6E0(ASN1_STRING *a, ASN1_STRING *b) {
    int i;
    i = a->length - b->length;
    if (i == 0) {
        i = func_001C4698__as_memcmp(a->data, b->data, a->length);
        if (i == 0)
            return a->type - b->type;
        else
            return i;
    } else
        return i;
}

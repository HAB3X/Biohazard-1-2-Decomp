// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E938.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E938 ASN1_OBJECT_free
#define func_00BC0A88 R_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00B9E938.c func_00B9E938
void func_00B9E938(ASN1_OBJECT *a) {
    if (a == 0)
        return;
    if (a->flags & 0x04) {
        if (a->sn != 0)
            func_00BC0A88((char *)a->sn);
        if (a->ln != 0)
            func_00BC0A88((char *)a->ln);
        a->sn = (a->ln = (void *)0);
    }
    if (a->flags & 0x08) {
        if (a->data != 0)
            func_00BC0A88((char *)a->data);
        a->data = (void *)0;
        a->length = 0;
    }
    if (a->flags & 0x01)
        func_00BC0A88((char *)((char *)a));
}

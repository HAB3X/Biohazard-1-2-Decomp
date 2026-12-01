// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE20F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E938 ASN1_OBJECT_free
#define func_00B9F690 ASN1_STRING_free
#define func_00BC0A88 R_free
#define func_00BE20F0 X509_EXTENSION_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
extern void func_00B9E938(ASN1_OBJECT *a);
extern void func_00B9F690(ASN1_STRING *a);


// src: PES6 src/overlays/https/func_00BE20F0.c func_00BE20F0
void func_00BE20F0(X509_EXTENSION *a) {
    if (a == 0)
        return;
    if ((a->argp != 0) && (a->ex_free != 0))
        a->ex_free(a);
    func_00B9E938(a->object);
    func_00B9F690((ASN1_STRING *)a->value);
    func_00BC0A88((char *)((char *)a));
}

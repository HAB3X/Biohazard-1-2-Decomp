// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1B78.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F690 ASN1_STRING_free
#define func_00BC0A88 R_free
#define func_00BDA010 sk_pop_free
#define func_00BE1B78 X509_REVOKED_free
#define func_00BE20F0 X509_EXTENSION_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
extern void func_00BDA010(STACK *st, void (*func)());
extern void func_00B9F690(ASN1_STRING *a);
extern void func_00BE20F0(X509_EXTENSION *a);


// src: PES6 src/overlays/https/func_00BE1B78.c func_00BE1B78
void func_00BE1B78(X509_REVOKED *a) {
    if (a == 0)
        return;
    func_00B9F690((ASN1_STRING *)a->serialNumber);
    func_00B9F690((ASN1_STRING *)a->revocationDate);
    func_00BDA010(a->extensions, func_00BE20F0);
    func_00BC0A88((char *)((char *)a));
}

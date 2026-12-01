// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1D18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CE28 i2d_ASN1_BOOLEAN
#define func_00B9E008 i2d_ASN1_OBJECT
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00BA00D8 i2d_ASN1_OCTET_STRING
#define func_00BE1D18 i2d_X509_EXTENSION

#include "pes6/https/ssleay_091b_types.h"

extern int func_00B9E008(ASN1_OBJECT *a, unsigned char **pp);
extern int func_00B9CE28(int a, unsigned char **pp);
extern int func_00BA00D8(ASN1_STRING *a, unsigned char **pp);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00BE1D18.c func_00BE1D18
int func_00BE1D18(X509_EXTENSION *a, unsigned char **pp) {
    int k = 0;
    int r = 0;
    int ret = 0;
    unsigned char **p = (void *)0;
    if (a == 0)
        return 0;
    p = (void *)0;
    for (;;) {
        if (k) {
            r = func_00B9F348(1, ret, 16);
            if (pp == 0)
                return r;
            p = pp;
            func_00B9F1A0(p, 1, ret, 16, 0x00);
        }
        ret += func_00B9E008(a->object, p);
        if (a->critical || a->netscape_hack)
            ret += func_00B9CE28(a->critical, p);
        ret += func_00BA00D8(a->value, p);
        if (k++)
            return r;
    }
}

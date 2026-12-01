// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2B70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9EBC8 i2d_ASN1_UTCTIME
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00BE2B70 i2d_X509_VAL

#include "pes6/https/ssleay_091b_types.h"

extern int func_00B9EBC8(ASN1_STRING *a, unsigned char **pp);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00BE2B70.c func_00BE2B70
int func_00BE2B70(X509_VAL *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0)
        return 0;
    ret += func_00B9EBC8(a->notBefore, (void *)0);
    ret += func_00B9EBC8(a->notAfter, (void *)0);
    r = func_00B9F348(1, ret, 16);
    if (pp == 0)
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    func_00B9EBC8(a->notBefore, &p);
    func_00B9EBC8(a->notAfter, &p);
    *pp = p;
    return r;
}

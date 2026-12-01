// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFF50.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E008 i2d_ASN1_OBJECT
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00BA04E0 i2d_ASN1_TYPE
#define func_00BDFF50 i2d_X509_ALGOR

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BA04E0(ASN1_TYPE *a, unsigned char **pp);
extern int func_00B9E008(ASN1_OBJECT *a, unsigned char **pp);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00BDFF50.c func_00BDFF50
int func_00BDFF50(X509_ALGOR *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0)
        return 0;
    ret += func_00B9E008(a->algorithm, (void *)0);
    if (a->parameter != 0) {
        ret += func_00BA04E0(a->parameter, (void *)0);
    }
    r = func_00B9F348(1, ret, 16);
    if (pp == 0)
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    func_00B9E008(a->algorithm, &p);
    if (a->parameter != 0) {
        func_00BA04E0(a->parameter, &p);
    }
    *pp = p;
    return r;
}

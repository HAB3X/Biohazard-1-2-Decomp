// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0140.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00BA0140 i2d_ASN1_SET

#include "pes6/https/ssleay_091b_types.h"

extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00BA0140.c func_00BA0140
int func_00BA0140(STACK *a, unsigned char **pp, int (*func)(), int ex_tag, int ex_class) {
    int ret = 0;
    int r;
    int i;
    unsigned char *p;
    if (a == 0)
        return 0;
    for (i = a->num - 1; i >= 0; i--)
        ret += func(a->data[i], (void *)0);

    r = func_00B9F348(1, ret, ex_tag);
    if (pp == 0)
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, ex_tag, ex_class);
    for (i = 0; i < a->num; i++)
        func(a->data[i], &p);

    *pp = p;
    return r;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2610.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9DB88 i2d_ASN1_INTEGER
#define func_00B9F348 ASN1_object_size
#define func_00BA4268 BN_num_bits
#define func_00BB2610 dsa_size_cb

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BA4268(BIGNUM *a);
extern int func_00B9DB88(ASN1_STRING *a, unsigned char **pp);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00BB2610.c func_00BB2610
int func_00BB2610(DSA *r) {
    int ret;
    int i;
    ASN1_STRING bs;
    unsigned char buf[4];
    i = func_00BA4268(r->q);
    bs.length = (i + 7) / 8;
    bs.data = buf;
    bs.type = 2;
    buf[0] = 0xff;
    i = func_00B9DB88(&bs, (void *)0);
    i += i;
    ret = func_00B9F348(1, i, 16);
    return ret;
}

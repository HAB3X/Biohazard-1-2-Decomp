// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA7F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB1A28 DH_free
#define func_00BB2260 DSA_free
#define func_00BBA7F0 EVP_PKEY_free_it
#define func_00BC6730 RSA_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC6730(RSA *r);
extern void func_00BB2260(DSA *r);
extern void func_00BB1A28(DH *dh);


// src: PES6 src/overlays/https/func_00BBA7F0.c func_00BBA7F0
void func_00BBA7F0(EVP_PKEY *x) {
    switch (x->type) {
    case 6:

    case 19:
        func_00BC6730(x->pkey.rsa);
        break;

    case 116:

    case 66:

    case 113:

    case 70:
        func_00BB2260(x->pkey.dsa);
        break;

    case 28:
        func_00BB1A28(x->pkey.dh);
        break;
    }
}

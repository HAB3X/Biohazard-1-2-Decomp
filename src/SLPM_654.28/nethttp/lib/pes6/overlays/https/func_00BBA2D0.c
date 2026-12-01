// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA2D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB2030 DSA_size
#define func_00BBA2D0 EVP_PKEY_size
#define func_00BC68D0 RSA_size

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BC68D0(RSA *);
extern int func_00BB2030(DSA *);


// src: PES6 src/overlays/https/func_00BBA2D0.c func_00BBA2D0
int func_00BBA2D0(EVP_PKEY *pkey) {
    if (pkey == 0)
        return 0;
    if (pkey->type == 6)
        return func_00BC68D0(pkey->pkey.rsa);
    else if (pkey->type == 116)
        return func_00BB2030(pkey->pkey.dsa);
    return 0;
}

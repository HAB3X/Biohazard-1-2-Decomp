// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA600.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBA600 EVP_PKEY_assign
#define func_00BBA6E0 EVP_PKEY_type
#define func_00BBA7F0 EVP_PKEY_free_it

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BBA6E0(int type);
extern void func_00BBA7F0(EVP_PKEY *x);


// src: PES6 src/overlays/https/func_00BBA600.c func_00BBA600
int func_00BBA600(EVP_PKEY *pkey, int type, char *key) {
    if (pkey == 0)
        return 0;
    if (pkey->pkey.ptr != 0)
        func_00BBA7F0(pkey);
    pkey->type = func_00BBA6E0(type);
    pkey->save_type = type;
    pkey->pkey.ptr = key;
    return 1;
}

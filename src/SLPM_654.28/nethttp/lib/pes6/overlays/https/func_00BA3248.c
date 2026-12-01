// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3248.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA3248 BN_add
#define func_00BA3320 BN_uadd
#define func_00BA3490 BN_usub
#define func_00BA4A70 BN_ucmp

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BA4A70(BIGNUM *a, BIGNUM *b);
extern int func_00BA3320(BIGNUM *r, BIGNUM *a, BIGNUM *b);
extern int func_00BA3490(BIGNUM *r, BIGNUM *a, BIGNUM *b);


// src: PES6 src/overlays/https/func_00BA3248.c func_00BA3248
int func_00BA3248(BIGNUM *r, BIGNUM *a, BIGNUM *b) {
    BIGNUM *tmp;
    if (a->neg ^ b->neg) {
        if (a->neg) {
            tmp = a;
            a = b;
            b = tmp;
        }
        if (func_00BA4A70(a, b) < 0) {
            if (!func_00BA3490(r, b, a))
                return 0;
            r->neg = 1;
        } else {
            if (!func_00BA3490(r, a, b))
                return 0;
            r->neg = 0;
        }
        return 1;
    }
    if (a->neg)
        r->neg = 1;
    else
        r->neg = 0;
    if (!func_00BA3320(r, a, b))
        return 0;
    return 1;
}

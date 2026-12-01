// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA61D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA45C8 bn_expand2
#define func_00BA61D0 BN_mul_word
#define func_00BA65E0 bn_mul_words

#include "pes6/https/ssleay_091b_types.h"

extern unsigned long func_00BA65E0(unsigned long *rp, unsigned long *ap, int num, unsigned long w);
extern BIGNUM *func_00BA45C8(BIGNUM *b, int words);


// src: PES6 src/overlays/https/func_00BA61D0.c func_00BA61D0
int func_00BA61D0(BIGNUM *a, unsigned long w) {
    unsigned long carry;
    if (a->top) {
        carry = func_00BA65E0(a->d, a->d, a->top, w);
        if (carry) {
            if ((((a->top + 1) <= a->max) ? (a) : (func_00BA45C8(a, a->top + 1))) == 0)
                return 0;
            a->d[a->top++] = carry;
        }
    }
    return 1;
}

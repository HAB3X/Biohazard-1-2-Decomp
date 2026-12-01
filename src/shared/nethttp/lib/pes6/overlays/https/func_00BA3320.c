// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3320.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA3320 BN_uadd
#define func_00BA45C8 bn_expand2
#define func_00BA6B78 bn_add_words

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;
extern unsigned long func_00BA6B78(unsigned long *rp, unsigned long *ap, unsigned long *bp,
                                   int num);
extern BIGNUM *func_00BA45C8(BIGNUM *b, int bits);


// src: PES6 src/overlays/https/func_00BA3320.c func_00BA3320
int func_00BA3320(BIGNUM *r, BIGNUM *a, BIGNUM *b) {
    register int i;
    int max;
    int min;
    unsigned long *ap;
    unsigned long *bp;
    unsigned long *rp;
    unsigned long carry;
    unsigned long t1;
    BIGNUM *tmp;

    if (a->top < b->top) {
        tmp = a;
        a = b;
        b = tmp;
    }
    max = a->top;
    min = b->top;
    if ((((max + 1) <= r->max) ? (r) : (func_00BA45C8(r, max + 1))) == ((void *)0))
        return 0;
    r->top = max;
    ap = a->d;
    bp = b->d;
    rp = r->d;
    carry = 0;
    carry = func_00BA6B78(rp, ap, bp, min);
    rp += min;
    ap += min;
    bp += min;
    i = min;
    if (carry) {
        while (i < max) {
            i++;
            t1 = *(ap++);
            if ((*(rp++) = t1 + 1) >= t1) {
                carry = 0;
                break;
            }
        }

        if ((i >= max) && carry) {
            *(rp++) = 1;
            r->top++;
        }
    }
    if (rp != ap) {
        for (; i < max; i++)
            *(rp++) = *(ap++);
    }
    return 1;
}

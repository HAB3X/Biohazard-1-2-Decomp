// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4BA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA45C8 bn_expand2
#define func_00BA4BA8 BN_set_bit

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;
extern BIGNUM *func_00BA45C8(BIGNUM *b, int words);


// src: PES6 src/overlays/https/func_00BA4BA8.c func_00BA4BA8
int func_00BA4BA8(BIGNUM *a, int n) {
    int i;
    int j;
    int k;
    i = n / 64;
    j = n % 64;
    if (a->top <= i) {
        if ((((i + 1) <= a->max) ? (a) : (func_00BA45C8(a, i + 1))) == ((void *)0))
            return 0;
        for (k = a->top; k < (i + 1); k++)
            a->d[k] = 0;

        a->top = i + 1;
    }
    a->d[i] |= 1L << j;
    return 1;
}

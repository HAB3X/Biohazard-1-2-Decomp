// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5C50.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA5C50 bn_sqr_normal
#define func_00BA6268 bn_mul_add_words
#define func_00BA65E0 bn_mul_words
#define func_00BA6948 bn_sqr_words
#define func_00BA6B78 bn_add_words

extern unsigned long func_00BA6268(unsigned long *rp, unsigned long *ap, int num, unsigned long w);
extern unsigned long func_00BA65E0(unsigned long *rp, unsigned long *ap, int num, unsigned long w);
extern void func_00BA6948(unsigned long *rp, unsigned long *ap, int num);
extern unsigned long func_00BA6B78(unsigned long *rp, unsigned long *ap, unsigned long *bp,
                                   int num);


// src: PES6 src/overlays/https/func_00BA5C50.c func_00BA5C50
void func_00BA5C50(unsigned long *r, unsigned long *a, int n, unsigned long *tmp) {
    int i;
    int j;
    int max;
    unsigned long *ap;
    unsigned long *rp;
    max = n * 2;
    ap = a;
    rp = r;
    rp[0] = (rp[max - 1] = 0);
    rp++;
    j = n;
    if ((--j) > 0) {
        ap++;
        rp[j] = func_00BA65E0(rp, ap, j, ap[-1]);
        rp += 2;
    }
    for (i = n - 2; i > 0; i--) {
        unsigned long digit = ap[0];
        j--;
        ap++;
        rp[j] = func_00BA6268(rp, ap, j, digit);
        rp += 2;
    }

    func_00BA6B78(r, r, r, max);
    func_00BA6948(tmp, a, n);
    func_00BA6B78(r, r, tmp, max);
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5810.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA5810 bn_mul_normal
#define func_00BA6268 bn_mul_add_words
#define func_00BA65E0 bn_mul_words

extern unsigned long func_00BA6268(unsigned long *rp, unsigned long *ap, int num, unsigned long w);
extern unsigned long func_00BA65E0(unsigned long *rp, unsigned long *ap, int num, unsigned long w);


// src: PES6 src/overlays/https/func_00BA5810.c func_00BA5810
void func_00BA5810(unsigned long *r, unsigned long *a, int na, unsigned long *b, int nb) {
    unsigned long *rr;
    if (na < nb) {
        int itmp;
        unsigned long *ltmp;
        itmp = na;
        na = nb;
        nb = itmp;
        ltmp = a;
        a = b;
        b = ltmp;
    }
    rr = &r[na];
    rr[0] = func_00BA65E0(r, a, na, b[0]);
    for (;;) {
        if ((--nb) <= 0)
            return;
        rr[1] = func_00BA6268(&r[1], a, na, b[1]);
        if ((--nb) <= 0)
            return;
        rr[2] = func_00BA6268(&r[2], a, na, b[2]);
        if ((--nb) <= 0)
            return;
        rr[3] = func_00BA6268(&r[3], a, na, b[3]);
        if ((--nb) <= 0)
            return;
        rr[4] = func_00BA6268(&r[4], a, na, b[4]);
        rr += 4;
        r += 4;
        b += 4;
    }
}

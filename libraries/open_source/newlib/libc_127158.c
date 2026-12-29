// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_127158.c */
/* newlib: dividing two big whole numbers.
   From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's
   permission): src/lib/libc/libc_127158.c. The words these comments use are explained in libraries/README.md. */


__asm__(".set nomove");

/* the original was assembled without delay-slot filling */
typedef unsigned int __ULong;

typedef unsigned int __uint32_t;

typedef struct _Bigint {
    struct _Bigint *_next;
    int _k, _maxwds, _sign, _wds;
    __ULong _x[1];
} _Bigint;

extern union double_union {
    double d;
    __uint32_t i[2];
};

#define word0(x) (x.i[1])
#define Exp_msk1 0x100000

extern double _b2d(_Bigint *a, int *e);

extern double dpdiv(double a, double b);

/* Divides one big whole number by another and gives the answer as a decimal number; part of how the C library reads
   decimal text exactly (newlib's ratio). A big whole number is a list of 4-byte pieces (32 binary digits each). In:
   `a`, `b`, the big numbers. Out: a divided by b.
   Name: newlib's own (ratio in its source); Syphon Filter's decomp calls it Newlib_Ratio. The C library's strtod
   (reading a decimal number from text) calls it. */
// src: SYPHON src/lib/libc/libc_127158.c Newlib_Ratio
double _ratio(_Bigint *a, _Bigint *b)  {
    union double_union da, db;
    int k, ka, kb;

    /* Turn each into a decimal number with a note of the scaling that was dropped. */
    da.d = _b2d(a, &ka);
    db.d = _b2d(b, &kb);
    /* Put the scaling back on whichever side needs it, by adding to its exponent, then divide. Each piece more in
       one number is 32 more powers of two; Exp_msk1 is 1 in the exponent's place of the stored number. */
    k = ka - kb + 32 * (a->_wds - b->_wds);
    if (k > 0)
        word0(da) += k * Exp_msk1;
    else {
        k = -k;
        word0(db) += k * Exp_msk1;
    }
    return dpdiv(da.d, db.d);
}

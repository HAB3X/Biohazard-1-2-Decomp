// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > func_0011D310_f2.c */
/* The maths library: modff.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/runtime/libm/func_0011D310.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i, d) \
    do { \
        ieee_float_shape_type gf_u; \
        gf_u.value = (d); \
        (i) = gf_u.word; \
    } while (0)
#define SET_FLOAT_WORD(d, i) \
    do { \
        ieee_float_shape_type sf_u; \
        sf_u.word = (i); \
        (d) = sf_u.value; \
    } while (0)

/* Splits a decimal number into its whole part and its fraction; both keep the number's sign (the C library's modff).
   In: `x`; `iptr`, where to put the whole part. Out: the fraction.
   Name: the C library's own name (Pro Evolution Soccer 6's decomp has the same bytes as func_0011D310). The game's
   helper flFraction (mathf.c) calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/runtime/libm/func_0011D310.c func_0011D310
float modff(float x, float *iptr) {
    int i0;
    int j0;
    unsigned int i;

    /* Read the number's stored bits and its exponent, then branch on how big the number is. */
    GET_FLOAT_WORD(i0, x);
    j0 = ((i0 >> 23) & 0xff) - 0x7f; /* the exponent */
    if (j0 < 23) {
        if (j0 < 0) { /* |x| < 1: the whole part is +-0 */
            SET_FLOAT_WORD(*iptr, i0 & 0x80000000);
            return x;
        } else {
            i = 0x007fffff >> j0;
            if ((i0 & i) == 0) { /* x is whole: the fraction is +-0 */
                unsigned int ix;
                *iptr = x;
                GET_FLOAT_WORD(ix, x);
                SET_FLOAT_WORD(x, ix & 0x80000000);
                return x;
            } else {
                SET_FLOAT_WORD(*iptr, i0 & (~i));
                return x - *iptr;
            }
        }
    } else { /* too large for a fraction */
        unsigned int ix;
        *iptr = x;
        GET_FLOAT_WORD(ix, x);
        SET_FLOAT_WORD(x, ix & 0x80000000);
        return x;
    }
}

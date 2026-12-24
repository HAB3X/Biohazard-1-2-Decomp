// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > func_0011D310.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/runtime/libm/func_0011D310.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0011D310 modff

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;


/* Splits a decimal number into its whole part and its fraction; both keep the number's sign. It does what the C
   library's modff does. In: `x`; `iptr`, where to put the whole part. Out: the fraction.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/runtime/libm/func_0011D310.c func_0011D310
float func_0011D310(float x, float *iptr) {
    int i0;
    int j0;
    unsigned int i;
    /* Step 1. Read the number's stored bits and its exponent. */
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = x;
        i0 = gf_u.word;
    } while (0);
    j0 = ((i0 >> 23) & 0xff) - 0x7f;
    if (j0 < 23) {
        /* Under 1 in size: the whole part is zero and the fraction is the number. */
        if (j0 < 0) {
            do {
                ieee_float_shape_type sf_u;
                sf_u.word = i0 & 0x80000000;
                *iptr = sf_u.value;
            } while (0);
            return x;
        } else {
            /* Otherwise find the bits after the decimal point. None set: the number is whole and the fraction is zero.
               Some set: clear them for the whole part, and subtract for the fraction. */
            i = 0x007fffff >> j0;
            if ((i0 & i) == 0) {
                unsigned int ix;
                *iptr = x;
                do {
                    ieee_float_shape_type gf_u;
                    gf_u.value = x;
                    ix = gf_u.word;
                } while (0);
                do {
                    ieee_float_shape_type sf_u;
                    sf_u.word = ix & 0x80000000;
                    x = sf_u.value;
                } while (0);
                return x;
            } else {
                do {
                    ieee_float_shape_type sf_u;
                    sf_u.word = i0 & (~i);
                    *iptr = sf_u.value;
                } while (0);
                return x - (*iptr);
            }
        }
    /* Too big to have a fraction: the number is whole. */
    } else {
        unsigned int ix;
        *iptr = x;
        do {
            ieee_float_shape_type gf_u;
            gf_u.value = x;
            ix = gf_u.word;
        } while (0);
        do {
            ieee_float_shape_type sf_u;
            sf_u.word = ix & 0x80000000;
            x = sf_u.value;
        } while (0);
        return x;
    }
}

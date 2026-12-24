// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > fp_bit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/libgcc/fp_bit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/fp_bit.h"
#include "libgcc/softfloat.h"

/* Packs a single-precision number from its parts (sign, exponent, digits) into the 4-byte form the processor stores.
   In: `src`, the parts. Out: the packed number.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/fp_bit.c __pack_f
FLO_type __pack_f(fp_number_type *src)  {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    /* Zero is all zeros. */
    if (iszero(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        /* An ordinary number: too small becomes zero; too big gets the highest exponent; otherwise the exponent is
           stored with a fixed amount added and the spare low digits are dropped. */
        if (src->normal_exp < NORMAL_EXPMIN) {
            exp = 0;
            fraction = 0;
        } else if (src->normal_exp > EXPBIAS + 1
                   || (src->normal_exp == EXPBIAS + 1 && fraction >= IMPLICIT_2)) {
            exp = EXPMAX;
            fraction = 0;
        } else {
            exp = src->normal_exp + EXPBIAS;
            fraction >>= NGARDS;
        }
    }
    /* Put the three parts into their places. */
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > e_sqrt.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/e_sqrt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/ieee_words.h"
#include "libc/newlib_math.h"
#define one 1.0
#define tiny 1.0e-300

/* Works out the square root of a double (a decimal number stored in 8 bytes), one binary digit (bit) at a time in
   whole-number arithmetic. In: `x`. Out: its square root; zero, plus infinity and "not a number" come back as they
   are; a negative number, minus infinity included, gives "not a number". The number is stored in two 4-byte halves:
   the high one holds the sign, the exponent and the top 20 digits; the low one the other 32 digits.
   Name: newlib's own name, as Digimon World 4's decomp has it. The C library's sqrt hands its work to it (the pad
   code uses sqrt for how far an analog stick is pushed).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/e_sqrt.c __ieee754_sqrt
double __ieee754_sqrt(double x)  {
    double z;
    int sign = (int)0x80000000;
    unsigned r, t1, s1, ix1, q1;
    int ix0, s0, q, m, t, i;

    /* Step 1. Take the stored number apart. Deal with the special values. */
    EXTRACT_WORDS(ix0, ix1, x);

    /* Infinity or "not a number" (the highest exponent, 0x7ff00000): x * x + x gives plus infinity back as it is,
       and "not a number" for minus infinity (infinity plus minus infinity) and for "not a number". */
    if ((ix0 & 0x7ff00000) == 0x7ff00000) {
        return x * x + x;
    }
    if (ix0 <= 0) {
        if (((ix0 & (~sign)) | ix1) == 0)
            return x;
        else if (ix0 < 0)
            return (x - x) / (x - x);
    }
    /* Step 2. Take out the exponent. A very small number is first shifted up until its top digit is filled. */
    m = (ix0 >> 20);
    if (m == 0) {
        while (ix0 == 0) {
            m -= 21;
            ix0 |= (ix1 >> 11);
            ix1 <<= 21;
        }
        for (i = 0; (ix0 & 0x00100000) == 0; i++)
            ix0 <<= 1;
        m -= i - 1;
        ix0 |= (ix1 >> (32 - i));
        ix1 <<= i;
    }
    /* Step 3. Halve the exponent (the root of 2 to the power 2n is 2 to the power n). An odd exponent doubles the
       digits first. */
    m -= 1023;
    ix0 = (ix0 & 0x000fffff) | 0x00100000;
    if (m & 1) {
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
    }
    m >>= 1;

    /* Step 4. Find the root's high 21 bits one at a time, from the top: try setting the bit, and keep it if the square
       still fits. */
    ix0 += ix0 + ((ix1 & sign) >> 31);
    ix1 += ix1;
    q = q1 = s0 = s1 = 0;
    r = 0x00200000;

    while (r != 0) {
        t = s0 + r;
        if (t <= ix0) {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    /* Step 5. The same for the root's low 32 bits; a 1 that runs over the top of the low half is added into the high
       half (a carry, as in sums on paper). */
    r = sign;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if ((t < ix0) || ((t == ix0) && (t1 <= ix1))) {
            s1 = t1 + r;
            if (((t1 & sign) == sign) && (s1 & sign) == 0)
                s0 += 1;
            ix0 -= t;
            if (ix1 < t1)
                ix0 -= 1;
            ix1 -= t1;
            q1 += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    /* Step 6. Round to the nearest value, following the processor's rounding setting. */
    if ((ix0 | ix1) != 0) {
        z = one - tiny;
        if (z >= one) {
            z = one + tiny;
            if (q1 == (unsigned)0xffffffff) {
                q1 = 0;
                q += 1;
            } else if (z > one) {
                if (q1 == (unsigned)0xfffffffe)
                    q += 1;
                q1 += 2;
            } else
                q1 += (q1 & 1);
        }
    }
    /* Step 7. Put the root's digits and the halved exponent back together. */
    ix0 = (q >> 1) + 0x3fe00000;
    ix1 = q1 >> 1;
    if ((q & 1) == 1)
        ix1 |= sign;
    ix0 += (m << 20);
    INSERT_WORDS(z, ix0, ix1);
    return z;
}

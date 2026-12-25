// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > e_atan2.c */
/* newlib's fdlibm two-argument arc tangent.
 *
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/math_2.h"
#include "libc/ieee_words.h"
#include "libc/newlib_math.h"

// src: DW4 src/newlib/e_atan2.c __ieee754_atan2
#define tiny 1.0e-300
#define zero 0.0
#define pi_o_4 7.8539816339744827900E-01
#define pi_o_2 1.5707963267948965580E+00
#define pi 3.1415926535897931160E+00
#define pi_lo 1.2246467991473531772E-16

/* Works out the angle of the direction (x, y) in double precision, over the full circle, with every special case.
   newlib's routine behind atan2. In: `y`, `x`. Out: the angle in radians, from minus half a turn to half a turn.
   Name: newlib's own name, as Digimon World 4's decomp has it. The C library's atan2 hands its work to it; the pad
   code uses atan2 for the direction an analog stick points.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/e_atan2.c __ieee754_atan2
double __ieee754_atan2(double y, double x)
{
    int hz;
    double z;
    int k, m, hx, hy, ix, iy;
    unsigned lx, ly;

    /* Step 1. Take both stored numbers apart. "Not a number" in either gives "not a number". */
    EXTRACT_WORDS(hx, lx, x);
    ix = hx & 0x7fffffff;
    EXTRACT_WORDS(hy, ly, y);
    iy = hy & 0x7fffffff;
    if (((ix | ((lx | -lx) >> 31)) > 0x7ff00000) || ((iy | ((ly | -ly) >> 31)) > 0x7ff00000))
        return x + y;
    /* When `x` is exactly 1 the plain arc tangent of `y` is the answer. */
    if ((hx - 0x3ff00000 | lx) == 0)
        return atan(y);
    /* Step 2. Note the two signs: together they say which quarter of the circle the direction lies in. */
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);

    /* Step 3. `y` is zero: along the x axis, forwards or backwards. `x` is zero: straight up or down. */
    if ((iy | ly) == 0) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return pi + tiny;
        case 3:
            return -pi - tiny;
        }
    }
    if ((ix | lx) == 0)
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;
    /* Step 4. Infinities: the diagonals when both are infinite; along an axis when one is. */
    if (ix == 0x7ff00000) {
        if (iy == 0x7ff00000) {
            switch (m) {
            case 0:
                return pi_o_4 + tiny;
            case 1:
                return -pi_o_4 - tiny;
            case 2:
                return 3.0 * pi_o_4 + tiny;
            case 3:
                return -3.0 * pi_o_4 - tiny;
            }
        } else {
            switch (m) {
            case 0:
                return zero;
            case 1:
                return -zero;
            case 2:
                return pi + tiny;
            case 3:
                return -pi - tiny;
            }
        }
    }
    if (iy == 0x7ff00000)
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

    /* Step 5. The arc tangent of the size of y / x. A ratio too huge or too tiny to divide safely gets a fixed answer. */
    k = (iy - ix) >> 20;
    if (k > 60)
        z = pi_o_2 + 0.5 * pi_lo;
    else if (hx < 0 && k < -60)
        z = 0.0;
    else
        z = atan(fabs(y / x));
    /* Step 6. Move the angle into the right quarter by the two signs. */
    switch (m) {
    case 0:
        return z;
    case 1:
        GET_HIGH_WORD(hz, z);
        SET_HIGH_WORD(z, hz ^ 0x80000000);
        return z;
    case 2:
        return pi - (z - pi_lo);
    default:
        return (z - pi_lo) - pi;
    }
}

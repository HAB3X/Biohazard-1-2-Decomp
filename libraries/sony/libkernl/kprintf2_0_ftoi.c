// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2_0_ftoi.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/kprintf2.c. The functions below compile to the same bytes as Outbreak's. Their names stay in the
   code; the game's symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned long u_long;

/* Turns a number with a fraction (a 64-bit double), given as its raw stored bits, into a whole number. It drops the
   fraction, but rounds up when the two bits just below the whole part are both set (a fraction of three quarters or
   more). Made for printfloat, though printfloat passes it a whole number, not raw bits (see its @bug). In: `bits`. Out:
   the number; 0 for anything under one half; 9999 for anything of 2 to the power 65 or more.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/kprintf2.c ftoi
int ftoi(u_long bits)  {
    long exponent;

    /* Step 1. Pull the exponent (the power of two) out of the bits. */
    exponent = (bits << 1) >> 53;
    exponent -= 1075;
    /* Step 2. Too small to count: 0. Too big for this routine: 9999. */
    if (exponent < -53) {
        return 0;
    }
    if (exponent >= 13) {
        return 9999;
    }
    /* Step 3. Pull out the digits and put back the leading 1 that the stored form leaves off. */
    bits = (bits << 12) >> 12;
    bits |= 1UL << 52;
    /* Step 4. Shift the digits into place. When shifting down, look at the last two bits dropped and round up if both
       are set. */
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= (int)(exponent - 2);
        if ((bits & 3) == 3) {
            bits = (bits >> 2) + 1;
        } else {
            bits >>= 2;
        }
    } else {
        bits <<= (int)exponent;
    }
    return bits;
}

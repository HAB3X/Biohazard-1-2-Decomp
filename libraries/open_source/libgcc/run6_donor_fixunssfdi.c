// cc: ee-gcc2.96 -O2 -G0 -g
/* BOTH GAMES | libraries > open source > libgcc > run6_donor_fixunssfdi.c */
/* libgcc2's float to unsigned 64-bit conversion, as Syphon Filter's decomp has it (syphon-filter-decomp, used with
   the author's permission): src/lib/libgcc/libgcc.c. -g: the retail libgcc was assembled without delay-slot
   swapping.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef unsigned int USItype;
typedef unsigned long UDItype;
typedef float SFtype;
typedef double DFtype;

#define WORD_SIZE (sizeof(int) * 8)
#define HIGH_WORD_COEFF (((UDItype)1) << WORD_SIZE)

/* Turns a float (a decimal number stored in 4 bytes) into an 8-byte whole number with no sign (never below zero), by
   first turning it into a double (8 bytes) and converting that. A negative number gives 0. The compiler puts a call
   to it wherever C code does that; the game never calls it by name.
   Name: libgcc's own name, as Syphon Filter's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc.c __fixunssfdi
UDItype __fixunssfdi(SFtype original_a) {
    DFtype a = original_a;
    DFtype b;
    UDItype v;

    if (a < 0) {
        return 0;
    }
    /* Step 1. The high half: divide by 2 to the power 32 and take the whole part. */
    b = (a / HIGH_WORD_COEFF);
    v = (USItype)b;
    v <<= WORD_SIZE;
    /* Step 2. Take the high half's value off; what is left is the low half, which may come out slightly negative. */
    a -= (DFtype)v;
    if (a < 0) {
        v -= (USItype)(-a);
    } else {
        v += (USItype)a;
    }
    return v;
}

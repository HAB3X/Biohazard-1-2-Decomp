// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_11B888.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libgcc/libgcc_11B888.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

__asm__(".set nomove");

/* the original was assembled without delay-slot filling */
typedef int SItype;

typedef unsigned int USItype;

typedef long DItype;

typedef unsigned long UDItype;

typedef float SFtype;

typedef double DFtype;

#define WORD_SIZE (sizeof (SItype) * 8)
#define HIGH_HALFWORD_COEFF (((UDItype) 1) << (WORD_SIZE / 2))
#define HIGH_WORD_COEFF (((UDItype) 1) << WORD_SIZE)
#define DI_SIZE (sizeof (DItype) * 8)
#define DF_SIZE 53
#define SF_SIZE 24

// src: SYPHON src/lib/libgcc/libgcc_11B888.c SoftFloat_S64ToFloat
SFtype SoftFloat_S64ToFloat(DItype u) __asm__("__floatdisf");

/* Turns an 8-byte whole number into a float (a decimal number stored in 4 bytes, about 7 digits), taking care that
   rounding happens only once. The compiler puts a call to it wherever C code does that; the game never calls it by
   name.
   Name: from Syphon Filter's decomp; libgcc's own name for it is __floatdisf.
   Games: Both games.
   Versions: Japanese. */
SFtype SoftFloat_S64ToFloat(DItype u)  {
  DFtype f;

  /* A number too big for a double to hold exactly would be rounded twice, once on the way to double and once to
     single. So when low binary digits (bits) would be lost, a single 1 digit is set in their place first, so the
     final rounding still sees that something was there. */
  if (DF_SIZE < DI_SIZE && DF_SIZE > (DI_SIZE - DF_SIZE + SF_SIZE))
    {
#define REP_BIT ((UDItype) 1 << (DI_SIZE - DF_SIZE))
      if (! (- ((DItype) 1 << DF_SIZE) < u
             && u < ((DItype) 1 << DF_SIZE)))
        {
          if ((UDItype) u & (REP_BIT - 1))
            u |= REP_BIT;
        }
    }
  /* Convert the high half, scale it up by 2 to the power 32, add the low half, and round to single. */
  f = (SItype) (u >> WORD_SIZE);
  f *= HIGH_HALFWORD_COEFF;
  f *= HIGH_HALFWORD_COEFF;
  f += (USItype) (u & (HIGH_WORD_COEFF - 1));

  return (SFtype) f;
}

__asm__(".set nomove");

/* Turns a double (a decimal number stored in 8 bytes) into an 8-byte whole number with no sign (never below zero),
   dropping the fraction. A negative number gives 0. __fixdfdi calls it; the game never calls it by name.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/libgcc2.c __fixunsdfdi
UDItype __fixunsdfdi(DFtype a) {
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

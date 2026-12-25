// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef double DFtype;

typedef union { float value; unsigned int value_raw; struct { unsigned int fraction:23; unsigned int exp:8; unsigned int sign:1; } bits; } FLO_0011BCE0;

typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BCE0;

// src: SYPHON src/lib/libgcc/libgcc.c SoftFloat_UnpackFloat
void SoftFloat_UnpackFloat(FLO_0011BCE0 *src, fpn_0011BCE0 *dst) __asm__("__unpack_f");

/* Splits a stored 4-byte decimal number (a float) into its parts for the software maths: its kind (2 zero, 3 an
   ordinary number), sign, exponent and digits. This build has no infinity or "not a number" for floats: a stored
   exponent of 255, which marks them in the usual float form, is unpacked as an ordinary number. In: `src`, the stored
   number; `dst`, the parts. The float sums of libgcc call it first; the game never calls it by name.
   Name: libgcc's __unpack_f (the symbol it is linked under); SoftFloat_UnpackFloat is our C name for it.
   Games: Both games.
   Versions: Japanese. */
void SoftFloat_UnpackFloat(FLO_0011BCE0 *src, fpn_0011BCE0 *dst)  {
  unsigned int fraction = src->bits.fraction;
  int exp = src->bits.exp;
  int sign = src->bits.sign;

  dst->sign = sign;
  /* A stored exponent of 0 is treated as zero (kind 2). */
  if (exp == 0)
    {
      dst->class = 2;
    }
  /* Otherwise an ordinary number (kind 3): take off the 127 the stored exponent has added, and put back the leading 1
     the stored form leaves out, at bit 30, with the 23 stored digits below it (moved up 7 places, so 7 spare bits sit
     under them for rounding). */
  else
    {
      dst->normal_exp = exp - 127;
      dst->class = 3;
      dst->fraction.ll = (fraction << 7) | (1 << 30);
    }
}

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_PackFloat /* merge_units */

typedef union { float value; unsigned int value_raw; } FLO_0011BD70;

typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BD70;

#if 0 /* merge_units */

extern void SoftFloat_UnpackFloat(FLO_0011BD70 *src, fpn_0011BD70 *dst);

#endif /* merge_units */
#define SoftFloat_UnpackFloat(a0, a1) (SoftFloat_UnpackFloat((FLO_0011BCE0 *)(a0), (fpn_0011BCE0 *)(a1))) /* merge_units */
#undef SoftFloat_UnpackFloat /* merge_units */

typedef unsigned long fractype;

typedef unsigned int halffractype;

typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union { fractype ll; halffractype l[2]; } fraction;
} fp_number_type;

typedef union {
    DFtype value;
    fractype value_raw;
    struct {
        fractype fraction:52 ;
        unsigned int exp:11 ;
        unsigned int sign:1 ;
    } bits;
} FLO_union_type;

// src: SYPHON src/lib/libgcc/libgcc.c SoftFloat_UnpackDouble
void SoftFloat_UnpackDouble(FLO_union_type *src, fp_number_type *dst) __asm__("__unpack_d");

/* Splits a stored 8-byte decimal number (a double) into its parts for the software maths: kind, sign, exponent and
   digits. In: `src`, the stored number; `dst`, the parts. Every double sum (dpadd, dpmul ...) calls it first; the
   game never calls it by name.
   Name: libgcc's __unpack_d (the symbol it is linked under); SoftFloat_UnpackDouble is our C name for it.
   Games: Both games.
   Versions: Japanese. */
void SoftFloat_UnpackDouble(FLO_union_type *src, fp_number_type *dst)  {
    fractype fraction = src->bits.fraction;
    int exp = src->bits.exp;
    int sign = src->bits.sign;
    dst->sign = sign;
    /* A stored exponent of 0 is treated as zero. */
    if (exp == 0) {
        dst->class = CLASS_ZERO;
    /* The highest exponent, 0x7FF, marks infinity (no stored digits) or "not a number" (some stored digits). Both get
       the unpacked exponent 0x3FF (1023), the largest an ordinary number has. Infinity gets the single digit 1 at bit
       60 (bit: binary digit), the place of an ordinary number's leading 1. A "not a number" with stored digit 51 set
       is the quiet kind, which sums pass on; without it, the signalling kind, meant to report an error. */
    } else if (exp == 0x7FF) {
        dst->normal_exp = 0x3FF;
        if (fraction == 0) {
            dst->class = CLASS_INFINITY;
            dst->fraction.ll = (fractype)1 << 60;
        } else {
            if (fraction & ((fractype)1 << 51))
                dst->class = CLASS_QNAN;
            else
                dst->class = CLASS_SNAN;
            dst->fraction.ll = fraction;
        }
    /* Otherwise take off the 1023 (0x3FF) the stored exponent has added, and put back the leading 1 the stored form
       leaves out, at bit 60, with the 52 stored digits moved up 8 places (8 spare bits for rounding). */
    } else {
        dst->normal_exp = exp - 0x3FF;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << 8) | ((fractype)1 << 60);
    }
}

typedef union { DFtype value; fractype value_raw; } FLO_union_type_0011C1A8;

#if 0 /* merge_units */

extern void SoftFloat_UnpackDouble(FLO_union_type_0011C1A8* src, fp_number_type* dst);

#endif /* merge_units */
#define SoftFloat_UnpackDouble(a0, a1) (SoftFloat_UnpackDouble((FLO_union_type *)(a0), (a1))) /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */

typedef union { DFtype value; fractype value_raw; } FLO_union_type_0011C200;

#if 0 /* merge_units */

extern void SoftFloat_UnpackDouble(FLO_union_type_0011C200* src, fp_number_type* dst);

#endif /* merge_units */
#define SoftFloat_UnpackDouble(a0, a1) (SoftFloat_UnpackDouble((FLO_union_type *)(a0), (a1))) /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */

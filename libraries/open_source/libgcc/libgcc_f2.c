// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > open source > libgcc > libgcc_f2.c */
/* From Shin Megami Tensei III's decomp (Megami-Decomps/smt3-decomp, used with the owner's permission): src/smt3/sdk/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/common_12.h"

typedef struct fp_number_type {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u32 fraction;
} fp_number_type;

void sdfUnpackFloat(const void *input, fp_number_type *number) __asm__("__unpack_f");

typedef union f32_bits {
    f32 f;
    u32 u;
    struct {
        u32 fraction : 23;
        u32 exponent : 8;
        u32 sign : 1;
    } fields;
} f32_bits;

typedef union sdfDoubleBits_t {
    double value;
    struct {
        u64 fraction : 52;
        u32 exponent : 11;
        u32 sign : 1;
    } fields;
} sdfDoubleBits_t;

typedef struct fp_number_type_df {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u64 fraction;
} fp_number_type_df;

void sdfUnpackDouble(const double *x, fp_number_type_df *u) __asm__("__unpack_d");

/* Splits a stored single-precision number into its parts (class, sign, exponent, digits) for the software maths. As on
   the console's own number circuitry, a stored exponent of 0 counts as zero, and there is no infinity or "not a
   number". The parts' kinds: 2 zero, 3 an ordinary number. In: `input`, the stored number; `number`, the parts. The
   float sums of libgcc call it first; the game never calls it by name.
   Name: libgcc's __unpack_f, the symbol it is linked under; sdfUnpackFloat is the name in Shin Megami Tensei III's
   decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SMT3 src/smt3/sdk/libgcc.c sdfUnpackFloat
void sdfUnpackFloat(const void *input, fp_number_type *number)  {
    f32_bits bits;
    u32 exponent;
    u32 fraction;

    bits.f = *(const f32 *)input;
    exponent = (bits.u >> 23) & 0xFF;
    fraction = bits.u & 0x7FFFFF;
    number->sign = bits.u >> 31;
    if (exponent == 0) {
        number->class = 2;
        return;
    }
    /* An ordinary number (kind 3): take off the 127 the stored exponent has added; put back the leading 1 the stored
       form leaves out, at bit 30 (0x40000000), with the 23 stored digits moved up 7 places for rounding room. */
    number->normal_exp = exponent - 127;
    number->class = 3;
    number->fraction = (fraction << 7) | 0x40000000;
}

/* Splits a stored 8-byte decimal number (a double) into its parts for the software double routines. Kinds: 0 a
   signalling "not a number" (meant to report an error), 1 a quiet "not a number" (passed on by sums), 2 zero, 3 an
   ordinary number, 4 infinity. In: `x`, the stored number; `u`, the parts. Every double sum calls it first; the game
   never calls it by name.
   Name: libgcc's __unpack_d, the symbol it is linked under; sdfUnpackDouble is the name in Shin Megami Tensei III's
   decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SMT3 src/smt3/sdk/libgcc.c sdfUnpackDouble
void sdfUnpackDouble(const double *x, fp_number_type_df *u)  {
    sdfDoubleBits_t input;
    u64 fraction;
    u32 exponent;

    input.value = *x;
    exponent = input.fields.exponent;
    fraction = input.fields.fraction;
    u->sign = input.fields.sign;
    /* A stored exponent of 0 counts as zero (kind 2). */
    if (exponent == 0) {
        u->class = 2;
    /* The highest exponent, 0x7FF, marks infinity (kind 4, no stored digits) or "not a number" (some stored digits):
       quiet (1) when stored digit 51 is set, else signalling (0). Both get the unpacked exponent 0x3FF (1023), the
       largest an ordinary number has. Infinity gets the single digit 1 at bit 60 (bit: binary digit), the place of an
       ordinary number's leading 1. */
    } else if (exponent == 0x7FF) {
        u->normal_exp = 0x3FF;
        if (fraction == 0) {
            u->class = 4;
            u->fraction = (u64)1 << 60;
        } else {
            if (fraction & ((u64)1 << 51)) {
                u->class = 1;
            } else {
                u->class = 0;
            }
            u->fraction = fraction;
        }
    /* Otherwise an ordinary number (kind 3): take off the 1023 (0x3FF) the stored exponent has added, and put back
       the leading 1 the stored form leaves out, at bit 60, with the 52 stored digits moved up 8 places. */
    } else {
        fraction = (fraction << 8) | ((u64)1 << 60);
        u->normal_exp = exponent - 0x3FF;
        u->class = 3;
        u->fraction = fraction;
    }
}

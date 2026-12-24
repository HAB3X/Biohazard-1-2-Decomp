// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* BOTH GAMES | libraries > open source > libgcc > _div_df.c */
/* From Raidou's decomp (Megami-Decomps/raidou-decomp, used with the author's permission): src/shared/sdk/libgcc/_div_df.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Games: Both games. Versions: Japanese. */
#define __pack_df __pack_d
#define libgccDfInvalidResult __thenan_df
#define sdfUnpackDouble __unpack_d
#include "libgcc/common_10.h"
#include "libgcc/sdk_libgcc_2.h"

typedef struct fp_number_type_df {
    s32 class;
    s32 sign;
    s32 normal_exp;
    long fraction;
} fp_number_type_df;

extern void sdfUnpackDouble(const double *value, fp_number_type_df *parts);
extern f64 __pack_df(const fp_number_type_df *parts);
extern const fp_number_type_df libgccDfInvalidResult;

/* Says whether an unpacked decimal number is "not a number" (the result of a sum with no answer, such as 0 divided
   by 0).
   Games: Both games.
   Versions: Japanese. */
static inline s32 dfIsNaN(const fp_number_type_df *number) {
    return (u32)number->class < 2;
}

/* Says whether an unpacked decimal number is zero.
   Games: Both games.
   Versions: Japanese. */
static inline s32 dfIsZero(const fp_number_type_df *number) {
    return number->class == 2;
}

/* Says whether an unpacked decimal number is infinity.
   Games: Both games.
   Versions: Japanese. */
static inline s32 dfIsInfinity(const fp_number_type_df *number) {
    return number->class == 4;
}

/* Divides one unpacked double-precision number by another, bit by bit, as long division. It handles the special
   cases first (not-a-number, zero, infinity). The PS2's processor only does single-precision decimals in hardware,
   so the compiler's helper library does doubles in software like this.
   Games: Both games.
   Versions: Japanese. */
static inline const fp_number_type_df *dfDivideParts(fp_number_type_df *numerator,
                                                    fp_number_type_df *denominator) {
    u64 remainder;
    u64 divisor;
    u64 quotient;
    u64 bit;

    if (dfIsNaN(numerator)) return numerator;
    if (dfIsNaN(denominator)) return denominator;
    numerator->sign ^= denominator->sign;
    if (dfIsInfinity(numerator) || dfIsZero(numerator)) {
        if (numerator->class == denominator->class) return &libgccDfInvalidResult;
        return numerator;
    }
    if (dfIsInfinity(denominator)) {
        numerator->fraction = 0;
        numerator->normal_exp = 0;
        return numerator;
    }
    if (dfIsZero(denominator)) {
        numerator->class = 4;
        return numerator;
    }
    numerator->normal_exp -= denominator->normal_exp;
    remainder = (u64)numerator->fraction;
    divisor = (u64)denominator->fraction;
    if (remainder < divisor) {
        numerator->normal_exp--;
        remainder <<= 1;
    }
    bit = 1ULL << 60;
    quotient = 0;
    while (bit != 0) {
        u64 nextRemainder;

        if (remainder >= divisor) {
            remainder -= divisor;
            quotient |= bit;
        }
        nextRemainder = remainder << 1;
        bit >>= 1;
        remainder = nextRemainder;
    }
    numerator->fraction = quotient;
    return numerator;
}

/* Divides two double-precision decimal numbers in software: unpacks both, divides the parts, and packs the answer.
   The compiler calls it wherever the code divides doubles.
   Games: Both games.
   Versions: Japanese. */
// src: RAIDOU src/shared/sdk/libgcc/_div_df.c dpdiv
f64 dpdiv(f64 a, f64 b) {
    fp_number_type_df numerator;
    fp_number_type_df denominator;
    const fp_number_type_df *result;

    sdfUnpackDouble(&a, &numerator);
    sdfUnpackDouble(&b, &denominator);
    result = dfDivideParts(&numerator, &denominator);
    return __pack_df(result);
}

// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* BOTH GAMES | libraries > open source > libgcc > _mul_df.c */
/* From Raidou's decomp (Megami-Decomps/raidou-decomp, used with the author's permission): src/shared/sdk/libgcc/_mul_df.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define __pack_df __pack_d
#define libgccDfInvalidResult __thenan_df
#define sdfUnpackDouble __unpack_d
#include "libgcc/common_10.h"
#include "libgcc/ps2asm_2.h"
#include "libgcc/sdk_libc.h"
#include "libgcc/sdk_libkernl_2.h"

typedef struct fp_number_type_df {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u64 fraction;
} fp_number_type_df;

extern f64 __pack_df(const fp_number_type_df *u);

extern void sdfUnpackDouble(const double *x, fp_number_type_df *u);

extern const fp_number_type_df libgccDfInvalidResult;

/* Says whether an unpacked decimal number is "not a number": the result of a sum with no answer, such as 0 divided by
   0.
   Games: Both games.
   Versions: Japanese. */
static inline s32 dfIsNaN(const fp_number_type_df *number)  {
    return (u32)number->class < 2;
}

/* Says whether an unpacked decimal number is zero.
   Games: Both games.
   Versions: Japanese. */
static inline s32 dfIsZero(const fp_number_type_df *number)  {
    return number->class == 2;
}

/* Says whether an unpacked decimal number is infinity.
   Games: Both games.
   Versions: Japanese. */
static inline s32 dfIsInfinity(const fp_number_type_df *number)  {
    return number->class == 4;
}

/* Multiplies two unpacked double-precision numbers. In: `left`, `right`; `result`, room for the answer. Out: the
   answer (one of the three records, or a fixed "not a number" value).
   Games: Both games.
   Versions: Japanese. */
static inline const fp_number_type_df *dfMultiplyParts(fp_number_type_df *left,
                                                       fp_number_type_df *right,
                                                       fp_number_type_df *result)  {
    u64 leftLow;
    u64 leftHigh;
    u64 rightLow;
    u64 rightHigh;
    u64 lowProduct;
    u64 crossLeft;
    u64 crossRight;
    u64 cross;
    u64 low;
    u64 high;
    u64 highProduct;

    /* Step 1. Special cases, each with the sign worked out: "not a number" stays so; infinity times zero has no
       answer; infinity times anything else is infinity; zero times anything is zero. */
    if (dfIsNaN(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsNaN(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }
    if (dfIsInfinity(left)) {
        if (dfIsZero(right)) {
            return &libgccDfInvalidResult;
        }
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsInfinity(right)) {
        if (dfIsZero(left)) {
            return &libgccDfInvalidResult;
        }
        right->sign = left->sign != right->sign;
        return right;
    }
    if (dfIsZero(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsZero(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }

    /* Step 2. Multiply the two sets of 64-bit digits into a 128-bit product. The processor multiplies 32 bits at a
       time, so each number is cut in two halves and the four part-products are added up with their carries, as in long
       multiplication on paper. */
    leftLow = (u64)left->fraction & 0xFFFFFFFFULL;
    leftHigh = (u64)left->fraction >> 32;
    rightLow = (u64)right->fraction & 0xFFFFFFFFULL;
    rightHigh = (u64)right->fraction >> 32;
    lowProduct = rightLow * leftLow;
    crossLeft = rightHigh * leftLow;
    crossRight = rightLow * leftHigh;
    highProduct = rightHigh * leftHigh;
    {
        u64 upperAccum = 0;
        u64 lowerAccum;
        u64 shiftedCross;
        cross = crossLeft + crossRight;
        if (cross < crossLeft) {
            upperAccum += (u64)1 << 32;
        }
        shiftedCross = (cross << 32) & 0xFFFFFFFF00000000ULL;
        lowerAccum = lowProduct + shiftedCross;
        if (lowerAccum < lowProduct) {
            upperAccum++;
        }
        upperAccum += ((cross >> 32) & 0xFFFFFFFFULL) + highProduct;
        high = upperAccum;
        low = lowerAccum;
    }

    /* Step 3. Multiplying adds the exponents. The sign is negative when the two signs differ. */
    result->normal_exp = left->normal_exp + right->normal_exp;
    result->sign = left->sign != right->sign;
    result->normal_exp += 4;
    /* Step 4. Shift the product until its top bit sits where the format expects it, adjusting the exponent to keep the
       value the same. */
    while (high > (~(u64)0 >> 3)) {
        result->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= (u64)1 << 63;
        }
        high >>= 1;
    }
    while (high <= (~(u64)0 >> 4)) {
        result->normal_exp--;
        high <<= 1;
        if (low & ((u64)1 << 63)) {
            high |= 1;
        }
        low <<= 1;
    }

    result->class = 3;
    result->fraction = high;
    return result;
}

f64 dpmul(f64 a, f64 b);

f64 __pack_df(const fp_number_type_df *u);

void sdfUnpackDouble(const double *x, fp_number_type_df *u);

/* Multiplies two double-precision decimal numbers in software. The compiler calls it wherever the code multiplies
   doubles.
   Games: Both games.
   Versions: Japanese. */
// src: RAIDOU src/shared/sdk/libgcc/_mul_df.c dpmul
f64 dpmul(f64 a, f64 b)  {
    fp_number_type_df left;
    fp_number_type_df right;
    fp_number_type_df result;

    sdfUnpackDouble(&a, &left);
    sdfUnpackDouble(&b, &right);
    return __pack_df(dfMultiplyParts(&left, &right, &result));
}

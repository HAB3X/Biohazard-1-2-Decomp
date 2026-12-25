// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > dp_bit.c */
/* Decimal-number sums done in software for "double" numbers (8 bytes, about 16 digits), part of libgcc, the
   compiler's helper library. The PS2's processor has no hardware for 8-byte decimals, so the compiler turns every such
   sum in the game's C into a call to one of these.
   Terms: a decimal number is stored as a sign, an exponent (the power of two it is scaled by) and its digits (the
   "fraction", in binary). Unpacked, the digits sit in a 64-bit word with 8 spare low bits (NGARDS) kept for
   rounding, and the leading 1 at bit 60 (IMPLICIT_1); a sum that carries reaches bit 61 (IMPLICIT_2). Packed, the
   exponent is stored with 1023 added (EXPBIAS); the highest exponent, 0x7FF (EXPMAX), marks infinity and "not a
   number" (NaN, the answer to a sum with no answer, such as infinity minus infinity). QUIET_NAN is the digit bit that
   marks a NaN as the ordinary kind. FRACBITS (52) is how many digits a double keeps. NORMAL_EXPMIN (-1022) is the
   smallest exponent an ordinary number may have. LSHIFT moves the digits one place down, keeping a note when a 1
   falls off the end. A bit is one binary digit; shifting moves the digits up or down some places.
   Who calls these: the game never calls them by name. The compiler (the program that turns our C into machine code)
   puts a call to one wherever C code works with doubles.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/libgcc/dp_bit.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/dp_bit.h"
#include "libgcc/softfloat.h"
#define MAX_SI_INT ((SItype)((unsigned)(~0) >> 1))
#define MAX_USI_INT ((USItype)~0)
#define F_D_BITOFF (52 + 8 - (23 + 7)) /* 30: how many more digit bits a double has than a 4-byte float, both unpacked */

/* Packs a double-precision number from its parts (sign, exponent, digits) into the 8-byte form the processor stores.
   In: `src`, the parts. Out: the packed number. Every sum below ends with it.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c __pack_d
FLO_type __pack_d(fp_number_type *src)  {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    /* "Not a number" and infinity both use the highest exponent; infinity has no digits. */
    if (isnan(src)) {
        exp = EXPMAX;
        fraction |= QUIET_NAN;
    } else if (isinf(src)) {
        exp = EXPMAX;
        fraction = 0;
    /* Zero is all zeros. */
    } else if (iszero(src)) {
        exp = 0;
        fraction = 0;
    /* Marked as an ordinary number but with no digits: stored as zero's exponent, 0 (as libgcc's source has it). */
    } else if (fraction == 0) {
        exp = 0;
    } else {
        /* An ordinary number: too small becomes zero, too big becomes infinity; otherwise the exponent is stored with
           a fixed amount added, and the spare low digits kept for rounding are dropped. */
        if (src->normal_exp < NORMAL_EXPMIN) {
            exp = 0;
            fraction = 0;
        } else if (src->normal_exp > EXPBIAS) {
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

void __unpack_d(FLO_union_type *src, fp_number_type *dst);

/* Adds two unpacked double-precision numbers. In: `a`, `b`; `tmp`, room for the answer. Out: the answer (one of the
   three records, or a fixed "not a number" value). dpadd and dpsub call it.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c _fpadd_parts
fp_number_type *_fpadd_parts(fp_number_type *a, fp_number_type *b, fp_number_type *tmp)  {
    intfrac tfraction;
    int a_normal_exp;
    int b_normal_exp;
    fractype a_fraction;
    fractype b_fraction;

    /* Step 1. Special cases. "Not a number" stays so. Infinity plus the opposite infinity has no answer; otherwise
       infinity wins. Adding zero changes nothing. */
    if (isnan(a)) {
        return a;
    }
    if (isnan(b)) {
        return b;
    }
    if (isinf(a)) {
        if (isinf(b) && a->sign != b->sign) {
            return nan();
        }
        return a;
    }
    if (isinf(b)) {
        return b;
    }
    if (iszero(b)) {
        if (iszero(a)) {
            *tmp = *a;
            tmp->sign = a->sign & b->sign; /* 0 + 0 is +0; only -0 + -0 is -0, as the decimal-number standard says */
            return tmp;
        }
        return a;
    }
    if (iszero(a)) {
        return b;
    }

    /* Step 2. Line the two numbers up: shift the digits of the one with the smaller exponent down until the exponents
       agree. When they are too far apart, the smaller one counts as nothing. LSHIFT, despite its name, moves the digits
       DOWN one place, keeping the lowest bit so rounding still knows something was there. */
    {
        int diff;

        a_normal_exp = a->normal_exp;
        b_normal_exp = b->normal_exp;
        a_fraction = a->fraction.ll;
        b_fraction = b->fraction.ll;

        diff = a_normal_exp - b_normal_exp;

        if (diff < 0) {
            diff = -diff;
        }
        if (diff < FRAC_NBITS) {
            while (a_normal_exp > b_normal_exp) {
                b_normal_exp++;
                LSHIFT(b_fraction);
            }
            while (b_normal_exp > a_normal_exp) {
                a_normal_exp++;
                LSHIFT(a_fraction);
            }
        } else {
            if (a_normal_exp > b_normal_exp) {
                b_normal_exp = a_normal_exp;
                b_fraction = 0;
            } else {
                a_normal_exp = b_normal_exp;
                a_fraction = 0;
            }
        }
    }

    /* Step 3. Different signs: subtract, and take the sign of the larger. Then shift up until the leading 1 is back at
       bit 60 (IMPLICIT_1). */
    if (a->sign != b->sign) {
        if (a->sign) {
            tfraction = -a_fraction + b_fraction;
        } else {
            tfraction = a_fraction - b_fraction;
        }
        if (tfraction >= 0) {
            tmp->sign = 0;
            tmp->normal_exp = a_normal_exp;
            tmp->fraction.ll = tfraction;
        } else {
            tmp->sign = 1;
            tmp->normal_exp = a_normal_exp;
            tmp->fraction.ll = -tfraction;
        }

        while (tmp->fraction.ll < IMPLICIT_1 && tmp->fraction.ll) {
            tmp->fraction.ll <<= 1;
            tmp->normal_exp--;
        }
    /* Same signs: add. */
    } else {
        tmp->sign = a->sign;
        tmp->normal_exp = a_normal_exp;
        tmp->fraction.ll = a_fraction + b_fraction;
    }
    tmp->class = CLASS_NUMBER;

    /* Step 4. If the sum carried into bit 61 (IMPLICIT_2), shift down once (LSHIFT moves the digits down). */
    if (tmp->fraction.ll >= IMPLICIT_2) {
        LSHIFT(tmp->fraction.ll);
        tmp->normal_exp++;
    }
    return tmp;
}

/* Adds two 8-byte decimal numbers in software: unpacks both, adds the parts, packs the answer. The compiler calls it
   wherever the C adds two doubles.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c dpadd
FLO_type dpadd(FLO_type arg_a, FLO_type arg_b)  {
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    fp_number_type *res;

    __unpack_d((FLO_union_type *)&arg_a, &a);
    __unpack_d((FLO_union_type *)&arg_b, &b);

    res = _fpadd_parts(&a, &b, &tmp);

    return __pack_d(res);
}

/* Subtracts one 8-byte decimal number from another in software, by flipping the second one's sign and adding. The
   compiler calls it wherever the C subtracts doubles.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c dpsub
FLO_type dpsub(FLO_type arg_a, FLO_type arg_b)  {
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    fp_number_type *res;

    __unpack_d((FLO_union_type *)&arg_a, &a);
    __unpack_d((FLO_union_type *)&arg_b, &b);
    b.sign ^= 1;

    res = _fpadd_parts(&a, &b, &tmp);

    return __pack_d(res);
}

/* Compares two 8-byte decimal numbers already split into their parts. In: `a`, `b`. Out: -1 when `a` is less, 0 when
   equal, 1 when greater; also 1 when either is "not a number". The compare helpers call it for the C's <, > and ==.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c __fpcmp_parts_d
int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b)  {
    if (isnan(a) || isnan(b)) {
        return 1;
    }
    /* Infinities: the sign decides. */
    if (isinf(a) && isinf(b)) {
        return b->sign - a->sign;
    }
    if (isinf(a)) {
        return a->sign ? -1 : 1;
    }
    if (isinf(b)) {
        return b->sign ? 1 : -1;
    }
    /* Zeros: two zeros are equal; against a zero, the other number's sign decides. */
    if (iszero(a) && iszero(b)) {
        return 0;
    }
    if (iszero(a)) {
        return b->sign ? 1 : -1;
    }
    if (iszero(b)) {
        return a->sign ? -1 : 1;
    }
    /* Different signs: the negative one is less. */
    if (a->sign != b->sign) {
        return a->sign ? -1 : 1;
    }
    /* Same sign: the larger exponent is further from zero, then the larger digits. For negative numbers, further from
       zero is less. */
    if (a->normal_exp > b->normal_exp) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp < b->normal_exp) {
        return a->sign ? 1 : -1;
    }
    if (a->fraction.ll > b->fraction.ll) {
        return a->sign ? -1 : 1;
    }
    if (a->fraction.ll < b->fraction.ll) {
        return a->sign ? 1 : -1;
    }
    return 0;
}

/* Turns an 8-byte decimal number into a 4-byte whole number (-2,147,483,648 to 2,147,483,647), dropping the
   fraction. Zero and "not a number" give 0. A value too big to fit gives the largest or smallest whole number there
   is. The compiler calls it wherever the C turns a double into an int.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c dptoli
SItype dptoli(FLO_type arg_a)  {
    fp_number_type a;
    SItype tmp;

    __unpack_d((FLO_union_type *)&arg_a, &a);
    if (iszero(&a)) {
        return 0;
    }
    if (isnan(&a)) {
        return 0;
    }
    if (isinf(&a)) {
        return a.sign ? (-MAX_SI_INT) - 1 : MAX_SI_INT;
    }
    /* Smaller than 1: the answer is 0. */
    if (a.normal_exp < 0) {
        return 0;
    }
    /* 2 to the power 31 or more: too big; give the largest (or smallest) there is. */
    if (a.normal_exp > 30) {
        return a.sign ? (-MAX_SI_INT) - 1 : MAX_SI_INT;
    }
    /* Shift the digits down so only the whole part is left (the leading 1 sits at bit FRACBITS + NGARDS, 60), and put
       the sign back. */
    tmp = a.fraction.ll >> ((FRACBITS + NGARDS) - a.normal_exp);
    return a.sign ? (-tmp) : (tmp);
}

/* Builds an 8-byte decimal number from its kind (ordinary, zero, infinity, not a number), a sign, an exponent and
   digits. The 4-byte float helpers call it when they turn a float into a double.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c __make_dp
DFtype __make_dp(fp_class_type class, unsigned int sign, int exp, UDItype frac)  {
    fp_number_type in;

    in.class = class;
    in.sign = sign;
    in.normal_exp = exp;
    in.fraction.ll = frac;
    return __pack_d(&in);
}

/* Turns an 8-byte decimal number into a 4-byte one (a float), which has fewer digits. The digits that do not fit are
   dropped, but a note is kept that something was there, so the rounding comes out right. The compiler calls it
   wherever the C turns a double into a float.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c dptofp
SFtype dptofp(DFtype arg_a)  {
    fp_number_type in;
    USItype sffrac;

    __unpack_d((FLO_union_type *)&arg_a, &in);
    sffrac = in.fraction.ll >> F_D_BITOFF; /* keep the top digits, the ones a float has room for */

    if ((in.fraction.ll & (((USItype)1 << F_D_BITOFF) - 1)) != 0) {
        sffrac |= 1;
    }
    return __make_fp(in.class, in.sign, in.normal_exp, sffrac);
}

/* Turns an 8-byte decimal number into a 4-byte whole number with no sign (0 to 4,294,967,295), dropping the
   fraction. Zero, "not a number", negative values and values under 1 give 0. A value too big to fit gives the largest
   there is. The compiler calls it wherever the C turns a double into an unsigned int.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c dptoul
USItype dptoul(FLO_type arg_a)  {
    fp_number_type a;

    __unpack_d((FLO_union_type *)&arg_a, &a);
    if (iszero(&a)) {
        return 0;
    }
    if (isnan(&a)) {
        return 0;
    }
    if (a.sign) {
        return 0;
    }
    if (isinf(&a)) {
        return MAX_USI_INT;
    }
    if (a.normal_exp < 0) {
        return 0;
    }
    /* 2 to the power 32 or more: too big. Otherwise move the digits so only the whole part is left: down, as the
       leading 1 sits at bit 60. (The "move up" case, an exponent over 60, cannot happen after the check above.) */
    if (a.normal_exp > 31) {
        return MAX_USI_INT;
    } else if (a.normal_exp > (FRACBITS + NGARDS)) {
        return a.fraction.ll << (a.normal_exp - (FRACBITS + NGARDS));
    } else {
        return a.fraction.ll >> ((FRACBITS + NGARDS) - a.normal_exp);
    }
}

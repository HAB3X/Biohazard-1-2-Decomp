// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > _umoddi3.c */
/* From Shadow Tower Abyss's decomp (verdite-project/sta-decomp, MIT; its licence is in LICENSE beside this file): src/sce/libgcc/_umoddi3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libgcc/libgcc2.h"

typedef int SItype;

typedef unsigned int USItype;

typedef long long DItype;

typedef unsigned long long UDItype;

extern struct DIstruct {
    SItype low, high;
};

typedef union {
    struct DIstruct s;
    DItype ll;
} DIunion;

#define SI_TYPE_SIZE 32
#define __BITS4 (SI_TYPE_SIZE / 4)
#define __ll_B ((USItype)1 << (SI_TYPE_SIZE / 2)) /* STA: gcc 2.96's longlong.h */
#define __ll_lowpart(t) ((USItype)(t) % __ll_B)
#define __ll_highpart(t) ((USItype)(t) / __ll_B)

/* For each byte value 0 to 255, how many binary digits it needs (count_leading_zeros below uses it to find a number's
   top 1 bit). Compiled here as in the original; the link uses the game's copy (D_0021A120). */
static const unsigned char __clz_tab[256] = {
    0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
};

#define count_leading_zeros(count, x)                                                              \
    do {                                                                                           \
        USItype __xr = (x);                                                                        \
        USItype __a;                                                                               \
                                                                                                   \
        if (SI_TYPE_SIZE <= 32) {                                                                  \
            __a = __xr < ((USItype)1 << 2 * __BITS4)                                               \
                      ? (__xr < ((USItype)1 << __BITS4) ? 0 : __BITS4)                             \
                      : (__xr < ((USItype)1 << 3 * __BITS4) ? 2 * __BITS4 : 3 * __BITS4);          \
        } else {                                                                                   \
            for (__a = SI_TYPE_SIZE - 8; __a > 0; __a -= 8)                                        \
                if (((__xr >> __a) & 0xff) != 0)                                                   \
                    break;                                                                         \
        }                                                                                          \
                                                                                                   \
        (count) = SI_TYPE_SIZE - (__clz_tab[__xr >> __a] + __a);                                   \
    } while (0)
#define umul_ppmm(w1, w0, u, v)                                                                    \
    __asm__("multu %2,%3"                                                                          \
            : "=l"((USItype)(w0)), "=h"((USItype)(w1))                                             \
            : "d"((USItype)(u)), "d"((USItype)(v)))
#define sub_ddmmss(sh, sl, ah, al, bh, bl)                                                         \
    do {                                                                                           \
        USItype __x;                                                                               \
        __x = (al) - (bl);                                                                         \
        (sh) = (ah) - (bh) - (__x > (al));                                                         \
        (sl) = __x;                                                                                \
    } while (0)
#define udiv_qrnnd(q, r, n1, n0, d)                                                                \
    do {                                                                                           \
        USItype __d1, __d0, __q1, __q0;                                                            \
        USItype __r1, __r0, __m;                                                                   \
        __d1 = __ll_highpart(d);                                                                   \
        __d0 = __ll_lowpart(d);                                                                    \
                                                                                                   \
        __r1 = (n1) % __d1;                                                                        \
        __q1 = (n1) / __d1;                                                                        \
        __m = (USItype)__q1 * __d0;                                                                \
        __r1 = __r1 * __ll_B | __ll_highpart(n0);                                                  \
        if (__r1 < __m) {                                                                          \
            __q1--, __r1 += (d);                                                                   \
            if (__r1 >= (d))                                                                       \
                if (__r1 < __m)                                                                    \
                    __q1--, __r1 += (d);                                                           \
        }                                                                                          \
        __r1 -= __m;                                                                               \
                                                                                                   \
        __r0 = __r1 % __d1;                                                                        \
        __q0 = __r1 / __d1;                                                                        \
        __m = (USItype)__q0 * __d0;                                                                \
        __r0 = __r0 * __ll_B | __ll_lowpart(n0);                                                   \
        if (__r0 < __m) {                                                                          \
            __q0--, __r0 += (d);                                                                   \
            if (__r0 >= (d))                                                                       \
                if (__r0 < __m)                                                                    \
                    __q0--, __r0 += (d);                                                           \
        }                                                                                          \
        __r0 -= __m;                                                                               \
                                                                                                   \
        (q) = (USItype)__q1 * __ll_B | __q0;                                                       \
        (r) = __r0;                                                                                \
    } while (0)

/* Divides one 8-byte whole number with no sign by another and also gives the remainder. The processor's own divide
   handles 4 bytes, so the work is done in 4-byte halves, as in long division on paper. In: `n`, the number; `d`, what
   to divide by; `rp`, where to put the remainder (0 to skip it). Out: the answer. __umoddi3 below calls it; the game
   never calls it by name.
   Words: a bit is one binary digit (a 4-byte half holds 32). Shifting moves every digit up some places, as
   multiplying by 2 once per place. The processor's divide step needs the divisor's top digit to be 1, so both numbers
   are shifted up by the same amount first and the remainder is shifted back down at the end.
   Name: libgcc's own name, as Shadow Tower Abyss's decomp has it.
   Games: Both games.
   Versions: Japanese. */
static __inline__ UDItype __udivmoddi4(UDItype n, UDItype d, UDItype *rp) {
    DIunion ww;
    DIunion nn, dd;
    DIunion rr;
    USItype d0, d1, n0, n1, n2;
    USItype q0, q1;
    USItype b, bm;

    /* Step 1. Split both numbers into high and low halves. */
    nn.ll = n;
    dd.ll = d;

    d0 = dd.s.low;
    d1 = dd.s.high;
    n0 = nn.s.low;
    n1 = nn.s.high;

    /* Case A. The divisor fits in 32 bits. */
    if (d1 == 0) {
        /* A1. The answer fits in 32 bits too: shift both so the divisor's top bit is set (the divide step needs that),
           then one divide step. */
        if (d0 > n1) {
            count_leading_zeros(bm, d0);

            if (bm != 0) {
                d0 = d0 << bm;
                n1 = (n1 << bm) | (n0 >> (SI_TYPE_SIZE - bm));
                n0 = n0 << bm;
            }

            udiv_qrnnd(q0, n0, n1, n0, d0);
            q1 = 0;
        /* A2. The answer needs both halves: two divide steps, high half first. */
        } else {
            if (d0 == 0)
                d0 = 1 / d0; /* divide by zero on purpose, as libgcc does, so dividing by 0 acts as it does for 4-byte numbers */

            count_leading_zeros(bm, d0);

            if (bm == 0) {
                /* no shift needed: the divisor's top bit is already 1, so the high half of the answer is 1. This case must be
                   handled apart, because shifting a 4-byte number by 32 places does not work */

                n1 -= d0;
                q1 = 1;
            } else {
                /* shift both so the divisor's top bit is 1 */

                b = SI_TYPE_SIZE - bm;

                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;

                udiv_qrnnd(q1, n1, n2, n1, d0);
            }

            /* the high half is now smaller than the divisor, so the next divide step fits */

            udiv_qrnnd(q0, n0, n1, n0, d0);
        }

        /* The remainder is shifted back down. */
        if (rp != 0) {
            rr.s.low = n0 >> bm;
            rr.s.high = 0;
            *rp = rr.ll;
        }
    /* Case B. The divisor needs more than 32 bits. */
    } else {
        /* B1. It is bigger than the number: the answer is 0 and the remainder is the number itself. */
        if (d1 > n1) {
            q0 = 0;
            q1 = 0;

            /* the remainder is the whole number */
            if (rp != 0) {
                rr.s.low = n0;
                rr.s.high = n1;
                *rp = rr.ll;
            }
        /* B2. Otherwise the answer fits in 32 bits. With no shift needed it is 0 or 1. Otherwise: shift, one divide
           step by the divisor's high half, then correct the guess by one if it was too big. */
        } else {
            count_leading_zeros(bm, d1);
            if (bm == 0) {
                /* no shift needed: both top bits are 1, so the answer is 0 or 1. Handled apart for the same reason as above */

                /* the test below may assume n1 >= d1: the code only gets here when that holds */
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    sub_ddmmss(n1, n0, n1, n0, d1, d0);
                } else
                    q0 = 0;

                q1 = 0;

                if (rp != 0) {
                    rr.s.low = n0;
                    rr.s.high = n1;
                    *rp = rr.ll;
                }
            } else {
                USItype m1, m0;
                /* shift both so the divisor's top bit is 1 */

                b = SI_TYPE_SIZE - bm;

                d1 = (d1 << bm) | (d0 >> b);
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;

                udiv_qrnnd(q0, n1, n2, n1, d1);
                umul_ppmm(m1, m0, q0, d0);

                if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                    q0--;
                    sub_ddmmss(m1, m0, m1, m0, d1, d0);
                }

                q1 = 0;

                /* the remainder: what is left, shifted back down */
                if (rp != 0) {
                    sub_ddmmss(n1, n0, n1, n0, m1, m0);
                    rr.s.low = (n1 << b) | (n0 >> bm);
                    rr.s.high = n1 >> bm;
                    *rp = rr.ll;
                }
            }
        }
    }

    /* Step 2. Put the two halves of the answer together. */
    ww.s.low = q0;
    ww.s.high = q1;
    return ww.ll;
}

/* Gives the remainder when one 8-byte whole number with no sign is divided by another. The compiler calls it wherever
   C code takes the remainder (the % sign) of two such numbers; the game never calls it by name. (The compiler is the
   program that turns our C into machine code.)
   Name: libgcc's own name, as Shadow Tower Abyss's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: STA src/sce/libgcc/_umoddi3.c __umoddi3
UDItype __umoddi3(UDItype u, UDItype v) {
    UDItype w;

    (void)__udivmoddi4(u, v, &w);

    return w;
}

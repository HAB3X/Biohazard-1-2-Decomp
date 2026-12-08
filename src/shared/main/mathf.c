/* The game's float maths: wrappers around the C library's and around VU0 routines (vu0math). */
#include "common.h"

f32 acosf(f32 x);
f32 atanf(f32 x);
f32 atan2f(f32 y, f32 x);
f32 floorf(f32 x);
f32 modff(f32 x, f32 *ip);
f32 func_0018EDB0(f32 x);                   /* sin on VU0 */
f32 func_0018EED0(f32 x);                   /* cos on VU0 */
void flPS2SinCosFast(f32 *out, f32 x);        /* sin and cos on VU0 */
f32 flSqrt(f32 x);                   /* sqrt on VU0 */

/* A vector's copy. */
typedef struct {
    f32 x, y, z;
} Vec3f;

void flSinCos(f32 *s, f32 *c, f32 x);
void flvecRotY(f32 *v, f32 angle);
f32 flArcTan(f32 x);
extern f32 D_00239C94;          /* pi */
extern f32 D_00239C98;          /* -2 pi */
void flmatMakeScale33(f32 x, f32 y, f32 z, f32 *m);    /* VU0: scale matrix */
void flmatMul33_2(f32 *a, const f32 *b);           /* VU0: a = a * b */

// src: MH1 0x00173300
/* Copies a three-float vector. */
void flvecCopy(f32 *dst, const f32 *src) {
    *(Vec3f *)dst = *(const Vec3f *)src;
}

/* Turns v by angle about y. */
/* |x| */
// src: MH1 0x00173540
/* Absolute value of a float. */
f32 flAbs(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

// src: MH1-SYM 0x00173560
/* Arc cosine. */
f32 flArcCos(f32 x) {
    return acosf(x);
}

/* asin */
// src: MH1 0x00173570
/* Arc sine, worked out from the arc tangent. */
f32 flArcSin(f32 x) {
    return flArcTan(x / flSqrt(1.0f + -x * x));
}

// src: MH1-SYM 0x001735D0
/* Arc tangent. */
f32 flArcTan(f32 x) {
    return atanf(x);
}

/* Returns the arc tangent of y over x. */
f32 atan2_float_tail_adapter(f32 y, f32 x) {
    return atan2f(y, x);
}

/* Calls the sine routine at 0x18EDB0. */
f32 func_00191B60(f32 x) {
    return func_0018EDB0(x);
}

/* Returns the cosine of x. */
f32 cosine_vu0_tail_adapter(f32 x) {
    return func_0018EED0(x);
}

#ifdef NON_MATCHING   /* the original keeps s and c in a2/t1 across the VU0 call */
// src: MH1-SYM 0x00173620
/* Gives the sine and cosine of an angle through the fast PS2 routine. */
void flSinCos(f32 *s, f32 *c, f32 x) {
    f32 v[4];

    flPS2SinCosFast(v, x);
    *s = v[0];
    *c = v[1];
}
#endif

// src: MH1-SYM 0x00173660
/* Rounds a float down. */
f32 flFloor(f32 x) {
    return floorf(x);
}

/* the fractional part */
f32 fractional_part(f32 x) {
    f32 ip;

    return modff(x, &ip);
}

/* A 16-bit angle (0x10000 = a full turn) in radians, -pi..pi */
f32 turn65536_units_to_radians_single_wrap(u32 a) {
    f32 r = 0.0054931640625f * a;

    r = D_00239C94 * r / 180.0f;

    if (!(r <= D_00239C94)) {
        r += D_00239C98;
    }
    return r;
}

/* Scales matrix m by s. */
void compose_basis_diagonal_scale_from_vector(f32 *m, const f32 *s) {
    f32 t[16];

    flmatMakeScale33(s[0], s[1], s[2], t);
    flmatMul33_2(m, t);
}

/* sqrt of |x| */
f32 flAbsSqrt(f32 x) {
    return flSqrt(flAbs(x));
}

/* BOTH GAMES | engine > maths > mathf.c */
/* Capcom's fl maths library, the part in plain C: absolute value, square root of it, the arc functions (which turn a
   sine, cosine or slope back into an angle), rounding down, the part after the point, the change from the game's angles
   to radians, and small wrappers that give the C library's float functions and the VU0 sine and cosine
   (fast_sincos_f1.s and fast_sincos_f2.s; VU0 is the PlayStation 2's small maths processor beside the main one) the
   library's own names. Also a 3x3 scale by a vector and a vector copy. The rest of the matrix and vector work runs on
   VU0, in engine_math.c.

   The game stores most angles as whole numbers, 0x10000 (65,536) to a full turn; flConvertStoR turns one into radians
   (the maths unit where a full turn is two pi, about 6.28). The names are Capcom's, from Monster Hunter's symbols (its
   files flm01.c to flm03.c); the ones marked as guesses in the symbol list follow their pattern.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/engine_math.h"
#include "capcom/libm.h"
#include "mathf_decls.h"

/* flArcSin uses flArcTan before it is defined below. (vu0.h also declares the VU0 sine and cosine, but it cannot be
   included beside engine_math.h yet: vu0.h puts the matrix last in some fl prototypes, where Capcom's own debug data
   puts it first.) */
f32 flArcTan(f32 x);

/* Scales matrix m (its 3x3 part: turn and size) by scale's x, y and z, one along each axis. Runs when an effect's part
   is placed (Effect_BuildPartMatrix).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void flmatScaleVector33(f32 *m, const f32 *scale) {
    f32 scaleMtx[16];

    flmatMakeScale33(scaleMtx, scale[0], scale[1], scale[2]);
    flmatMul33_2(m, scaleMtx);
}

/* Copies a three-number vector (x, y, z) from lpsrc to lpdst.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173300
void flvecCopy(void *lpdst, const void *lpsrc) {
    f32 *dst = lpdst;
    const f32 *src = lpsrc;
    *(Vec3f *)dst = *(const Vec3f *)src;
}

/* Turns angle (0x10000 to a full turn) into radians, from minus pi to pi (a half turn either way). Runs wherever a
   stored angle is used in the maths, such as building a thing's turn (Actor_BuildRotationFromTurns).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 flConvertStoR(u32 angle) {
    /* To degrees first: 360 / 0x10000 degrees per step. */
    f32 rad = 0.0054931640625f * angle; /* 360 / 0x10000: degrees */

    rad = gPi * rad / 180.0f;
    /* Past a half turn: count it the other way (less one full turn). */
    if (!(rad <= gPi)) {
        rad += gMinusTwoPi;
    }
    return rad;
}

/* flAbs: fl stands for Capcom's low-level library.
   Answers x without its sign (the absolute value).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173540
f32 flAbs(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

/* flAbsSqrt: fl stands for Capcom's low-level library.
   Answers the square root of x without its sign.
   Name: from Auto Modellista's symbols (another Capcom game with the same code).
   Games: Both games.
   Versions: Japanese. */
f32 flAbsSqrt(f32 x) {
    return flSqrt(flAbs(x));
}

/* Answers the angle, in radians, whose cosine is x (acosf).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00173560
f32 flArcCos(f32 x) {
    return acosf(x);
}

/* Answers the angle, in radians, whose sine is x, worked out as the arc tangent of x / sqrt(1 - x squared).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173570
f32 flArcSin(f32 x) {
    return flArcTan(x / flSqrt(1.0f + -x * x));
}

/* Answers the angle, in radians, whose tangent (slope) is x (atanf).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001735D0
f32 flArcTan(f32 x) {
    return atanf(x);
}

/* Answers the angle, in radians, of the direction (x, y): the arc tangent of y / x, in the right quarter of the circle
   by the signs of both (atan2f).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 flArcTan2(f32 y, f32 x) {
    return atan2f(y, x);
}

/* flSin: fl stands for Capcom's low-level library.
   Answers the sine of x (radians), worked out on VU0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 flSin(f32 x) {
    return func_0018EDB0(x);
}

/* flCos: fl stands for Capcom's low-level library.
   Answers the cosine of x (radians), worked out on VU0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 flCos(f32 x) {
    return func_0018EED0(x);
}

/* flFloor: fl stands for Capcom's low-level library.
   Answers x rounded down to a whole number (floorf).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00173660
f32 flFloor(f32 x) {
    return floorf(x);
}

/* flFraction: fl stands for Capcom's low-level library.
   Answers the part of x after the point (for 2.75, 0.75), with x's sign (modff).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 flFraction(f32 x) {
    f32 whole;

    return modff(x, &whole);
}

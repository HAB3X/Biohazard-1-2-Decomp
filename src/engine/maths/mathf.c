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

/* Copies a three-number vector (x, y, z) from the second place (lpsrc, "long pointer to the source" in Capcom's
   naming) to the first (lpdst, the destination).
   The game uses it in the hit tests (a sphere touching a capsule, a character hanging from a ledge) and to move a
   point along a direction (Vec3_AddScaledDirection).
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
   The game uses it all over: how steep a floor is, how far an enemy's aim is off, how high to aim.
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
   Only sqrt_abs calls it; the game uses that for lengths, such as the distance across the floor in
   get_pitch_between_points.
   Name: from Auto Modellista's symbols (another Capcom game with the same code).
   Games: Both games.
   Versions: Japanese. */
f32 flAbsSqrt(f32 x) {
    return flSqrt(flAbs(x));
}

/* Answers the angle, in radians, whose cosine is x, through the C library's arc cosine (acosf). (Radians measure
   angles: half a turn is pi, about 3.14.)
   The game uses it to tilt creatures to the slope of the floor (the dog, the giant spider, the Gamma Hunter) and in a
   point-in-triangle test.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00173560
f32 flArcCos(f32 x) {
    return acosf(x);
}

/* Answers the angle, in radians, whose sine is x, worked out as the arc tangent of x / sqrt(1 - x squared).
   The game uses it when wall and ceiling crawlers (Lickers, giant bees, giant spiders, scissortails) follow a
   surface round an edge.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173570
f32 flArcSin(f32 x) {
    return flArcTan(x / flSqrt(1.0f + -x * x));
}

/* Answers the angle, in radians, whose tangent (slope) is x, through the C library's arc tangent (atanf).
   The game uses it to turn the camera's zoom into a field of view (Camera_FovFromZoom), and flArcSin uses it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001735D0
f32 flArcTan(f32 x) {
    return atanf(x);
}

/* Answers the angle, in radians, of the direction (x, y): the arc tangent of y / x, in the right quarter of the circle
   by the signs of both, through the C library's atan2f.
   The game uses it for every heading and pitch from one point to another (geom.c), and for floor slopes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 flArcTan2(f32 y, f32 x) {
    return atan2f(y, x);
}

/* flSin: fl stands for Capcom's low-level library.
   Answers the sine of x (radians), worked out on VU0 by the fast sine (func_0018EDB0, in fast_sincos_f1.s and _f2.s).
   The game uses it wherever something moves along its heading, and for glows and swaying menu pictures.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 flSin(f32 x) {
    return func_0018EDB0(x);
}

/* flCos: fl stands for Capcom's low-level library.
   Answers the cosine of x (radians), worked out on VU0 by the fast cosine (func_0018EED0, in fast_sincos_f1.s and
   _f2.s).
   The game uses it wherever something moves along its heading, and for how bright a light falls on a surface.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 flCos(f32 x) {
    return func_0018EED0(x);
}

/* flFloor: fl stands for Capcom's low-level library.
   Answers x rounded down to a whole number, through the C library's floorf.
   The game uses it once, to work out a placed sound's volume and left-right balance (compute_placed_sound_volume_pan).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00173660
f32 flFloor(f32 x) {
    return floorf(x);
}

/* flFraction: fl stands for Capcom's low-level library.
   Answers the part of x after the point (for 2.75, 0.75), with x's sign, through the C library's modff.
   The game uses it for scrolling textures, the room camera's paths and File 2's score sums.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 flFraction(f32 x) {
    f32 whole;

    return modff(x, &whole);
}

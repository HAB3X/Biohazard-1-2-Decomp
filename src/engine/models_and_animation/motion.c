/* BOTH GAMES | engine > models and animation > motion.c */
/* Motion curves (Capcom's "fcurves"): how one value of a character's movement, such as a joint's turn, changes over
   time, as a list of keys (a value at a time; between keys the value is smoothed). chunk.c loads them from a motion
   file. Here: where the curve data starts, the smoothing between two keys, and a curve's first and last key times.

   A curve's kind gives its key layout: kinds 0x1N keep times as 2-byte whole numbers, kinds 0x2N as floats (numbers
   with a point). 0x10 and 0x20 hold one value and no times. 0x11 {u16, s16 time}, 0x12 {u16, s16 time, u16, u16}, 0x13
   {u32, u16, s16 time, u16, u16}, 0x21 {f32, f32 time}, 0x22 {f32, f32 time, f32, f32}, 0x23 {u32, f32, f32 time, f32,
   f32}.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "motion_decls.h"

typedef struct {
    u8 kind;
    u8 interp;
    u16 n;
    u32 keys;           /* offset from gFcvBaseAddress */
} MotionTrack;

f32 plGetFcurveEndTime(MotionTrack *t);

/* plFCVSetBaseAddress: pl stands for Capcom's shared library, FCV for animation curve.
   Sets where the loaded curve data starts (gFcvBaseAddress); each curve keeps its keys as an offset from it. Runs when
   a motion file's set of motions is made (plCreateMotionSetFromAAN).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00192E30
void plFCVSetBaseAddress(u32 base) {
    gFcvBaseAddress = base;
}

/* Answers the value at time t on the smooth curve from key (t0, p0), leaving with slope m0, to key (t1, p1), arriving
   with slope m1 (Hermite smoothing: the curve meets both keys and their slopes). The game also uses it to ease angles
   and moves (Angle_Ease, Char_StepToDoorSpot).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00192E40
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1) {
    f32 x = t - t0;
    f32 inv = 1.0f / (t1 - t0);
    f32 inv2 = inv * inv;
    f32 x2 = x * x;
    f32 b = x2 * inv;
    f32 c = inv2 * (x2 * x);
    f32 e = 2.0f * c * inv;
    f32 a = 3.0f * x2 * inv2;

    return p0 * (1.0f + (e - a)) + p1 * (-e + a) + m0 * (x + (c - b - b)) + m1 * (c - b);
}

/* Answers the time of curve t's first key, read where its kind keeps it; 0 for a curve with one value. Runs when a
   motion's start time is asked (plAANGetMotionStartTime).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00192EC0
f32 plGetFcurveStartTime(MotionTrack *t) {
    u8 *k = (u8 *)(t->keys + gFcvBaseAddress);
    f32 f;

    switch (t->kind) {
    case 0x20:
        f = 0.0f;
        break;
    case 0x21:
        f = *(f32 *)(k + 4);
        break;
    case 0x22:
        f = *(f32 *)(k + 4);
        break;
    case 0x23:
        f = *(f32 *)(k + 8);
        break;
    case 0x10:
        f = 0.0f;
        break;
    case 0x11:
        f = *(s16 *)(k + 2);
        break;
    case 0x12:
        f = *(s16 *)(k + 2);
        break;
    case 0x13:
        f = *(s16 *)(k + 6);
        break;
    }
    return f;
}

/* Answers curve t's end time, the time of its last key (plGetFcurveEndTime). Runs when a motion's end time is asked
   (plAANGetMotionEndTime).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00192FA0
f32 plGetFcurveTime(MotionTrack *t) {
    return plGetFcurveEndTime(t);
}

/* Answers the time of curve t's last key: n keys on from the start, by the kind's key size (4 to 20 bytes); 0 for a
   curve with one value. Called by plGetFcurveTime, when the game asks how long a motion's curve runs.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00192FB0
f32 plGetFcurveEndTime(MotionTrack *t) {
    u8 *k = (u8 *)(t->keys + gFcvBaseAddress);
    f32 f;

    switch (t->kind) {
    case 0x20:
        f = 0.0f;
        break;
    case 0x21:
        f = *(f32 *)(k + t->n * 8 - 4);
        break;
    case 0x22:
        f = *(f32 *)(k + t->n * 16 - 0xC);
        break;
    case 0x23:
        f = *(f32 *)(k + t->n * 20 - 0xC);
        break;
    case 0x10:
        f = 0.0f;
        break;
    case 0x11:
        f = *(s16 *)(k + t->n * 4 - 2);
        break;
    case 0x12:
        f = *(s16 *)(k + t->n * 8 - 6);
        break;
    case 0x13:
        f = *(s16 *)(k + t->n * 12 - 6);
        break;
    }
    return f;
}

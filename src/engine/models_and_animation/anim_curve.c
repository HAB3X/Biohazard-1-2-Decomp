/* BOTH GAMES | engine > models and animation > anim_curve.c */
/* Motion curves (how a value of a character's movement, such as a joint's turn, changes between two keys: a value at a
   time): the value between two keys, on a straight line or on a smooth (Hermite) curve. Hand-written VU0 code (VU0 is
   the PlayStation 2's small maths processor beside the main one); motion.c has the same Hermite curve in C.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/anim_curve.c. The defines below give the donor's
   names to symbols the game's lists name otherwise.

   Games: Both games.
   Versions: Japanese. */
#define Anim_CubicKeys flFCVFcurveInterpolateHermite
#define Anim_LerpKeys flFCVFcurveInterpolateLinear

#include "capcom/common_9.h"
#include "capcom/objhead.h"
#include "capcom/anim_curve.h"
#pragma optimization_level 4

/* clang-format off */
/* Answers the value at time on the straight line through key (prevTime, prevValue) and key (nextTime, nextValue).
   Runs when a motion curve's value is worked out between two keys (keyframe.c).
   Name: from Monster Hunter 2's decomp (the game's symbol is flFCVFcurveInterpolateLinear).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EC170
// src: MH1 0x001710E0
asm f32 Anim_LerpKeys(f32 time, f32 prevValue, f32 prevTime, f32 nextValue, f32 nextTime) {
    .set noreorder
    mfc1 t0, f12
    nop
    qmtc2.ni t0, vf3
    mfc1 t0, f14
    nop
    qmtc2.ni t0, vf4
    mfc1 t0, f16
    nop
    qmtc2.ni t0, vf5
    mfc1 t0, f13
    nop
    qmtc2.ni t0, vf6
    mfc1 t0, f15
    nop
    qmtc2.ni t0, vf7
    vsub.x vf8, vf5, vf4
    vdiv Q, vf0w, vf8x
    vsub.x vf9, vf7, vf6
    vmul.x vf10, vf5, vf6
    vmul.x vf11, vf4, vf7
    vsub.x vf10, vf10, vf11
    vwaitq
    vmulq.x vf9, vf9, Q
    vmulq.x vf10, vf10, Q
    vmul.x vf4, vf9, vf3
    vadd.x vf4, vf4, vf10
    qmfc2.ni t0, vf4
    mtc1 t0, f0
    jr ra
    nop
}

/* Answers the value at time on the smooth curve between two keys: their values and times, the slope the first key
   leaves with and the slope the second arrives with (Hermite smoothing: the curve meets both keys and their slopes).
   Runs when a motion curve's value is worked out between two keys (keyframe.c).
   Name: from Monster Hunter 2's decomp (the game's symbol is flFCVFcurveInterpolateHermite).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EC1F0
// src: MH1 0x00171160
asm f32 Anim_CubicKeys(f32 time, f32 prevValue, f32 prevTime, f32 prevOutSlope, f32 nextValue, f32 nextTime,
                       f32 nextInSlope) {
    .set noreorder
    mfc1 t0, f12
    nop
    qmtc2.ni t0, vf3
    mfc1 t0, f14
    nop
    qmtc2.ni t0, vf4
    mfc1 t0, f17
    nop
    qmtc2.ni t0, vf5
    mfc1 t0, f13
    nop
    qmtc2.ni t0, vf6
    mfc1 t0, f16
    nop
    qmtc2.ni t0, vf7
    mfc1 t0, f15
    nop
    qmtc2.ni t0, vf8
    mfc1 t0, f18
    nop
    qmtc2.ni t0, vf2
    vsub.x vf9, vf3, vf4
    vsub.x vf10, vf5, vf4
    vdiv Q, vf0w, vf10x
    vwaitq
    vaddq.x vf10, vf0, Q
    vmul.x vf11, vf10, vf10
    vmul.x vf12, vf9, vf9
    vmul.x vf13, vf12, vf10
    vmul.x vf14, vf12, vf9
    vmul.x vf14, vf14, vf11
    vaddw.x vf1, vf0, vf0w
    vadd.x vf1, vf1, vf1
    vmul.x vf15, vf1, vf14
    vmul.x vf15, vf15, vf10
    vaddw.x vf1, vf1, vf0w
    vmul.x vf16, vf1, vf12
    vmul.x vf16, vf16, vf11
    vsub.x vf17, vf15, vf16
    vaddw.x vf17, vf17, vf0w
    vmul.x vf17, vf6, vf17
    vsub.x vf18, vf16, vf15
    vmul.x vf18, vf7, vf18
    vadd.x vf17, vf17, vf18
    vsub.x vf18, vf14, vf13
    vsub.x vf18, vf18, vf13
    vadd.x vf18, vf18, vf9
    vmul.x vf18, vf8, vf18
    vadd.x vf17, vf17, vf18
    vsub.x vf18, vf14, vf13
    vmul.x vf18, vf2, vf18
    vadd.x vf17, vf17, vf18
    qmfc2.ni t0, vf17
    mtc1 t0, f0
    jr ra
    nop
}
/* clang-format on */

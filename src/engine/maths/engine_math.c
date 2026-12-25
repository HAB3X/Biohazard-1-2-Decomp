/* BOTH GAMES | engine > maths > engine_math.c */
/* Capcom's fl maths library, the part that runs on the PS2's vector unit VU0 (a small maths processor, see
   docs/GLOSSARY.md): sine and cosine, matrices and vectors. Every model, camera and effect goes through these. A vector
   is three numbers: a place or a direction (x left-right, y up-down, z front-back). A matrix is 16 numbers in four rows
   of four that say how to turn, size and move a thing: rows 0 to 2 are the turn and size (the "3x3 part"), row 3 is the
   move (the translation). A point p goes through it as p.x * row 0 + p.y * row 1 + p.z * row 2 + row 3, so m1 * m2
   turns by m1 first, then by m2. Names ending in 33 touch only the 3x3 part and leave the move alone; flmatRot... names
   turn a matrix further, flmatSet... names start it from no turn. Angles are in radians (a full turn is 2 pi).

   Start with RotateX, RotateY and RotateZ: each turns a matrix about one axis, and every flmatRot and flmatSet function
   is a row of them. The names are Capcom's, from Monster Hunter's symbols (its files flvu02.c to flvu07.c, flm05.c,
   flvec01.c and flmat08.c); the ones marked as guesses in the symbol list follow their pattern. Most bodies are VU0
   instructions, which C cannot write: some are asm functions (written in the processor's own instructions), the rest C
   with an asm block. The code was first written for Monster Hunter 2's decomp (mh2-decomp, CC0):
   src/sub_main/engine_math.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/syswork.h"
#include "capcom/model_2.h"
#include "capcom/engine_math.h"
#include "capcom/gs_regs.h"
#include "capcom/libm.h"
#include "actor_step.h"
#include "engine_math_decls.h"
#pragma optimization_level 4

/* flPS2SinCosFast: flPS2 stands for Capcom's PS2 hardware code. Works out the sine and cosine of angle x, in radians (a
   full turn is about 6.28). Sine and cosine are the two numbers that turn an angle into a direction: for a turn of x
   from straight ahead, the cosine is how far forward and the sine how far to the side, each -1 to 1. out[0] gets the
   sine, out[1] the cosine; out[2] and out[3] become 0. It uses a short sum of powers of x (x, x times x times x, and so
   on, each with its own fixed factor) on VU0 (the vector unit: the console's maths helper that works on four numbers at
   once), which is fast. Every turn the game makes of a model, the camera or a direction goes through it (the rotations
   below, and flSinCos). An angle outside -pi to pi is first brought into that range. The C below is for reading and
   ports; the game uses the hand-written VU0 copies after it. It sits before its callers so the compiler knows which
   registers a call to it leaves alone.
   Name: from Monster Hunter 1's symbols.

   match: the game's copy is hand-written machine instructions for VU0 (the vector unit: the console's maths helper that
   works on four numbers at once); the C copy says the same for reading and for ports.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* the same in C, for reading and ports; the original is hand-written VU0 */
static void flPS2SinCosFast(f32 *out, f32 x) {
    f32 x2, x4, p;
    s32 neg;

    /* Bring the angle into -pi to pi. */
    if (x <= -3.1415927f || !(x < 3.1415927f)) {
        s32 n = (s32)(x * 0.31830987f) + (0.0f < x);
        x -= (f32)(n & ~1) * 3.1415927f;
    }
    /* Turn the angle into its distance from a quarter turn, so the sum below gives the cosine. */
    neg = x < 0.0f;
    if (neg) {
        x = 1.5707964f + x;
    } else {
        x = 1.5707964f - x;
    }
    /* The sum of powers: the cosine of the angle. */
    x2 = x * x;
    x4 = x2 * x2;
    p = x + x2 * (-0.16666651f * x) + x4 * (0.0083339f * x) + x2 * x4 * (-0.00019807f * x)
            + x4 * x4 * (0.0000026017f * x);
    out[2] = 0.0f;
    out[3] = 0.0f;
    out[1] = p;
    /* The sine from the cosine (sine squared plus cosine squared is 1), with the angle's sign. */
    p = sqrtf(1.0f - p * p);
    out[0] = neg ? -p : p;
}
#else
/* The game's own hand-written VU0 copies: File 2's first (it ends by jumping into flPS2SinCosFastTail, its second
   half), then File 1's. The C version above says what they do.
   match: the hand-written VU0 routine itself. */
#ifdef VERSION_F2   /* File 2's symbol list starts a second piece at L_poly; the routine runs on into it */
static asm void flPS2SinCosFast(f32 *out, f32 x) {
    .set noreorder
    /* Is the angle below -pi (minus half a turn) or not below pi (half a turn)? Then wrap it first; else go straight to
       the fold. */
    lwc1 $f0, gSinCosMinusPi
    c.le.s $f12, $f0
    bc1t L_wrap
    nop
    lwc1 $f0, gSinCosPi
    c.lt.s $f12, $f0
    bc1t L_fold
    nop
/* Wrap: count the half turns in the angle (angle times 1/pi), round that to an even number and take that many half
   turns off, so the angle lands in -pi to pi. */
L_wrap:
    la $v1, gSinCosFold
    mfc1 $t0, $f12
    lqc2 vf6, 0x0($v1)
    qmtc2.ni $t0, vf4
    slt $t0, $zero, $t0
    ctc2.ni $t0, vi2
    vmulx.x vf7, vf4, vf6x
    vftoi0.x vf7, vf7
    vmtir vi1, vf7x
    viaddi vi3, vi0, -0x2
    viadd vi1, vi1, vi2
    viand vi1, vi1, vi3
    vmfir.x vf7, vi1
    vitof0.x vf7, vf7
    vmuly.x vf7, vf7, vf6y
    vsub.x vf7, vf4, vf7
    qmfc2.ni $t0, vf7
    mtc1 $t0, $f12
/* Fold: turn the angle into its distance from a quarter turn (pi/2, the number 0x3FC90FDB), noting in a3 whether it was
   below 0 (1) or not (0). */
L_fold:
    la $a1, gSinCosSeries
    mtc1 $zero, $f0
    nop
    c.lt.s $f12, $f0
    li $v1, 0x3FC90FDB
    bc1f L_sub
    mtc1 $v1, $f0
    vnop
    add.s $f12, $f0, $f12
    j flPS2SinCosFastTail
    addi $a3, $zero, 0x1
    vnop
L_sub:
    sub.s $f12, $f0, $f12
    addu $a3, $zero, $zero
}

/* The second half of File 2's flPS2SinCosFast: the sum of powers and the sine. Only flPS2SinCosFast jumps into it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
asm void flPS2SinCosFastTail(void) {
    .set noreorder
    /* The sum of powers: with x the folded angle, x - x^3/6 + x^5/120 - ... (the four numbers from gSinCosSeries) gives
       the cosine. The two unused slots (z, w) of the answer become 0. */
    mfc1 $t0, $f12
    nop
    qmtc2.ni $t0, vf6
    vmulx.x vf7, vf6, vf6x
    lqc2 vf5, 0x0($a1)
    vmulx.xyzw vf5, vf5, vf6x
    vmulaw.x ACC, vf6, vf0w
    vmulx.x vf8, vf7, vf7x
    vsub.zw vf6, vf0, vf0
    vmulx.x vf9, vf7, vf8x
    vmulx.x vf10, vf8, vf8x
    vmaddaw.x ACC, vf7, vf5w
    vmaddaz.x ACC, vf8, vf5z
    vmadday.x ACC, vf9, vf5y
    vmaddx.x vf6, vf10, vf5x
    /* The sine from the cosine: the square root of 1 minus the cosine squared. */
    vmul.x vf7, vf6, vf6
    vaddx.y vf6, vf0, vf6x
    vsubx.w vf7, vf0, vf7x
    vsqrt Q, vf7w
    bnez $a3, L_negative
    vwaitq
    vnop
    b L_store
    vaddq.x vf6, vf0, Q
    vnop
/* A negative angle gets a negative sine; then the four answers are stored in out. */
L_negative:
    vsubq.x vf6, vf0, Q
L_store:
    jr $ra
    sqc2 vf6, 0x0($a0)
}
#else
static asm void flPS2SinCosFast(f32 *out, f32 x) {
    .set noreorder
    /* Is the angle below -pi (minus half a turn) or not below pi (half a turn)? Then wrap it first; else go straight to
       the fold. */
    lwc1 $f0, gSinCosMinusPi
    c.le.s $f12, $f0
    bc1t L_wrap
    nop
    lwc1 $f0, gSinCosPi
    c.lt.s $f12, $f0
    bc1t L_fold
    nop
/* Wrap: count the half turns in the angle (angle times 1/pi), round that to an even number and take that many half
   turns off, so the angle lands in -pi to pi. */
L_wrap:
    la $v1, gSinCosFold
    mfc1 $t0, $f12
    lqc2 vf6, 0x0($v1)
    qmtc2.ni $t0, vf4
    slt $t0, $zero, $t0
    ctc2.ni $t0, vi2
    vmulx.x vf7, vf4, vf6x
    vftoi0.x vf7, vf7
    vmtir vi1, vf7x
    viaddi vi3, vi0, -0x2
    viadd vi1, vi1, vi2
    viand vi1, vi1, vi3
    vmfir.x vf7, vi1
    vitof0.x vf7, vf7
    vmuly.x vf7, vf7, vf6y
    vsub.x vf7, vf4, vf7
    qmfc2.ni $t0, vf7
    mtc1 $t0, $f12
/* Fold: turn the angle into its distance from a quarter turn (pi/2, the number 0x3FC90FDB), noting in a3 whether it was
   below 0 (1) or not (0). */
L_fold:
    la $a1, gSinCosSeries
    mtc1 $zero, $f0
    nop
    c.lt.s $f12, $f0
    li $v1, 0x3FC90FDB
    bc1f L_sub
    mtc1 $v1, $f0
    vnop
    add.s $f12, $f0, $f12
    j L_poly
    addi $a3, $zero, 0x1
    vnop
L_sub:
    sub.s $f12, $f0, $f12
    addu $a3, $zero, $zero
/* The sum of powers: with x the folded angle, x - x^3/6 + x^5/120 - ... (the four numbers from gSinCosSeries) gives the
   cosine. The two unused slots (z, w) of the answer become 0. */
L_poly:
    mfc1 $t0, $f12
    nop
    qmtc2.ni $t0, vf6
    vmulx.x vf7, vf6, vf6x
    lqc2 vf5, 0x0($a1)
    vmulx.xyzw vf5, vf5, vf6x
    vmulaw.x ACC, vf6, vf0w
    vmulx.x vf8, vf7, vf7x
    vsub.zw vf6, vf0, vf0
    vmulx.x vf9, vf7, vf8x
    vmulx.x vf10, vf8, vf8x
    vmaddaw.x ACC, vf7, vf5w
    vmaddaz.x ACC, vf8, vf5z
    vmadday.x ACC, vf9, vf5y
    vmaddx.x vf6, vf10, vf5x
    /* The sine from the cosine: the square root of 1 minus the cosine squared. */
    vmul.x vf7, vf6, vf6
    vaddx.y vf6, vf0, vf6x
    vsubx.w vf7, vf0, vf7x
    vsqrt Q, vf7w
    bnez $a3, L_negative
    vwaitq
    vnop
    b L_store
    vaddq.x vf6, vf0, Q
    vnop
/* A negative angle gets a negative sine; then the four answers are stored in out. */
L_negative:
    vsubq.x vf6, vf0, Q
L_store:
    jr $ra
    sqc2 vf6, 0x0($a0)
}
#endif
#endif

/* flSinCos: fl stands for Capcom's low-level library. Gives the sine (s) and cosine (c) of angle x, through the fast
   routine above (flPS2SinCosFast). The game uses it to turn directions (flvecRotX/Y/Z) and to set up the camera's lens
   (flmatMakeProjection).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00173620
void flSinCos(f32 *s, f32 *c, f32 x) {
    f32 sinCos[4];

    flPS2SinCosFast(sinCos, x);
    *s = sinCos[0];
    *c = sinCos[1];
}

/* clang-format off */
/* Sets matrix m to the identity: the matrix that changes nothing (no turn, size 1, no move). A matrix is a 4 by 4 table
   of numbers that holds a turn, a size and a move together; putting a point through it turns, sizes and moves it in one
   go. The game starts most matrices this way (166 places: effects, models, bones) before turning and moving them.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ECDD0
// src: MH1 0x00171CE0
asm void flmatInit(void *lpmat) {
    .set noreorder
    la v1, flPS2INITMATRIX
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf7, 0x30(v1)
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* flmatInit33: flmat stands for matrix maths. Sets m's 3x3 part to the identity (no turn, size 1) and keeps its move.
   The 3x3 part is the first three numbers of the first three rows, which hold the turn and size; the fourth row holds
   the move. The angle setters below (flmatSetXYZ33 and the rest) start from it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ECE00
// src: MH1 0x00171D10
asm void flmatInit33(void *lpmat) {
    .set noreorder
    la v1, flPS2INITMATRIX
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf8, 0x0(a0)
    lqc2 vf9, 0x10(a0)
    lqc2 vf10, 0x20(a0)
    vadd.xyz vf8, vf0, vf4
    vadd.xyz vf9, vf0, vf5
    vadd.xyz vf10, vf0, vf6
    sqc2 vf8, 0x0(a0)
    sqc2 vf9, 0x10(a0)
    jr ra
    sqc2 vf10, 0x20(a0)
}

/* Sets m to a matrix that only sizes things: x, y and z times their scale, no turn, no move. Used when a model or a
   character's motion step is sized (compute_node_matrix_at_time, Actor_MoveByMotionStep and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ECE40
// src: MH1 0x00171D50
asm void flmatMakeScale(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z) {
    .set noreorder
    la v1, flPS2INITMATRIX
    mfc1 a2, f12
    mfc1 a3, f13
    mfc1 t0, f14
    lqc2 vf4, 0x0(v1)
    qmtc2.ni a2, vf8
    qmtc2.ni a3, vf9
    qmtc2.ni t0, vf10
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf7, 0x30(v1)
    vaddx.x vf4, vf0, vf8x
    vaddx.y vf5, vf0, vf9x
    vaddx.z vf6, vf0, vf10x
    sqc2 vf7, 0x30(a0)
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}

/* flmatMakeScale33: flmat stands for matrix maths. Sets m's 3x3 part (the turn and size numbers) to a sizing by x, y
   and z (no turn) and keeps its move. Used by flmatScaleVector33 and flmatScaleFactor33.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ECE90
// src: MH1 0x00171DA0
asm void flmatMakeScale33(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z) {
    .set noreorder
    la v1, flPS2INITMATRIX
    mfc1 a2, f12
    mfc1 a3, f13
    mfc1 t0, f14
    lqc2 vf4, 0x0(v1)
    qmtc2.ni a2, vf20
    qmtc2.ni a3, vf21
    qmtc2.ni t0, vf22
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf8, 0x0(a0)
    lqc2 vf9, 0x10(a0)
    lqc2 vf10, 0x20(a0)
    vaddx.x vf4, vf0, vf20x
    vaddx.y vf5, vf0, vf21x
    vaddx.z vf6, vf0, vf22x
    vaddx.w vf4, vf8, vf0x
    vaddx.w vf5, vf9, vf0x
    vaddx.w vf6, vf10, vf0x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}

/* Sets m to a matrix that only moves things, by x, y and z. The drawing code uses it to place models, effects and the
   shine on shiny parts (Model_DrawParts, Effect_Draw and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ECEF0
// src: MH1 0x00171E00
asm void flmatMakeTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z) {
    .set noreorder
    la v1, flPS2INITMATRIX
    mfc1 a2, f12
    mfc1 a3, f13
    mfc1 t0, f14
    lqc2 vf7, 0x30(v1)
    qmtc2.ni a2, vf20
    qmtc2.ni a3, vf21
    qmtc2.ni t0, vf22
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    vaddx.x vf7, vf0, vf20x
    vaddx.y vf7, vf0, vf21x
    vaddx.z vf7, vf0, vf22x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* clang-format on */

/* clang-format off */
/* Turns matrix m further by angle (in radians) about the x axis, the left-right line, so a nod up or down: m's 3x3 part
   (the turn and size numbers) becomes m times the turn. The turn's rows are (1, 0, 0), (0, cos, sin), (0, -sin, cos),
   with cos and sin the angle's cosine and sine (flPS2SinCosFast). Every rotation below is built from these three.
   Name: worked out from what it does.

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
static inline void RotateX(f32 *m, f32 angle) {
    f32 sinCos[4];
    f32 s;
    f32 c;

    flPS2SinCosFast(sinCos, angle);
    s = sinCos[0];
    c = sinCos[1];
    asm {
        .set noreorder
        /* Hand the sine and cosine to the vector unit (VU0, the console's maths helper chip that works on four numbers
           at once) and load m's first two rows. */
        mfc1 a2, s
        mfc1 a3, c
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        qmtc2.ni a2, vf20
        qmtc2.ni a3, vf21
        /* Build the turn's three rows: (1, 0, 0), (0, cos, sin), (0, -sin, cos). */
        vadd.yz vf10, vf0, vf0
        vaddw.x vf10, vf0, vf0w
        vadd.x vf11, vf0, vf0
        vaddx.y vf11, vf0, vf21x
        vaddx.z vf11, vf0, vf20x
        vadd.x vf12, vf0, vf0
        vsubx.y vf12, vf0, vf20x
        vaddx.z vf12, vf0, vf21x
        lqc2 vf6, 0x20(m)
        /* Each of m's three rows times the turn. */
        vmulax.xyz ACC, vf10, vf4x
        vmadday.xyz ACC, vf11, vf4y
        vmaddz.xyz vf4, vf12, vf4z
        vmulax.xyz ACC, vf10, vf5x
        vmadday.xyz ACC, vf11, vf5y
        vmaddz.xyz vf5, vf12, vf5z
        vmulax.xyz ACC, vf10, vf6x
        vmadday.xyz ACC, vf11, vf6y
        vmaddz.xyz vf6, vf12, vf6z
        /* Store the three new rows back in m. */
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
    }
}

/* Turns matrix m further by angle about the y axis (a turn left or right): m's 3x3 part becomes m times the turn.
   Name: worked out from what it does.

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
static inline void RotateY(f32 *m, f32 angle) {
    f32 sinCos[4];
    f32 s;
    f32 c;

    flPS2SinCosFast(sinCos, angle);
    s = sinCos[0];
    c = sinCos[1];
    asm {
        .set noreorder
        /* Hand the sine and cosine to the vector unit and load m's first two rows. */
        mfc1 a2, s
        mfc1 a3, c
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        qmtc2.ni a2, vf20
        qmtc2.ni a3, vf21
        /* Build the turn's three rows (the turn about y: cos and sin in the x and z places). */
        vadd.xz vf11, vf0, vf0
        vaddw.y vf11, vf0, vf0w
        vadd.y vf10, vf0, vf0
        vaddx.x vf10, vf0, vf21x
        vsubx.z vf10, vf0, vf20x
        vadd.y vf12, vf0, vf0
        vaddx.x vf12, vf0, vf20x
        vaddx.z vf12, vf0, vf21x
        lqc2 vf6, 0x20(m)
        /* Each of m's three rows times the turn. */
        vmulax.xyz ACC, vf10, vf4x
        vmadday.xyz ACC, vf11, vf4y
        vmaddz.xyz vf4, vf12, vf4z
        vmulax.xyz ACC, vf10, vf5x
        vmadday.xyz ACC, vf11, vf5y
        vmaddz.xyz vf5, vf12, vf5z
        vmulax.xyz ACC, vf10, vf6x
        vmadday.xyz ACC, vf11, vf6y
        vmaddz.xyz vf6, vf12, vf6z
        /* Store the three new rows back in m. */
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
    }
}

/* Turns matrix m further by angle about the z axis (a roll): m's 3x3 part becomes m times the turn.
   Name: worked out from what it does.

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
static inline void RotateZ(f32 *m, f32 angle) {
    f32 sinCos[4];
    f32 s;
    f32 c;

    flPS2SinCosFast(sinCos, angle);
    s = sinCos[0];
    c = sinCos[1];
    asm {
        .set noreorder
        /* Hand the sine and cosine to the vector unit and load m's first two rows. */
        mfc1 a2, s
        mfc1 a3, c
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        qmtc2.ni a2, vf20
        qmtc2.ni a3, vf21
        /* Build the turn's three rows (the turn about z: cos and sin in the x and y places). */
        vadd.z vf10, vf0, vf0
        vaddx.y vf10, vf0, vf20x
        vaddx.x vf10, vf0, vf21x
        vadd.z vf11, vf0, vf0
        vsubx.x vf11, vf0, vf20x
        vaddx.y vf11, vf0, vf21x
        vmr32.xyz vf12, vf0
        lqc2 vf6, 0x20(m)
        /* Each of m's three rows times the turn. */
        vmulax.xyz ACC, vf10, vf4x
        vmadday.xyz ACC, vf11, vf4y
        vmaddz.xyz vf4, vf12, vf4z
        vmulax.xyz ACC, vf10, vf5x
        vmadday.xyz ACC, vf11, vf5y
        vmaddz.xyz vf5, vf12, vf5z
        vmulax.xyz ACC, vf10, vf6x
        vmadday.xyz ACC, vf11, vf6y
        vmaddz.xyz vf6, vf12, vf6z
        /* Store the three new rows back in m. */
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
    }
}

/* clang-format on */

/* Turns matrix m further by angle about the x axis (3x3 part only). Used to tip effects and items up or down, and for
   the eyes' movement (Face_UpdateEyes).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ECFF0
// src: MH1 0x00171F70
void flmatRotX33(void *lpmat, f32 angle) {
    RotateX(lpmat, angle);
}

/* Turns matrix m further by angle about the y axis, the up-down line (3x3 part only). Used to turn effects and doors'
   checks left or right (Effect_Draw, Coll_DoorLockAhead and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ED090
// src: MH1 0x00172010
void flmatRotY33(void *lpmat, f32 angle) {
    RotateY(lpmat, angle);
}

/* Turns matrix m further by angle about the z axis, the front-back line (3x3 part only). Used for the eyes
   (Face_UpdateEyes) and an enemy's bone tilt (Enemy_TiltBone).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ED130
// src: MH1 0x001720B0
void flmatRotZ33(void *lpmat, f32 angle) {
    RotateZ(lpmat, angle);
}

/* Sets m's turn to angle x about the x axis, then y about y, then z about z, from no turn. The move stays. The drawing
   code uses it to set a model's or effect's facing from its three angles (Model_DrawParts, Effect_Draw, Mtx_SetAngles).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ED1C0
// src: MH1 0x00172140
void flmatSetXYZ33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateX(lpmat, x);
    RotateY(lpmat, y);
    RotateZ(lpmat, z);
}

/* Sets m's turn to angle x about the x axis, then z about z, then y about y, from no turn. The move stays. Used once,
   for items lying in a room (ItemActor_Update).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void flmatSetXZY33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateX(lpmat, x);
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
}

/* Sets m's turn to angle y about the y axis, then x about x, then z about z, from no turn. The move stays. Used by the
   scene paths that move things during cut-scenes (SceneCurve_StepSlotMatrix, CurveTask_StepSlotMatrix).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void flmatSetYXZ33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateY(lpmat, y);
    RotateX(lpmat, x);
    RotateZ(lpmat, z);
}

/* Sets m's turn to angle z about the z axis, then y about y, then x about x, from no turn. The move stays. Used by
   build_zyx_rotation_matrix in the in-game drawing code.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ED390
// src: MH1 0x00172310
void flmatSetZYX33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
    RotateX(lpmat, x);
}

/* Turns m further: angle x about the x axis, then y about y, then z about z. Used for bones, held items and scripted
   moves (compute_node_matrix_at_time, Mtx_RotAngles and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ED560
// src: MH1 0x001724E0
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateX(lpmat, x);
    RotateY(lpmat, y);
    RotateZ(lpmat, z);
}

/* Turns m further: angle x about the x axis, then z about z, then y about y. Used once, for the item picture in the
   menus (setup_item_preview_model).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002ED6F0
void flmatRotXZY33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateX(lpmat, x);
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
}

/* Turns m further: angle z about the z axis, then y about y, then x about x. Used by Mtx_RotAnglesZYX in the in-game
   drawing code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void flmatRotZYX33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
    RotateX(lpmat, x);
}

/* Turns m further: angle z about the z axis, then x about x, then y about y. Used to turn a character from its three
   angles (Actor_BuildRotationFromTurns).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDA20
// src: MH1 0x00172670
void flmatRotZXY33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateZ(lpmat, z);
    RotateX(lpmat, x);
    RotateY(lpmat, y);
}

/* Makes the camera's view matrix: a camera at eye looking at target, with up as roughly "up". Drawing puts every point
   through it to see it from the camera.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDBC0
// src: MH1 0x00172810
void flmatMakeLookAt(void *lpmat, const void *posi, const void *lptarget, const void *lpup) {
    f32 *m = lpmat;
    f32 *eye = (f32 *)posi;
    f32 *target = (f32 *)lptarget;
    f32 *up = (f32 *)lpup;
    f32 side[3];
    f32 upAxis[3];
    f32 back[3];
    Vec3f upDir;

    /* The camera's back direction: from the target to the eye. */
    back[0] = eye[0] - target[0];
    back[1] = eye[1] - target[1];
    back[2] = eye[2] - target[2];
    upDir = *(Vec3f *)up;
    /* Make the directions one unit long; the side is at right angles to up and back, and the true up at right angles to
       back and side. */
    flvecNormalize(back);
    flvecNormalize(&upDir.x);
    flvecOuterProduct(side, &upDir.x, back);
    flvecNormalize(side);
    flvecOuterProduct(upAxis, back, side);
    /* The fourth column: 0, 0, 0, 1. */
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
    /* The three directions go in as columns. */
    m[0] = side[0];
    m[4] = side[1];
    m[8] = side[2];
    m[1] = upAxis[0];
    m[5] = upAxis[1];
    m[9] = upAxis[2];
    m[2] = back[0];
    m[6] = back[1];
    m[10] = back[2];
    /* The move: the eye's place along each direction, turned negative, so the eye ends up at 0. */
    m[12] = -flvecInnerProduct(eye, side);
    m[13] = -flvecInnerProduct(eye, upAxis);
    m[14] = -flvecInnerProduct(eye, back);
}

/* clang-format off */
/* flmatTranspose33: flmat stands for matrix maths. Swaps m's 3x3 part (the turn and size numbers) across its diagonal,
   the line of numbers from top left to bottom right: row 1 becomes column 1 and so on. For a pure turn this gives the
   turn back the other way. Used once, by Mat_InvertRigid.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDD20
// src: MH1 0x001729E0
asm void flmatTranspose33(void *lpmat) {
    .set noreorder
    /* Load m's three rows into the vector unit (VU0, the console's maths helper that works on four numbers at once). */
    lqc2 vf8, 0x0(a0)
    lqc2 vf9, 0x10(a0)
    lqc2 vf10, 0x20(a0)
    /* Build each new row from one column of the old: new row 1 is old column 1, and so on. The fourth number of each
       row stays as it was. */
    vaddx.x vf4, vf0, vf8x
    vaddy.x vf5, vf0, vf8y
    vaddz.x vf6, vf0, vf8z
    vaddx.y vf4, vf0, vf9x
    vaddy.y vf5, vf0, vf9y
    vaddz.y vf6, vf0, vf9z
    vaddx.z vf4, vf0, vf10x
    vaddy.z vf5, vf0, vf10y
    vaddz.z vf6, vf0, vf10z
    vaddx.w vf4, vf8, vf0x
    vaddx.w vf5, vf9, vf0x
    vaddx.w vf6, vf10, vf0x
    /* Store the three new rows back in m. */
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}

/* Multiplies two matrices: dst = lpsrc1 * lpsrc2, a matrix that does lpsrc1's change first, then lpsrc2's. The game
   uses it to put a bone inside its model, a model inside the room and the room inside the camera's view
   (Render_ApplyState, RoomItem_Draw, build_view_matrix and others).
   Name: from Monster Hunter 2's decomp.

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDD70
void flmatMul(void *lpdst, const void *lpsrc1, const void *lpsrc2) {
    asm {
        .set noreorder
        /* Load both matrices' four rows into the vector unit (VU0). */
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf7, 0x30(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1)
        lqc2 vf9, 0x10(lpsrc1)
        lqc2 vf10, 0x20(lpsrc1)
        lqc2 vf11, 0x30(lpsrc1)
        /* Each new row: the first matrix's row, number by number, times the second matrix's rows, added up. */
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf8, vf7, vf8w
        vmulax.xyzw ACC, vf4, vf9x
        vmadday.xyzw ACC, vf5, vf9y
        vmaddaz.xyzw ACC, vf6, vf9z
        vmaddw.xyzw vf9, vf7, vf9w
        vmulax.xyzw ACC, vf4, vf10x
        vmadday.xyzw ACC, vf5, vf10y
        vmaddaz.xyzw ACC, vf6, vf10z
        vmaddw.xyzw vf10, vf7, vf10w
        vmulax.xyzw ACC, vf4, vf11x
        vmadday.xyzw ACC, vf5, vf11y
        vmaddaz.xyzw ACC, vf6, vf11z
        vmaddw.xyzw vf11, vf7, vf11w
        /* Store the four new rows in dst. */
        sqc2 vf8, 0x0(lpdst)
        sqc2 vf9, 0x10(lpdst)
        sqc2 vf10, 0x20(lpdst)
        sqc2 vf11, 0x30(lpdst)
    }
}

/* flmatMul2: flmat stands for matrix maths. Multiplies m by other in place: m = m * other. Used when a character's
   motion step is turned into a move (Actor_MoveByMotionStep and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDDF0
// src: MH1 0x00172AB0
void flmatMul2(void *lpsrc1andres, const void *lpsrc2) {
    asm {
        .set noreorder
        /* Load both matrices' four rows into the vector unit (VU0). */
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf7, 0x30(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1andres)
        lqc2 vf9, 0x10(lpsrc1andres)
        lqc2 vf10, 0x20(lpsrc1andres)
        lqc2 vf11, 0x30(lpsrc1andres)
        /* Each new row: the first matrix's row, number by number, times the second matrix's rows, added up. */
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf8, vf7, vf8w
        vmulax.xyzw ACC, vf4, vf9x
        vmadday.xyzw ACC, vf5, vf9y
        vmaddaz.xyzw ACC, vf6, vf9z
        vmaddw.xyzw vf9, vf7, vf9w
        vmulax.xyzw ACC, vf4, vf10x
        vmadday.xyzw ACC, vf5, vf10y
        vmaddaz.xyzw ACC, vf6, vf10z
        vmaddw.xyzw vf10, vf7, vf10w
        vmulax.xyzw ACC, vf4, vf11x
        vmadday.xyzw ACC, vf5, vf11y
        vmaddaz.xyzw ACC, vf6, vf11z
        vmaddw.xyzw vf11, vf7, vf11w
        /* Store the four new rows back in the first matrix. */
        sqc2 vf8, 0x0(lpsrc1andres)
        sqc2 vf9, 0x10(lpsrc1andres)
        sqc2 vf10, 0x20(lpsrc1andres)
        sqc2 vf11, 0x30(lpsrc1andres)
    }
}

/* flmatMul33: flmat stands for matrix maths. Multiplies the 3x3 parts (the turn and size numbers) only: dst's 3x3 part
   = lpsrc1's times lpsrc2's; the rest of dst stays. Used for swinging doors and room items (task_swing_door_slot,
   RoomItem_DrawF2 and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDE70
// src: MH1 0x00172B30
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2) {
    asm {
        .set noreorder
        /* Load both matrices' first three rows (the turn and size part) into the vector unit (VU0). */
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1)
        lqc2 vf9, 0x10(lpsrc1)
        lqc2 vf10, 0x20(lpsrc1)
        lqc2 vf11, 0x0(lpdst)
        lqc2 vf12, 0x10(lpdst)
        lqc2 vf13, 0x20(lpdst)
        /* Each new row: the first matrix's row times the second matrix's rows, added up. */
        vmulax.xyz ACC, vf4, vf8x
        vmadday.xyz ACC, vf5, vf8y
        vmaddz.xyz vf11, vf6, vf8z
        vmulax.xyz ACC, vf4, vf9x
        vmadday.xyz ACC, vf5, vf9y
        vmaddz.xyz vf12, vf6, vf9z
        vmulax.xyz ACC, vf4, vf10x
        vmadday.xyz ACC, vf5, vf10y
        vmaddz.xyz vf13, vf6, vf10z
        /* Store the three new rows in dst. */
        sqc2 vf11, 0x0(lpdst)
        sqc2 vf12, 0x10(lpdst)
        sqc2 vf13, 0x20(lpdst)
    }
}

/* flmatMul33_2: flmat stands for matrix maths. Multiplies the 3x3 parts in place: m's 3x3 part = m's times other's.
   Used when enemies and effects are turned by their motion (Enemy_MoveByMotion, Effect_Draw and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDED0
// src: MH1 0x00172B90
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2) {
    asm {
        .set noreorder
        /* Load both matrices' first three rows into the vector unit (VU0). */
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1andres)
        lqc2 vf9, 0x10(lpsrc1andres)
        lqc2 vf10, 0x20(lpsrc1andres)
        /* Each new row: the first matrix's row times the second matrix's rows, added up. */
        vmulax.xyz ACC, vf4, vf8x
        vmadday.xyz ACC, vf5, vf8y
        vmaddz.xyz vf8, vf6, vf8z
        vmulax.xyz ACC, vf4, vf9x
        vmadday.xyz ACC, vf5, vf9y
        vmaddz.xyz vf9, vf6, vf9z
        vmulax.xyz ACC, vf4, vf10x
        vmadday.xyz ACC, vf5, vf10y
        vmaddz.xyz vf10, vf6, vf10z
        /* Store the three new rows back in the first matrix. */
        sqc2 vf8, 0x0(lpsrc1andres)
        sqc2 vf9, 0x10(lpsrc1andres)
        sqc2 vf10, 0x20(lpsrc1andres)
    }
}

/* Makes dst the inverse of src: the matrix that undoes it. It works for a turn with a size and a move: the 3x3 part is
   swapped across its diagonal and each row divided by its squared length (its length times itself), and the move is
   turned back through it. Used to see a point from a bone's, an enemy's or the camera's own place (Effect_Draw,
   RoomCamera_RunItemOrDoorView and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDF20
// src: MH1 0x00172BE0
asm void flmatInvert(void *lpdst, const void *lpsrc) {
    .set noreorder
    /* Load src's four rows; start from the identity (flPS2INITMATRIX, the matrix that changes nothing). */
    la v1, flPS2INITMATRIX
    lqc2 vf8, 0x0(a1)
    lqc2 vf9, 0x10(a1)
    lqc2 vf10, 0x20(a1)
    lqc2 vf11, 0x30(a1)
    /* The squared length of each of the three rows (x*x + y*y + z*z), and the move turned round (0 minus it). vrsqrt
       asks the unit for one over the square root of a length (it takes a few steps; vwaitq waits for it). */
    vmul.xyz vf1, vf8, vf8
    vaddy.x vf1, vf1, vf1y
    vaddz.x vf1, vf1, vf1z
    vrsqrt Q, vf0w, vf1x
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf7, 0x30(v1)
    vmul.xyz vf2, vf9, vf9
    vaddy.x vf2, vf2, vf2y
    vaddz.x vf2, vf2, vf2z
    vmul.xyz vf3, vf10, vf10
    vaddy.x vf3, vf3, vf3y
    vaddz.x vf3, vf3, vf3z
    vsub.xyz vf21, vf0, vf11
    vwaitq
    /* Swap the 3x3 part across its diagonal (each row of src becomes a column of the answer), with the row lengths kept
       to divide by. */
    vaddq.x vf20, vf0, Q
    vrsqrt Q, vf0w, vf2x
    vmulx.x vf4, vf20, vf8x
    vmuly.x vf5, vf20, vf8y
    vmulz.x vf6, vf20, vf8z
    vwaitq
    vaddq.y vf20, vf0, Q
    vrsqrt Q, vf0w, vf3x
    vmulx.y vf4, vf20, vf9x
    vmuly.y vf5, vf20, vf9y
    vmulz.y vf6, vf20, vf9z
    vwaitq
    vaddq.z vf20, vf0, Q
    vmulx.z vf4, vf20, vf10x
    vmuly.z vf5, vf20, vf10y
    vmulz.z vf6, vf20, vf10z
    /* Turn the reversed move through the swapped part, then divide each row by its row's squared length (times one over
       the length, twice). */
    vmulax.xyz ACC, vf4, vf21x
    vmadday.xyz ACC, vf5, vf21y
    vmaddz.xyz vf7, vf6, vf21z
    vmul.xyz vf4, vf4, vf20
    vmul.xyz vf5, vf5, vf20
    vmul.xyz vf6, vf6, vf20
    vmul.xyz vf7, vf7, vf20
    /* Store the four rows in dst. */
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* Copies matrix src to dst, in four 16-byte moves. Used wherever a matrix is kept or handed on (effects that follow a
   bone, Effect_UpdateOnJoint and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is (all four 16-byte reads before the four writes); no way of
   writing it in C gave the same bytes.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EDFF0
// src: MH1 0x00172CB0
asm void flmatCopy(void *lpdst, const void *lpsrc) {
    .set noreorder
    lq a2, 0x0(a1)
    lq a3, 0x10(a1)
    lq t0, 0x20(a1)
    lq t1, 0x30(a1)
    sq a2, 0x0(a0)
    sq a3, 0x10(a0)
    sq t0, 0x20(a0)
    jr ra
    sq t1, 0x30(a0)
}

/* Mixes two matrices: dst = first * weightFirst + second * weightSecond, then makes its turn clean again (rows 0 and 1
   made one unit long, row 2 and then row 1 rebuilt at right angles). The animation code (anim.c) and player.c use it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: C cannot place the last store where it sits.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE070
// src: MH1 0x00172D30
asm void flmatBlend(void *lpdst, const void *lpsrc1, const void *lpsrc2, f32 weight1, f32 weight2) {
    .set noreorder
    /* Start the answer's rows from the identity (the matrix that changes nothing), and hand both weights to the vector
       unit (VU0). */
    vmr32.xyzw vf6, vf0
    vmove.xyzw vf7, vf0
    vmr32.xyzw vf5, vf6
    vmr32.xyzw vf4, vf5
    mfc1 t0, f12
    nop
    qmtc2.ni t0, vf8
    mfc1 t0, f13
    nop
    qmtc2.ni t0, vf9
    /* Load rows 0, 1 and 3 (the move) of both matrices. */
    lqc2 vf10, 0x0(a1)
    lqc2 vf11, 0x0(a2)
    lqc2 vf12, 0x10(a1)
    lqc2 vf13, 0x10(a2)
    lqc2 vf14, 0x30(a1)
    lqc2 vf15, 0x30(a2)
    /* Mix each pair: first matrix's row times weight1 plus second's times weight2. Row 3, the move, is now done. */
    vmulax.xyz ACC, vf10, vf8x
    vmaddx.xyz vf10, vf11, vf9x
    vmulax.xyz ACC, vf12, vf8x
    vmaddx.xyz vf12, vf13, vf9x
    vmulax.xyz ACC, vf14, vf8x
    vmaddx.xyz vf7, vf15, vf9x
    /* Make rows 0 and 1 one unit long: each times one over the square root of its squared length. */
    vmul.xyz vf4, vf10, vf10
    vaddy.x vf4, vf4, vf4y
    vaddz.x vf4, vf4, vf4z
    vrsqrt Q, vf0w, vf4x
    vwaitq
    vmulq.xyz vf4, vf10, Q
    vmul.xyz vf5, vf12, vf12
    vaddy.x vf5, vf5, vf5y
    vaddz.x vf5, vf5, vf5z
    vrsqrt Q, vf0w, vf5x
    vwaitq
    vmulq.xyz vf5, vf12, Q
    /* Row 2 is rebuilt at right angles to rows 0 and 1 (their cross product), made one unit long; then row 1 is rebuilt
       at right angles to rows 2 and 0. */
    vopmula.xyz ACC, vf4, vf5
    vopmsub.xyz vf6, vf5, vf4
    vmul.xyz vf8, vf6, vf6
    vaddy.x vf8, vf8, vf8y
    vaddz.x vf8, vf8, vf8z
    vrsqrt Q, vf0w, vf8x
    vwaitq
    vmulq.xyz vf6, vf6, Q
    vopmula.xyz ACC, vf6, vf4
    vopmsub.xyz vf5, vf4, vf6
    /* Store the four rows in dst. */
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* Turns a point by a matrix: out = vec turned and sized by m's 3x3 part (no move). Used for directions and the
   characters' touch spheres (Char_UpdateContactSpheres and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: the original works out one address twice, which the C
   compiler will not do.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE140
// src: MH1 0x00172E00
asm void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat) {
    .set noreorder
    lwc1 f2, 0x0(a1)
    addiu sp, sp, -0x10
    lwc1 f1, 0x4(a1)
    addiu v1, sp, 0x0
    lwc1 f0, 0x8(a1)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x0(a2)
    lqc2 vf6, 0x10(a2)
    lqc2 vf7, 0x20(a2)
    vmulax.xyz ACC, vf5, vf4x
    vmadday.xyz ACC, vf6, vf4y
    vmaddz.xyz vf4, vf7, vf4z
    sqc2 vf4, 0x0(v1)
    addiu v1, sp, 0x0
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* Turns vec in place by m's 3x3 part (no move). Used to turn a direction by a model's facing (Char_BounceHeadingOffWall
   and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: the original works out one address twice, which the C
   compiler will not do.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE1B0
// src: MH1 0x00172E70
asm void flvecApplyMat33_2(void *lpvec, const void *lpmat) {
    .set noreorder
    lwc1 f2, 0x0(a0)
    addiu sp, sp, -0x10
    lwc1 f1, 0x4(a0)
    addiu v1, sp, 0x0
    lwc1 f0, 0x8(a0)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x0(a1)
    lqc2 vf6, 0x10(a1)
    lqc2 vf7, 0x20(a1)
    vmulax.xyz ACC, vf5, vf4x
    vmadday.xyz ACC, vf6, vf4y
    vmaddz.xyz vf4, vf7, vf4z
    sqc2 vf4, 0x0(v1)
    addiu v1, sp, 0x0
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* Puts a point through a whole matrix: out = vec turned and sized by m's 3x3 part, then moved by its row 3. Used to
   place points on screen for sprites and lines (project_and_emit_flat_sprite and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: the original works out one address twice, which the C
   compiler will not do.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE320
// src: MH1 0x00172F60
asm void flvecApplyMatTrans(void *vertex_out, const void *vertex_in, const void *lpmat) {
    .set noreorder
    lwc1 f0, 0x0(a1)
    addiu sp, sp, -0x10
    lui v1, (0x3F800000 >> 16)
    addiu a3, sp, 0x0
    swc1 f0, 0x0(sp)
    lwc1 f0, 0x4(a1)
    swc1 f0, 0x4(sp)
    lwc1 f0, 0x8(a1)
    swc1 f0, 0x8(sp)
    sw v1, 0xC(sp)
    lqc2 vf4, 0x0(a3)
    lqc2 vf5, 0x0(a2)
    lqc2 vf6, 0x10(a2)
    lqc2 vf7, 0x20(a2)
    lqc2 vf8, 0x30(a2)
    vmulax.xyzw ACC, vf5, vf4x
    vmadday.xyzw ACC, vf6, vf4y
    vmaddaz.xyzw ACC, vf7, vf4z
    vmaddw.xyzw vf4, vf8, vf4w
    vdiv Q, vf0w, vf4w
    vwaitq
    vmulq.xyz vf4, vf4, Q
    sqc2 vf4, 0x0(a3)
    addiu v1, sp, 0x0
    lwc1 f3, 0x0(v1)
    lwc1 f2, 0x4(v1)
    lwc1 f1, 0x8(v1)
    lwc1 f0, 0xC(v1)
    swc1 f3, 0x0(a0)
    swc1 f2, 0x4(a0)
    swc1 f1, 0x8(a0)
    swc1 f0, 0xC(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* clang-format on */

/* Turns vec by angle about the x axis. Used to draw the map screen (Map_DrawScreen).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE3B0
// src: MH1 0x00172FF0
void flvecRotX(void *lpvec, f32 angle) {
    f32 *vec = lpvec;
    f32 s;
    f32 c;
    Vec3f orig;

    orig = *(Vec3f *)vec;
    flSinCos(&s, &c, angle);
    vec[1] = c * orig.y - s * orig.z;
    vec[2] = s * orig.y + c * orig.z;
}

/* Turns vec by angle about the y axis. The enemies' and characters' code uses it to turn a direction left or right (128
   places, such as Dog_BiteHeldTarget).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE430
// src: MH1 0x00173070
void flvecRotY(void *lpvec, f32 angle) {
    f32 *vec = lpvec;
    f32 s;
    f32 c;
    Vec3f orig;

    orig = *(Vec3f *)vec;
    flSinCos(&s, &c, angle);
    vec[0] = c * orig.x + s * orig.z;
    vec[2] = -s * orig.x + c * orig.z;
}

/* Turns vec by angle about the z axis. Used to draw the map screen (Map_DrawScreen, Map_DrawDoors).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE4B0
void flvecRotZ(f32 *vec, f32 angle) {
    f32 s;
    f32 c;
    Vec3f orig;

    orig = *(Vec3f *)vec;
    flSinCos(&s, &c, angle);
    vec[0] = c * orig.x - s * orig.y;
    vec[1] = s * orig.x + c * orig.y;
}

/* clang-format off */
/* Answers vec's length: the distance from 0 to the point. Used for distances and speeds in collision and enemy code
   (Coll_PushOutVector and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE530
// src: MH1 0x001730F0
f32 flvecCalcLength(const void *lpvec) {
    f32 *vec = (f32 *)lpvec;
    f32 tmp[4];
    f32 *p = tmp;
    f32 length;

    *(Vec3f *)p = *(Vec3f *)vec;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        vmul.xyz vf4, vf4, vf4
        vaddy.x vf4, vf4, vf4y
        vaddz.x vf4, vf4, vf4z
        vsqrt Q, vf4x
        vwaitq
        vaddq.x vf4, vf0, Q
        qmfc2.ni v0, vf4
        mtc1 v0, length
    }
    return length;
}

/* Answers the distance between two points. Enemies use it to judge how far you are (Scissortail_ChooseTargetAction and
   others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE580
// src: MH1 0x00173140
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2) {
    f32 *from = (f32 *)lpvec1;
    f32 *to = (f32 *)lpvec2;
    f32 tmpFrom[4];
    f32 tmpTo[4];
    f32 *p = tmpFrom;
    f32 *q = tmpTo;
    f32 distance;

    *(Vec3f *)p = *(Vec3f *)from;
    *(Vec3f *)q = *(Vec3f *)to;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x0(q)
        vsub.xyz vf4, vf4, vf5
        vmul.xyz vf4, vf4, vf4
        vaddy.x vf4, vf4, vf4y
        vaddz.x vf4, vf4, vf4z
        vsqrt Q, vf4x
        vwaitq
        vaddq.x vf4, vf0, Q
        qmfc2.ni v1, vf4
        mtc1 v1, distance
    }
    return distance;
}

/* flvecNormalize: flvec stands for vector maths. Makes vec one unit long, keeping its direction. Used in collision and
   movement (Coll_SphereVsTriangle and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: the original works out one address twice, which the C
   compiler will not do.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE5F0
// src: MH1 0x001731B0
asm void flvecNormalize(void *lpvec) {
    .set noreorder
    lwc1 f2, 0x0(a0)
    addiu sp, sp, -0x10
    lwc1 f1, 0x4(a0)
    addiu v1, sp, 0x0
    lwc1 f0, 0x8(a0)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(v1)
    vmul.xyz vf5, vf4, vf4
    vaddy.x vf5, vf5, vf5y
    vaddz.x vf5, vf5, vf5z
    vrsqrt Q, vf0w, vf5x
    vwaitq
    vmulq.xyz vf4, vf4, Q
    sqc2 vf4, 0x0(v1)
    addiu v1, sp, 0x0
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* Answers the dot product of two vectors (directions or points as three numbers x, y and z): x times x plus y times y
   plus z times z. For two one-unit directions it tells how far apart they point: 1 the same way, 0 at right angles, -1
   opposite. Used in collision and in checks for obstacles ahead (Char_CheckObstacle, Coll_IsPointInTriangle).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE660
// src: MH1 0x00173220
f32 flvecInnerProduct(const void *lpvec1, const void *lpvec2) {
    f32 *lhs = (f32 *)lpvec1;
    f32 *rhs = (f32 *)lpvec2;
    f32 tmpLhs[4];
    f32 tmpRhs[4];
    f32 *p = tmpLhs;
    f32 *q = tmpRhs;
    f32 dot;

    *(Vec3f *)p = *(Vec3f *)lhs;
    *(Vec3f *)q = *(Vec3f *)rhs;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x0(q)
        vmul.xyz vf4, vf4, vf5
        vaddy.x vf4, vf4, vf4y
        vaddz.x vf4, vf4, vf4z
        qmfc2.ni v1, vf4
        mtc1 v1, dot
    }
    return dot;
}

/* flvecOuterProduct: flvec stands for vector maths. Makes out the cross product of lpvec1 and lpvec2: a third direction
   at right angles to both. Used to find which way a triangle faces (get_triangle_normal) and to build a facing
   (flmatMakeLookAt).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: written as machine instructions, as the original is: the original works out one address twice, which the C
   compiler will not do.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EE6C0
// src: MH1 0x00173280
asm void flvecOuterProduct(void *lpdst, const void *lpvec1, const void *lpvec2) {
    .set noreorder
    lwc1 f2, 0x0(a1)
    addiu sp, sp, -0x20
    lwc1 f1, 0x4(a1)
    addiu a3, sp, 0x10
    lwc1 f0, 0x8(a1)
    addiu v1, sp, 0x0
    swc1 f2, 0x0(a3)
    swc1 f1, 0x4(a3)
    swc1 f0, 0x8(a3)
    lwc1 f2, 0x0(a2)
    lwc1 f1, 0x4(a2)
    lwc1 f0, 0x8(a2)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(a3)
    lqc2 vf5, 0x0(v1)
    vopmula.xyz ACC, vf4, vf5
    vopmsub.xyz vf6, vf5, vf4
    sqc2 vf6, 0x0(a3)
    addiu v1, sp, 0x10
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x20
}

/* flSqrt: fl stands for Capcom's low-level library. Answers the square root of x, worked out on VU0 (the vector unit,
   the console's maths helper). Used through Math_SafeSqrt, flAbsSqrt and flArcSin.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the sums use the instructions of VU0 (the vector unit: the console's maths helper that works on four numbers
   at once); the C compiler cannot write them, so they are given as machine instructions.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EEAD0
// src: MH1 0x00173680
f32 flSqrt(f32 x) {
    f32 root;

    asm {
        .set noreorder
        mfc1 t0, x
        nop
        qmtc2.ni t0, vf4
        vsqrt Q, vf4x
        vwaitq
        vaddq.x vf4, vf0, Q
        qmfc2.ni t0, vf4
        mtc1 t0, root
    }
    return root;
}
/* clang-format on */

/* Turns a quaternion (four numbers x, y, z, w that hold a turn; animations use them) into a matrix with that turn and
   no move. The quaternion need not be one unit long; all zeros gives no turn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002EEB00
// src: MH1-SYM 0x001736B0
void flQuatCnv(const f32 *lpquat, void *lpmat) {
    const f32 *quat = lpquat;
    f32 (*m)[4] = lpmat;
    f32 normSq = quat[0] * quat[0] + quat[1] * quat[1] + quat[2] * quat[2] + quat[3] * quat[3];
    f32 scale;
    f32 xx, yy, zz, xy, xz, yz, wx, wy, wz;

    scale = (normSq > 0.0f) ? 2.0f / normSq : 0.0f;
    xx = scale * (quat[0] * quat[0]);
    xy = scale * (quat[0] * quat[1]);
    xz = scale * (quat[0] * quat[2]);
    wx = scale * (quat[3] * quat[0]);
    yy = scale * (quat[1] * quat[1]);
    yz = scale * (quat[1] * quat[2]);
    wy = scale * (quat[3] * quat[1]);
    wz = scale * (quat[3] * quat[2]);
    zz = scale * (quat[2] * quat[2]);
    m[0][0] = 1.0f - (yy + zz);
    m[0][1] = xy + wz;
    m[0][2] = xz - wy;
    m[1][0] = xy - wz;
    m[1][1] = 1.0f - (xx + zz);
    m[1][2] = yz + wx;
    m[2][0] = xz + wy;
    m[2][1] = yz - wx;
    m[2][2] = 1.0f - (xx + yy);
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

/* Multiplies two quaternions (four numbers that hold a turn: see flQuatCnv): out = a * b, the turn b followed by the
   turn a. Enemies use it to turn toward a point (Licker_GetHeadingToPoint and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void flQuatMul(const f32 *a, const f32 *b, f32 *out) {
    out[3] = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
    out[0] = a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1];
    out[1] = a[3] * b[1] + a[1] * b[3] + a[2] * b[0] - a[0] * b[2];
    out[2] = a[3] * b[2] + a[2] * b[3] + a[0] * b[1] - a[1] * b[0];
}

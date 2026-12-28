/* BOTH GAMES | include > effect_step_splash_pieces.h */
#ifndef EFFECT_STEP_SPLASH_PIECES_H
#define EFFECT_STEP_SPLASH_PIECES_H

#include "effect.h"
#include "effect_child_pose.h"
#include "effect_parts.h"
#include "effect_switches.h"
#include "vu0.h"

/* The pieces, and the track each one follows. */
typedef struct {
    s16 id[16];
    ChildXform *piece[8];
} SplashPieceSet;

/* The effect, as far as its pieces. */
typedef struct {
    u8 active;          /* 0x00 */
    u8 visible;         /* 0x01 */
    u8 unk2[6];
    u8 act[4];          /* 0x08 */
    u8 unkC[2];
    s16 left;           /* 0x0E: its life left, in sixtieths of a second */
    s16 frame;          /* 0x10: how long it has run, in sixtieths of a second */
    u8 unk12[0x12];
    Mat44 *from;        /* 0x24: the place and turn of what makes the splash */
    u8 unk28[9];
    u8 count;           /* 0x31 */
    u8 unk32[0x12];
    f32 ofs[3];         /* 0x44 */
    u8 unk50[0x42];
    s16 yaw;            /* 0x92 */
    u8 unk94[4];
    Vec3 x;             /* 0x98: that place and turn, kept for later */
    u8 unkA4[4];
    Vec3 y;             /* 0xA8 */
    Vec3 z;             /* 0xB4 */
    Vec3 mid;           /* 0xC0: where the second piece was one frame ago */
    Vec3 at;            /* 0xCC */
    u8 unkD8[0xF4 - 0xD8];
    u8 shown[0x20];     /* 0xF4 */
    SplashPieceSet set; /* 0x114 */
} PieceSplash;

void Effect_StartSplashOnFloorHit(Obj250L *e, f32 *pos);

void Effect_StepSplashPieces(Obj250L *e);

#endif

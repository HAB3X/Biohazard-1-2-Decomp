/* FILE 2 ONLY | include > caterpillar_tilt_f2.h */
#ifndef CATERPILLAR_TILT_F2_H
#define CATERPILLAR_TILT_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* How the caterpillar's body bends, at the end of an enemy. */
typedef struct {
    u8 unk0[0xD44];
    s16 pitch;              /* 0xD44: of the whole body */
    s16 bendA;              /* 0xD46: of a part of it, while it rears up */
    s16 bendB;              /* 0xD48: of the next */
    u8 unkD4A[2];
    s16 turnStep;           /* 0xD4C: how much the pitch changes a frame */
    u8 unkD4E[0xD56 - 0xD4E];
    s16 unkD56;             /* 0xD56 */
    u8 unkD58[0xD69 - 0xD58];
    s8 slope;               /* 0xD69: 1 the floor goes up before it, -1 down, 0 neither */
} BendState;

extern u8 gFrameStep;
extern Vec3 gCaterpillarTurnedPoint;     /* a point turned with the caterpillar */
extern Vec3 D_00766768;     /* where it is */
extern Vec3 D_00766778;     /* the floor at its other end */
extern Vec3 D_00766788;     /* the floor near it */
extern s16 D_0073C59C[], D_0073C5A2[];
extern f32 D_0073C938[], D_0073C93C[], D_0073C940[];

void Actor_RotateVector(Thing *t, f32 *v, f32 *out);
void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

#endif

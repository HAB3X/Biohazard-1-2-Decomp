/* BOTH GAMES | include > held_at_bone.h */
#ifndef HELD_AT_BONE_H
#define HELD_AT_BONE_H

#include "motion_ref.h"

#ifdef VERSION_F2
/* The bone of an enemy that a held character hangs from. */
#define HOLD_BONE 20
/* Whether the character's motion has come to frame 21. */
#define IS_AT_RISING_FRAME(o) (!((o)->motionTracks[0].frame < 21.0f))
#else
/* The bone of an enemy that a held character hangs from. */
extern s32 gHoldBone;
#define HOLD_BONE gHoldBone
#define IS_AT_RISING_FRAME(o) Motion_PassesFrame(o, 0, 21.0f, 1.0f)
#endif

/* The character's motions, four for each motion group: held from near and from afar, let go, getting up. */
extern MotRef gHeldAtBoneMotions[8];

#endif

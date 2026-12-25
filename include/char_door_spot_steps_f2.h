/* FILE 2 ONLY | include > char_door_spot_steps_f2.h */
#ifndef CHAR_DOOR_SPOT_STEPS_F2_H
#define CHAR_DOOR_SPOT_STEPS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "motion_ref.h"
#include "effect.h"

extern MotRef D_006D57D0[];
extern MotRef D_0071DC90[];

s32 Char_TakeMotionChange();
void Char_SaveStart();
void or_primary_motion_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Actor_SetTrackRestartMarks();
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

void Char_GoToDoorAndStartModelF2(DrawObjFull *o);
void Char_StepTurnRoundAtDoor(DrawObjFull *o);
void Char_PlayQuarterTurnAtSpotF2(DrawObjFull *o);

#endif

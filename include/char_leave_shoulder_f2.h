/* FILE 2 ONLY | include > char_leave_shoulder_f2.h */
#ifndef CHAR_LEAVE_SHOULDER_F2_H
#define CHAR_LEAVE_SHOULDER_F2_H

#include "common.h"
#include "object.h"
#include "actor_f2.h"
#include "options.h"
#include "motion_ref.h"

extern MotRef gShoulderPartnerMotions[];
extern u16 D_0038AE0C[];

u16 random_number(s32 n);
DrawObjFull *Char_GetLinked();
s8 Char_ChangeHealthIfOurs();
s32 is_locally_controlled_actor();
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
s32 Char_TakeMotionChange();
void Char_SaveStart();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Actor_SetTrackRestartMarks();
void or_primary_motion_track_flags_82();
void Char_StartMotionRef(DrawObjFull *, f32, f32, MotRef *);
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);

void Char_StepComeOffShoulder(ActorF2 *o);

#endif

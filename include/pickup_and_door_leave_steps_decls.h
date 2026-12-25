/* BOTH GAMES | include > pickup_and_door_leave_steps_decls.h */
#ifndef PICKUP_AND_DOOR_LEAVE_STEPS_DECLS_H
#define PICKUP_AND_DOOR_LEAVE_STEPS_DECLS_H

#include "common.h"
#include "thing.h"
#include "batch_gameplay_step.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
extern f32 kGpTwoPi;
s32 is_locally_controlled_actor(DrawObjFull *o);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
#ifdef VERSION_F2
s32 pickup_confirmation_ui_service(DrawObjFull *o); /* File 2's takes the character only */
#else
s32 pickup_confirmation_ui_service(DrawObjFull *o, s32 a);
#endif
#endif

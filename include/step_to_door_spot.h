/* BOTH GAMES | include > step_to_door_spot.h */
#ifndef STEP_TO_DOOR_SPOT_H
#define STEP_TO_DOOR_SPOT_H

#include "common.h"
#include "motion_ref.h"
#include "object.h"
#include "vu0.h"

s32 Char_SlideToDoorSpot(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id);
void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 advance_four_tracks_then_blend(DrawObjFull *o, f32 speed, f32 w);
s32 advance_track_and_extract_motion(DrawObjFull *o, u16 layer, f32 speed);
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
f32 Math_SafeSqrt(f32 x);
/* match: its motion ids are s16 where it is defined; here they are passed on as unsigned. */
void start_motion_with_second_motion(DrawObjFull *o, u16 id, u16 id2, f32 w);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);

#endif

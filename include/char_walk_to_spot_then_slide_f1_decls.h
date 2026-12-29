/* FILE 1 ONLY | include > char_walk_to_spot_then_slide_f1_decls.h */
#ifndef CHAR_WALK_TO_SPOT_THEN_SLIDE_F1_DECLS_H
#define CHAR_WALK_TO_SPOT_THEN_SLIDE_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_006D54C8[];
extern f32 D_239D30;
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
extern f32 kGpTwoPi;
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
#endif

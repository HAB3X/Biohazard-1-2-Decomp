/* BOTH GAMES | include > char_slide_into_spot_decls.h */
#ifndef CHAR_SLIDE_INTO_SPOT_DECLS_H
#define CHAR_SLIDE_INTO_SPOT_DECLS_H

#include "common.h"
#include "thing.h"
#include "struck_f2.h"

extern f32 D_00239D30;
extern u8 D_006D5950[];
extern u8 gOptionsHalfRate[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *t);
void flvecRotY(void *lpvec, f32 angle);
extern f32 kGpTwoPi;
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_motion_track_flags_82(DrawObjFull *o);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
#endif

/* FILE 2 ONLY | include > align_wait_then_move_f2_decls.h */
#ifndef ALIGN_WAIT_THEN_MOVE_F2_DECLS_H
#define ALIGN_WAIT_THEN_MOVE_F2_DECLS_H

#include "common.h"
#include "thing.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *t);
s8 Actor_AdvanceMotionTracks(DrawObjFull *t, f32 speed);
#endif

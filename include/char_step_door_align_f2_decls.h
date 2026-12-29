/* FILE 2 ONLY | include > char_step_door_align_f2_decls.h */
#ifndef CHAR_STEP_DOOR_ALIGN_F2_DECLS_H
#define CHAR_STEP_DOOR_ALIGN_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_player_types.h"


s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s8 Actor_AdvanceMotionTracks(DrawObjFull *t, f32 speed);
#endif

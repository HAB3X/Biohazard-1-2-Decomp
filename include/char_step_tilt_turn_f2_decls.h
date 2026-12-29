/* FILE 2 ONLY | include > char_step_tilt_turn_f2_decls.h */
#ifndef CHAR_STEP_TILT_TURN_F2_DECLS_H
#define CHAR_STEP_TILT_TURN_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_player_push_and_scripted_types.h"
#include "struck_f2.h"


extern u8 D_0071E070[];
extern u8 D_0071E078[];
extern u8 D_0071E080[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *t);
void or_primary_motion_track_flags_82(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *t, f32 speed);
#endif

/* FILE 2 ONLY | include > surface_change_and_knock_down_f2_decls.h */
#ifndef SURFACE_CHANGE_AND_KNOCK_DOWN_F2_DECLS_H
#define SURFACE_CHANGE_AND_KNOCK_DOWN_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "walk_step_sets.h"


#define N_WALK_STEPS VER(16, 12) /* entries in a StepSet */
extern StepSet gWalkStepSets[];
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void Char_PickEndAction(DrawObjFull *o, s32 a);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
#endif

/* FILE 1 ONLY | include > thanatos_scripted_patrol_walk_step_f1_decls.h */
#ifndef THANATOS_SCRIPTED_PATROL_WALK_STEP_F1_DECLS_H
#define THANATOS_SCRIPTED_PATROL_WALK_STEP_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "scripts_12_f1_decls.h"


extern s16 D_00709516[];
extern s16 D_0023B3D8[4];
extern u8 gFrameStep;
extern f32 D_0023C020;
extern f32 D_0023C01C;
extern f32 D_0023C018;
s32 Enemy_PickTarget(Thing *t, s32 range);
void Thanatos_PickActionFromTable(Thing *t);
u32 func_006D2B30(Thing *t);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void Enemy_RecoverFromHit(Thing *t);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
s32 Thanatos_ScriptedTryRetarget(Thing *t);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s16 a, u16 view,
    s8 b);
#endif

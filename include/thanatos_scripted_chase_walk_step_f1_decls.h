/* FILE 1 ONLY | include > thanatos_scripted_chase_walk_step_f1_decls.h */
#ifndef THANATOS_SCRIPTED_CHASE_WALK_STEP_F1_DECLS_H
#define THANATOS_SCRIPTED_CHASE_WALK_STEP_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "scripts_12_f1_decls.h"


extern s16 D_00709516[];
extern Thing *gScriptedThanatosTarget;
extern u8 gFrameStep;
extern f32 D_0023C020;
extern f32 D_0023C01C;
extern f32 D_0023C018;
s32 func_006DE5A0(Thing *t);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Actor_ClearTrackRestartMarks(Actor *o);
u32 func_006D2B30(Thing *t);
void or_primary_motion_track_flags_82(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 Thanatos_ScriptedTryRetarget(Thing *t);
s8 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Scr_PickRangeAction(Enemy *e);
s8 func_006D4040(Thing *t, s32 p);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s16 a, u16 view,
    s8 b);
#endif

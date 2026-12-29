/* FILE 1 ONLY | include > thanatos_scripted_route_run_f1_decls.h */
#ifndef THANATOS_SCRIPTED_ROUTE_RUN_F1_DECLS_H
#define THANATOS_SCRIPTED_ROUTE_RUN_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "scripts_12_f1_decls.h"
typedef struct SndOwner SndOwner;

extern Vec4f **D_006F4D2C[]; /* per set of models: where their collision spheres are */
extern s16 D_0023B3D8[4]; /* how long a walk lasts, picked at random */
extern s16 D_0070951C[];
extern Thing *gScriptedThanatosTarget; /* its target */
extern u8 gFrameStep;
s32 Enemy_PickTarget(Thing *t, s32 range);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Actor_ClearTrackRestartMarks(Actor *o);
void Attack_StartFromList(SndOwner *owner, s32 id, u8 table);
void Enemy_RecoverFromHit(Thing *t);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s16 a, u16 view, s8 b);
s32 Enemy_IsTargetClose(Thing *t);
s8 func_006D4040(Thing *t, s32 p);
f32 Math_SafeSqrt(f32 x);
#endif

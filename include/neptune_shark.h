/* BOTH GAMES | include > neptune_shark.h */
#ifndef NEPTUNE_SHARK_H
#define NEPTUNE_SHARK_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_angles.h"

extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239E38;
extern void *gNeptuneShadowDefs[];
extern void *gNeptuneHitShapes[];
extern Thing *gNeptuneTarget;
extern s16 gNeptuneLoop;

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s32 Enemy_TakeTouchedAsTarget(Thing *t);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
s32 Enemy_TurnTowardPos(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);
void Vec_RotateByAngles(Angles16 ang, f32 *v, f32 *out);
void Enemy_AddToPushList(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

#ifdef VERSION_F1
s32 Neptune_TargetPlayerInWater(Thing *t);
void Neptune_ForceDepth(Thing *t);
void Neptune_ResetForNextAttack(Thing *t);
void Neptune_StartIdleAction(Thing *t);
void Neptune_StartIdleOrAttackAction(Thing *t);
s32 Neptune_TakeHit(Thing *t);
void Neptune_SendActionOnline(Thing *t);

void Neptune_Init(Thing *t);
void Neptune_LungeAndBite(Thing *t);
void Neptune_SwimAndSpotTarget(Thing *t);
void Neptune_DieAndFloat(Thing *t);
#endif

/* Start one of the shark's animations (neptune_shark_start_motions_f1.c). unused is passed by every caller and never
   read. */
void Neptune_StartMotion(Thing *t, s32 motion, u32 blend, s32 unused, f32 start);

#endif

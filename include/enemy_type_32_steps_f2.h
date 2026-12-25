/* FILE 2 ONLY | include > enemy_type_32_steps_f2.h */
#ifndef ENEMY_TYPE_32_STEPS_F2_H
#define ENEMY_TYPE_32_STEPS_F2_H

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "actord.h"
#include "row_views_f2.h"

extern u8 gFrameStep;
extern EnemyRowByte D_0071A069[];
extern u32 gEventFlags[];
extern SpeedRow gEnemySpeeds[];
extern Vec3 D_0071C490;
extern s32 gNavNodeCount;
extern Vec3 D_0071C4C8;
extern Vec3 D_0071C4D8;
extern f32 D_002492E0;

f32 Enemy32_SteerAlongNav();
void func_005D8FC0();
void func_005D8C20();
void Vec3_Add();
s32 Enemy_PickTarget();
void Actor_ChangeMotionSlow(ActorD *, s32, f32);
s32 func_005DA710();
s8 Nav_NextPoint();
void func_005D8CF0();
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
s16 S16_ClampAbs(s16 v, s16 lim);
void Actor_SetAction();
f32 flAbs(f32 x);

s8 Enemy32_CheckWallAhead(ActorF2 *o, f32 far);
void Enemy32_StepChase(ActorF2 *o);
void Enemy32_StepTurnToRoute(ActorF2 *o);
void Enemy32_ChooseNearStep(ActorF2 *o);
void Enemy32_StepWalkToSpot(ActorF2 *o);

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void Enemy32_UpdateChaseGoal(Thing *t, s32 restart);

#endif

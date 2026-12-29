/* FILE 2 ONLY | include > enemy_type_13_actions_f2.h */
#ifndef ENEMY_TYPE_13_ACTIONS_F2_H
#define ENEMY_TYPE_13_ACTIONS_F2_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"
#include "item.h"
#include "actord.h"
#include "vu0.h"
#include "enums/floor_kind.h"

extern void (*gEnemy13IdleSteps[1])();
extern void (*gEnemy13HurtSteps[])();

void Actor_StartMotionIfNew();
void Enemy13_SetAction();
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
u16 random_number(s32 n);

void Enemy13_RunIdleAction(ActorF2 *t);
void Enemy13_Idle(ActorF2 *t);
void Enemy13_RunHurtAction(ActorF2 *t);
void Enemy13_PlayHurtMotion(ActorF2 *t);

#endif

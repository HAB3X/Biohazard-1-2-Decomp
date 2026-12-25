/* FILE 2 ONLY | include > enemy_target_checks_f2.h */
#ifndef ENEMY_TARGET_CHECKS_F2_H
#define ENEMY_TARGET_CHECKS_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "actor_f2.h"
#include "effect.h"
#include "player_36_f2_decls.h"

extern DrawObjFull gPlayers[];
extern u16 gOptionsRoom[];
extern ActorF2 *gEnemyList;
extern f32 D_0024B140;
extern f32 D_0024B138;
extern f32 gEnemySightRanges[];    /* by the enemy's sight */
extern s32 gEnemySightAngles[];    /* by the enemy's sight */
extern s16 D_0024B220;

f32 Math_SafeSqrt(f32 x);
s32 Enemy_IsInView();
s8 test_actor_target_floor_bit_clear();
s32 Char_CannotBeDisturbed();
s32 Char2_IsInMotion41();
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
void Enemy_DecayInterest();
void Enemy_ScoreTargetInView(Thing *, Thing *, f32, u32, f32, f32 *, u8, u8);
s32 Enemy_IsRunByThisMachine();

s32 Enemy_CanSeeWithin(ActorF2 *o, ActorF2 *who, u32 view, s32 unused, f32 far);
void Enemy_ScoreNpcTargets(ActorF2 *o, f32 far, u32 view, f32 near, f32 *bone);
void Enemy_LookForRival(ActorF2 *o, f32 unused, u32 unused2, f32 near, f32 *unused3);
s32 Enemy18_ClaimTargetSide(ActorF2 *o);
u8 Enemy_PickFarthestSeenPlayer(ActorF2 *o);

#endif

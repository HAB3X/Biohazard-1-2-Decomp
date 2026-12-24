/* FILE 2 ONLY | include > enemy_attack_steps_f2.h */
#ifndef ENEMY_ATTACK_STEPS_F2_H
#define ENEMY_ATTACK_STEPS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "common_update.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "vu0.h"
#include "actor_f2.h"

/* The place of an enemy set's row (0x60 bytes). */
typedef struct {
    s32 x;              /* 0x00 */
    s32 y;              /* 0x04 */
    s32 z;              /* 0x08 */
    u8 unkC[0x54];
} EnemyRowPlace;

/* An attack: action, step and two more. */
typedef struct {
    u8 v[4];
} AttackChance;

/* Where a zombie belongs and how far it may go. */
typedef struct {
    s16 x;              /* 0x00 */
    s16 unk2;
    s16 z;              /* 0x04 */
    s16 dist;           /* 0x06 */
} HomeSpot;

extern u8 gFrameStep;
extern f32 D_002492E0;
extern s32 gNavNodeCount;
extern Vec3 D_006E5548;    /* from its set's place */
extern EnemyRowPlace D_0071A040[];
extern s32 D_00249CB4[];
extern SpeedRow gEnemySpeeds[];
extern s16 D_0024B2D0;
extern u8 D_0024B2C8;
extern AttackChance D_00750090[][16];    /* by distance and chance */
extern u8 D_00750093[][16][4];
extern s16 D_24A598[4];    /* by chance: the wait */
extern u8 D_0071CD50[];
extern HomeSpot D_006E5380[];

u16 random_number(s32 n);
f32 Math_SafeSqrt(f32 x);
s8 Nav_NextPoint();
s16 S16_ClampAbs(s16 v, s16 lim);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
void request_spatial_actor_sound_bank12();
s32 Enemy_TakeCachedTarget();
void Enemy_EnterAction();
void Dog_ChangeMotion(Thing *, s32, f32);
void Sound_StartFromBank();
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate();
s32 Enemy_HasTouchedCharacter();
void func_0058D2D0();
void func_0058D5F0();
s32 func_00701F00();
s16 Enemy_PickRandomWait(u8 row);
void func_005E8EF0();
s8 flGetHierarchySI();
void Nav_GetNodePos();
void Enemy45_GoOnWithMotion();
s32 Zombie_CanAttackTarget();
void Zombie_SetWait();
void Enemy_SetEventCode();
void Actor_ChangeMotionSlow(ActorD *, s32, f32);
void func_005D8CF0();

void Enemy16_StepHoldTarget(ActorF2 *o);
void Enemy18_PickStepByDistance(ActorF2 *o, ActorF2 *who);
void Enemy32_StepWindUpAttack(ActorF2 *o);
f32 Enemy32_SteerAlongNav(ActorF2 *o, f32 *to, s32 going);
s32 Enemy41_PickCloseAttack(ActorF2 *o);
void Enemy45_StepGoToTargetNode(ActorF2 *o);
void Dog_StepLeap(ActorF2 *o);
void Zombie_SubstepReachFromSpot(ActorF2 *o);
void Zombie_PickStepNearHome(ActorF2 *o);

#endif

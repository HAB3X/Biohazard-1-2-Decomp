/* FILE 2 ONLY | include > enemy_death_and_door_steps_f2.h */
#ifndef ENEMY_DEATH_AND_DOOR_STEPS_F2_H
#define ENEMY_DEATH_AND_DOOR_STEPS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "game.h"
#include "actor_f2.h"

/* A respawn point of a room. */
typedef struct {
    u8 kind;            /* 0x00 */
    u8 variant;         /* 0x01 */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} RespawnSpot;

extern u8 gFrameStep;
extern u16 gOptionsRoom[];
extern EnemyRowByte D_0071A074[];    /* by set: how it died */
extern SpeedRow gEnemySpeeds[];
extern EnemyRowByte D_0071A05A[];    /* by set: how it comes back */
extern s8 D_0024B2A0;
extern f32 D_0024B2E4;
extern f32 D_0024B2E0;

u16 random_number(s32 n);
f32 Math_SafeSqrt(f32 x);
s8 Nav_NextPoint();
void GammaHunter_PlayMotion(Thing *, s32, f32);
void GammaHunter_StartAction();
void Enemy_ForgetTargets();
s32 get_first_room_owner();
void GammaHunter_AlignToFloor();
void Enemy_StartMotionForSet(Thing *, s32, u8, f32, f32);
void Enemy_RecoverFromHit();
s32 Thanatos_ScriptedTryRetarget();
void Scissortail_StartMotion();
void Scissortail_SetAction();
u8 *Epp_LookUpRespawnPoint();
s32 func_00708AF0();
s16 Enemy_TurnTowardPosF2();
s16 Enemy_RandomWaitFrames();
s16 Enemy_RollWaitByDifficulty();
void Scissortail_PickStepVariantF2();
void func_00701F10(Thing *, s32, u8, f32, f32);
s32 read_zone_link_endpoint();
void func_00701FE0();
void Npc_PickRouteSpot();
void Enemy41_GlideToDoor();

void GammaHunter_StepDieForward(ActorF2 *o);
void GammaHunter_StepDieBackward(ActorF2 *o);
void Scissortail_StepDie(ActorF2 *o);
void Scissortail_StepComeBack(ActorF2 *o);
void Scissortail_SetStepTimersF2(ActorF2 *o);
void Enemy_StepHurtMotion(ActorF2 *o);
void Enemy_StepGoThroughDoor(ActorF2 *o);
void Enemy_StepWalkNavToDoor(ActorF2 *o);

#endif

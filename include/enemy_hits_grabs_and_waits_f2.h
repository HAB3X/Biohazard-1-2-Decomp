/* FILE 2 ONLY | include > enemy_hits_grabs_and_waits_f2.h */
#ifndef ENEMY_HITS_GRABS_AND_WAITS_F2_H
#define ENEMY_HITS_GRABS_AND_WAITS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* A model, as far as the end of its tail. */
typedef struct {
    u8 unk0[0x884];
    BonePlace *tail;
} TailModel;

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *bones[1];
} BonesOfModel;

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern EnemyRowByte D_0071A069[];
extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowByte D_0071A074[];
extern f32 D_0024928C;
extern u32 gEventFlags[];
extern u32 D_48FE70[];
extern void (*gHitEffects[])();
extern Vec3 D_006DE720;    /* how far ahead it looks */
extern s16 gDemoMusicState;
extern s32 D_00249C68[];
extern u8 D_249810[4];
extern s32 D_0024A3F4[];
extern u8 D_24A400[4];
extern EnemyRowByte D_0071A05A[];
extern Vec3 D_006DE790;    /* how far ahead it looks */
extern f32 D_00249140;
extern EnemyRowByte gEnemySetsReleased[];
extern u8 gGamePlayerNo[];

s32 Enemy_IsRunByThisMachine();
void request_spatial_actor_sound_bank12();
/* match: Char_IsOutOfGame has no prototype here, as its caller saw it */
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
u16 random_number(s32 n);
void Vec3_Add();
s32 get_first_room_owner();
f32 Coll_GetFloorHeight();
void Actor_SetAction();
void *create_callback_task();
void Enemy_StartReactionTimerAtStep();
void Knockback_StartRandomPair();
s32 Enemy_ApplyHitDamage();
void *Enemy_FindAttacker();
void Player_ClearFrameCounterD2C();
void Net_ReportHit();
/* match: Coll_IsBlockedOnGrid0 has no prototype here, as its caller saw it */
s32 Enemy_GetViewSide();
u8 Enemy_IsHiddenFromPlayer();
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
s32 Char2_IsInMotion41();
void func_0057A6E0();
void Enemy_SetAction();
s16 heading_to_target_aligned();
void func_0054D0E0();
s32 Enemy_CanSeeWithin(ActorF2 *o, ActorF2 *who, u32 view, s32 unused, f32 far);
s32 Char_HoldingItem13();
void request_actor_sound_or_class1_remap();
s16 Distance_ToLevel(f32 d);
/* match: Enemy_BearingFromTarget has no prototype here, as its caller saw it */
void spawn_actor_effect_c6_with_random_mode_count_candidate();
void Char_StartAction3ByFlag();
void Crow_StartHurt();
void func_006F74C0();
void Enemy_EnterDamageStep();

s32 Crow_TakeHitF2(ActorF2 *o);
s32 Enemy49_TakeHit(ActorF2 *o);
void Scissortail_ChooseAction(ActorF2 *o);
void Scissortail_LeanWithFloor(ActorF2 *o);
void Enemy35_StepGrab(ActorF2 *o);
void Enemy32_StepWaitHidden(ActorF2 *o);
void Enemy_WaitForCharacterInView(ActorF2 *o);
s32 Enemy_GetSideInView(ActorF2 *o, ActorF2 *p, s32 angle, s32 bone, f32 range);

#endif

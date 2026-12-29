/* FILE 2 ONLY | include > enemy_updates_and_starts_f2.h */
#ifndef ENEMY_UPDATES_AND_STARTS_F2_H
#define ENEMY_UPDATES_AND_STARTS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "actor_f2.h"
#include "effect.h"
#include "player_head_look_f2.h"

/* A bone, as far as its place. */
typedef struct {
    u8 unk0[0x30];
    Vec3 pos;
} HeadPlace;

/* A model, as far as its head. */
typedef struct {
    u8 unk0[0x874];
    HeadPlace *head;
} ModelToHead;

/* An attack: its rows of chances and its kind. */
typedef struct {
    u8 unk0[2];
    s16 row;            /* 0x02 */
    u8 unk4[0xD];
    u8 kind;            /* 0x11 */
    u8 unk12[6];
    u8 row2;            /* 0x18 */
} HitRow;

/* Who hits, as far as its power. */
typedef struct {
    u8 unk0[0xBF0];
    f32 power;
} HitterPower;

/* Who is hit, as far as its stagger. */
typedef struct {
    u8 unk0[0x14E];
    u16 stagger;
} HitTaker;

extern u8 gFrameStep;
extern u32 gEventFlags[];
extern void (*gEnemy49Actions[])();    /* by action */
extern u8 D_0074EC10[];
extern Vec3 D_00750360[];    /* by variant: from the head */
extern f32 D_00249294;    /* the size it starts with */
extern u8 gRuleBits[];
extern void (*gCrowActions[])();    /* by action */
extern u8 gCrowKnockDefs[];
extern ActorF2 *gEnemyList;
extern s32 gEnemy44PartBones[2];    /* the bones of type 44 that types 15 and 42 stay on */
extern u8 D_00717400[];
extern u8 D_00717E90[];
extern u8 gGameDifficulty[];
extern u16 D_00737AD0[][4][8];    /* by row, difficulty and chance: the damage */
extern u16 D_00739A10[][4][8];    /* by row, difficulty and chance: the stagger */

u16 random_number(s32 n);
void Enemy_UpdateTargetRelation();
void Enemy_DecayKnockDown();
s32 Enemy49_TakeHit();
void Enemy_InitStepTimer();
void Enemy_SendChangedMessage();
void Char_SetPartVisibility();
void Char_RotatedDisplacement();
void Enemy_AddToPushList();
void Enemy_RunKnockbacks();
void Actor_ApplyPush();
s32 advance_track_and_extract_motion(DrawObjFull *o, u16 layer, f32 speed);
void Actor_StartTrackMotionSet2(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend);
s32 Enemy44Part_GetMotionId();
void Vec3_Add();
void start_motion_on_all_tracks_set_two(DrawObjFull *, s32, f32, f32);
f32 Enemy_GetScale();
void EvFlag_PutAsOurs();
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void request_spatial_actor_sound_bank12();
void Mtx_SetAngles();
void Enemy44Part_StartMotion(Thing *, s32, f32);
s32 Crow_TakeHitF2();
void Crow_StartStepTimersF2();
void Crow_ShowModelPartsF2();
void Crow_ApplyVelocityAndPush();
void *memset();
void Enemy_InitDifficultyTimer();
void Enemy35_StartFirstMotion();
void *Enemy_FindAttacker();
void Player_ClearFrameCounterD2C();
s32 Enemy_ApplyHitDamage();
void Enemy_StartSetTimerAtStep();

void Crow_UpdateF2(ActorF2 *o);
void Enemy49_Update(ActorF2 *o);
s32 Enemy48_TakeHit(ActorF2 *o);
void Enemy_StartHidden(ActorF2 *o);
void Enemy35_Start(ActorF2 *o);
s32 Hit_RollDamage(HitTaker *o, HitterPower *by, HitRow *row, u8 *kind);
void Enemy_StartOnType44(ActorF2 *o);
void Enemy_StepGrowOnType44(ActorF2 *o);
s8 Enemy_AdvanceTracksAndLoop(DrawObjFull *o, f32 speed);
void Enemy_FollowTargetBone(ActorF2 *o);

void Crow_StartCopyF2();
void Enemy_PlayLoopingMotion();
void func_006F3020();
void func_006F4D00();
void func_006F5A10();
void func_006F6510();
void func_006F6830();
void func_006F6BE0();

#endif

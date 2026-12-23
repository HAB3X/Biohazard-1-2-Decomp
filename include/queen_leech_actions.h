/* BOTH GAMES | include > queen_leech_actions.h */
#ifndef QUEEN_LEECH_ACTIONS_H
#define QUEEN_LEECH_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "queen_leech.h"
#include "thing.h"

extern DrawObjFull *gQueenLeechTarget;
extern u8 gQueenLeechRandom;
extern u8 D_006FB900[][8];
extern u8 D_0023AFD8[];
extern u8 D_0023AFE0[8];
extern s16 D_0023AFF0[4];
extern DrawObjFull gPlayers[];
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);
s32 Char2_IsInMotion41(DrawObjFull *o);
f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void QueenLeech_StartMotion(Thing*, s32, u32, f32);
void QueenLeech_ChooseNext(Thing *t, s32 mode);
void QueenLeech_PickRandomAction(Thing *t);
void Actor_ClearTrackRestartMarks(Actor *t);
s32 Enemy_PickTarget(Thing *t, s32 range);
s32 notice_if_run_by_this_machine(
    f32 range, Enemy *t, DrawObjFull *target, s32 b, s32 c);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern DrawObjFull *gQueenLeechAttacker;
extern void (*gHitEffects[])(Enemy *, u8);
void *Enemy_FindAttacker(Thing *t);
s32 Char_ClassifyByteBCD(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);
void Player_ClearFrameCounterD2C(DrawObjFull *o);
void Player_CountHit(DrawObjFull *o);
void QueenLeech_ClearHitKind(Thing *t);
s32 Enemy_AddKnockDown(Thing *t);
extern u8 D_0023AFE8[8];
s8 Actor_AdvanceMotionTracks(DrawObjFull *t, f32 speed);
u16 random_number(s32 n);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void *memset(void *p, s32 c, u32 n);
void Actor_SetTrackRestartMarks(DrawObjFull *t);
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit);
extern s16 gQueenLeechLoop;
extern Enemy *gQueenLeech;
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern void *D_24A000[];
void set_push_wall(s8 kind, DrawObjFull **actor);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void Actor_StartFollowEffect(Thing *t, s8 n);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void Enemy_DecayKnockDown(Thing *t);
void Enemy_ApplyMotionMovement(Enemy *t);
void request_spatial_actor_sound_bank12(DrawObjFull *t, s32 sound, s32 a);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Model_SetBoneAngles(Actor *t, u8 node, s16 *ang);
void Enemy_RunHitReaction(Thing *t, s32 a);
void Hive_SetRoomFlag(s32 kind, s32 flag);
void clear_push_wall(s8 kind);
void Effect_SpawnSurfaceEffectOnFloor(f32 *pos, f32 *scale, s32 kind);
s32 Enemy_TickEverySecond(Thing *t);

#endif

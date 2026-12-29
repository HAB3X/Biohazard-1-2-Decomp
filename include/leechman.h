/* BOTH GAMES | include > leechman.h */
#ifndef LEECHMAN_H
#define LEECHMAN_H

#include "common.h"
#include "enemy_hit.h"
#include "item.h"
#include "object.h"
#include "thing.h"
#include "game_enemies_leechman_types.h"

typedef struct SndOwner SndOwner;


typedef struct {
    f32 speed;
    u8 pad4[8];
} LeechmanSpeed;

typedef struct {
    s16 frames[3];
} ReenterDelays;

extern u8 D_0023A898[8];
extern ReenterDelays D_0023A8A0;
extern ReenterDelays D_0023A8A8;
extern void (*D_006D6F40[])(Thing *t);
extern Vec3 D_006D6FD8;
extern Vec3 D_006D6FE8;
extern Vec3 D_006D6FF8;
extern LeechmanSpeed gEnemySpeeds[];

s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
void Leechman_PlayMotion(Thing *t, s32 motion, f32 start);
void Leechman_StartAction(Thing *t, s32 act, s32 step);
void Leechman_ChooseAction(Thing *t);
void Leechman_ChooseIdleStep(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
s32 Leechman_IsFacingDoor(DrawObjFull *o);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
s16 S16_ClampAbs(s16 v, s16 lim);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
void Enemy_SendChangedMessage(Thing *t, s32 se);
s8 Leechman_FindNearestRoomPoint(DrawObjFull *o, f32 *out);
s32 Enemy_HasTouchedCharacter(Thing *t);
void Attack_StartFromList(SndOwner *owner, s32 id, u8 table);
s8 Room_StartPairCurveOnce(s8 room, s8 other);
void Leechman_SpawnLeechEffects(Thing *t);
s32 Leechman_GetSpawnPoint(f32 *out, u8 room, s8 index);
void Actor_StartDoorModelProgram(void *o, u8 model);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);

void Leechman_RunAction1(Thing *t);
void Leechman_ChaseTarget(Thing *t);
void Leechman_ChaseItem(Thing *t);
void Leechman_ReachItem(Thing *t);
void Leechman_WalkToPoint(Thing *t);
void Leechman_UseSpecialDoorStep(DrawObjFull *o);
void Leechman_StrikeDoor(DrawObjFull *o);
void Leechman_SwipeTarget(Thing *t);
void Leechman_EnterAtPlace(Thing *t);
s32 Leechman_TakeHit(Thing *t);

#endif

/* BOTH GAMES | include > giant_bee.h */
#ifndef GIANT_BEE_H
#define GIANT_BEE_H

#include "common.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_hit.h"
#include "bee_tail.h"

typedef struct {
    s16 x, y, z, w;
} BeeRot4;

typedef struct {
    ThingVec4 *src;
} BeePoseSource;


extern f32 kPointEight;
extern f32 kTwoPi;
extern f32 kMinusOnePointEight;
extern f32 D_00239E5C;
extern f32 D_00239E60;
extern u8 gGiantBeeKnockPairs[8];
extern u8 gGiantBeeWanderTurns[8];
extern void *D_0023B090[];
extern u8 D_0023BFA0[8];
extern u16 gOptionsScenario[];
extern f32 D_0047092C[];
extern BeePoseSource *D_006F4C98[];
extern f32 gGiantBeeHoverHeight[];
extern Vec3 gGiantBeeForwardStep;
extern f32 gGiantBeeTopSpeed[];
extern void (*gGiantBeeActions[])(Thing *t);
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(DrawObjFull *o);
typedef struct SndOwner SndOwner;
void Sound_StartFromBank(SndOwner *owner, s32 id, u8 table);
void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void Char_FindFloor(Actor *o, f32 *p, s32 want);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void GiantBee_CommitMovement(Thing *t);
void Enemy_DecayKnockDown(Thing *t);
void Enemy_AddToHittableList(Thing *t);
void GiantBee_TurnOntoWall(Thing *t);
s32 GiantBee_FindWall(Actor *t, f32 *normal, f32 *point);
/* match: s16 truncates summed angles to 16 bits before calling Angle_Sin16. */
f32 Angle_Sin16(s16 angle);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Enemy_RunKnockbacks();
void GiantBee_Bob(Thing *t, s8 step, s8 idx);
void GiantBee_SetStepTimers(Thing *t);
void GiantBee_MoveInSwoop(Thing *t);
void *memset(void *p, s32 c, u32 n);
u16 random_number(s32 n);
void Enemy_StartReactionTimerAtStep(Thing *t, s32 sub);
void GiantBee_FollowSurfaceEdge(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_FlyOn(Thing *t);
void GiantBee_ChooseHitStep(Thing *t);
/* match: GiantBee_TakeHit passes t->hitStrength in a1 even though GiantBee_StartHitReaction reads parts2[0] from t. */
void GiantBee_StartHitReaction();
s32 Enemy_PickTarget(Thing *t, s32 range);
void Enemy_UpdateTargetRelation();
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut,
                                                                               Vec3 *pointOut, s16 yawOffset, f32 len);
void GiantBee_MoveByMotion(Thing *t);
void GiantBee_TurnTowardTarget(Thing *t);

void GiantBee_Update(Thing *t);
void GiantBee_Init(Thing *t);

void GiantBee_ChangeSurfaceStep(Thing *t);
void GiantBee_WanderInAir(Thing *t);
void GiantBee_SwoopAndBob(Thing *t);
void GiantBee_GlideStopAndGo(Thing *t);
void GiantBee_StingDive(Thing *t);
void GiantBee_DieInAir(Thing *t);
s32 GiantBee_TakeHit(Thing *t);

#endif

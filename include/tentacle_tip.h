/* BOTH GAMES | include > tentacle_tip.h */
#ifndef TENTACLE_TIP_H
#define TENTACLE_TIP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct SndOwner SndOwner;

typedef struct {
    u8 pad0[ENM_VER(0xD00, 0xD18)];
    f32 fallVel[3];     /* 0xD00: horizontal and vertical velocity during a drop or fall */
    u8 attachPlayer;    /* 0xD0C: 1-based player index (0: none) */
    u8 attachNode;      /* 0xD0D: row of gTentacleAttachNodes */
} TentacleTipActor;

typedef struct {
    u8 pad0[2080];
    FlBone *bones[128]; /* 0x820 */
} TentacleModelView;

typedef struct {
    s32 bone;
    Vec3 offset;
} TentacleAttachNode;

typedef struct {
    s32 b[4];
} TentaclePairBones;

extern f32 kTwoPi;
extern void *D_0023ABF8[];
extern Thing *gEnemyList;
extern TentacleAttachNode gTentacleAttachNodes[];
extern TentaclePairBones gTentaclePairBones;
extern void *D_0023ABFC[];
extern ThingVec4 *D_0023AC00[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_003967D8[][15];
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(DrawObjFull *o);
void Enemy_StartRandomAction1Step(Thing *t);
void TentacleTip_ChooseAction(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
f32 Math_SafeSqrt(f32 x);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void TentacleTip_SetStepTimers(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void TentacleTip_StartJumpOrFall(Thing *t, f32 h, f32 v);
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
void *memset(void *p, s32 c, u32 n);
f32 Enemy_GetScale(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void TentacleTip_StartBaseMotion(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void TentacleTip_PlayOrContinueMotion(Thing *t, s32 motion, f32 start);
/* Both games. */
static inline void TentacleTip_SelectMotion(Thing *t, s32 motion, f32 start) {
    TentacleTip_PlayOrContinueMotion(t, motion, start);
}
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

void Attack_StartFromList(SndOwner *owner, s32 id, u8 table);
u8 Player_MashReductionThisFrame(DrawObjFull *o);
s8 Enemy_BothOnUnmarkedFloor(Thing *t);
s32 Char_CannotBeDisturbed(DrawObjFull *o);
s32 Enemy_HasTouchedCharacter(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);

void TentacleTip_Init(Thing *t);
void TentacleTip_LeapAtTarget(Thing *t);
void TentacleTip_ClingAndBite(Thing *t);
void TentacleTip_RecoilAndDie(Thing *t);
void TentacleTip_LeapToItem(Thing *t);
s8 TentacleTip_PickAttachNode(Thing *t);
s8 TentacleTip_FollowAttachNode(Thing *t);
void TentacleTip_SeekItem(Thing *t);
void TentacleTip_FallDead(Thing *t);
void TentacleTip_ClimbOutAndDrop(Thing *t);
void TentacleTip_DropFromCeiling(Thing *t);
void TentacleTip_DropAndEnterRoom(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);

#endif

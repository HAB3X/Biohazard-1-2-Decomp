/* BOTH GAMES | include > scissortail.h */
#ifndef SCISSORTAIL_H
#define SCISSORTAIL_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

typedef struct {
    u8 pad0[ENM_VER(0xBA0, 0xBB8)];
    u32 targetFlags;
} ScissortailTargetView;

typedef struct {
    u8 pad0[ENM_VER(0xD00, 0xD18)];
    f32 surfaceNormal[3];    /* 0xD00 / 0xD18 */
    f32 surfacePoint[3];     /* 0xD0C / 0xD24 */
    f32 alignment[4];        /* 0xD18 / 0xD30 */
    f32 floorY;              /* 0xD28 / 0xD40 */
    s16 savedMotion;         /* 0xD2C / 0xD44: the motion to go back to after turning onto a surface */
    u8 probeIndex;           /* 0xD2E / 0xD46 */
    u8 probeActive;          /* 0xD2F / 0xD47 */
} ScissortailWork;

typedef struct HeadingView HeadingView;
typedef struct HitEnemy HitEnemy;

extern f32 kTinyX;
extern f32 D_00239D30;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern u32 gEventFlags[];
extern Vec3 D_006DE720;
extern Vec3 D_006DE790;
extern Vec3 D_006DE7D0;
extern f32 D_00239D7C;
extern f32 D_00239E14;
extern f32 kTwoPi;
extern s32 gNavNodeCount;
extern u8 gFrameStep;
extern Vec3 D_006DE6C0[];
extern Vec3 D_006DE710;
extern Vec3 D_006DE7A0;
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(DrawObjFull *o);
s32 Scissortail_FindTarget(Thing *t);
void Quat_AlignToAxis(f32 *q, f32 *n, s8 mode);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Scissortail_StartJumpOrFall(Thing *t, f32 h, f32 v);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
f32 Math_SafeSqrt(f32 x);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Enemy_ForgetTargets(Thing *t);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void Scissortail_BuildMatrixAndMove(Thing *t);
void Scissortail_SteerOffSurface(Thing *t);
s16 heading_to_target_aligned(HeadingView *v, f32 *target);
u16 random_number(s32 n);
void Char_BounceHeadingOffWall(Actor *t, f32 *v);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Scissortail_PlayMotion6(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void Scissortail_StartIdle(Thing *t);
void Scissortail_ReactToTarget(Thing *t);
void Scissortail_StartMotion(Thing *t, s32 motion);
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);
s32 Enemy_PickTarget(Thing *t, s32 range);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

f32 Coll_GetFloorHeight(f32 *pos, u8 *kind, s32 want);
void Scissortail_StartMotion8Or9(Thing *t, s8 kind);
void *memset(void *p, s32 c, u32 n);
u8 *Zone_FindContainingPoint(s32 idx, f32 *pos);
void snap_actor_to_support(DrawObjFull *o);

void Scissortail_LaunchOffWall(Thing *t);
void Scissortail_StepSurfaceTurn(Thing *t);
void Scissortail_CheckRoom12Gate(Thing *t);
void Scissortail_PitchToSlope(Thing *t);
void Scissortail_ChooseTargetAction(Thing *t);
void Scissortail_KnockbackAndFall(Thing *t);
void Scissortail_StepBackAndFall(Thing *t);
void Scissortail_WalkRoute(Thing *t);
void Scissortail_TurnAway(Thing *t);
void Scissortail_GoToProbePoint(Thing *t);
void Scissortail_DropInOnTarget(Thing *t);
void Scissortail_LeapInAndLand(Thing *t);
s32 Scissortail_ClingToWall(Thing *t);

extern CardinalPts D_006DE730;
extern CardinalPts D_006DE760;

s16 Scissortail_ProbeNearestWall();

#endif

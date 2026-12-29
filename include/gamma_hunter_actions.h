/* BOTH GAMES | include > gamma_hunter_actions.h */
#ifndef GAMMA_HUNTER_ACTIONS_H
#define GAMMA_HUNTER_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"
#include "game_enemies_gamma_hunter_types.h"

typedef union GammaMotionPair {
    s32 m[2][2];
    u128 q;
} GammaMotionPair;


extern f32 kTwoPi;
extern Vec4f *D_0023AB70[];
extern u8 gFrameStep;
extern Vec3 D_006D6330;
typedef struct {
    f32 s[6][2];
} GammaScaleTable;

extern Vec3 D_006D6340;
extern GammaScaleTable D_006D6360;
extern s32 gNavNodeCount;
extern u16 gOptionsScenario[];
extern GammaMotionPair D_006D62F0;
extern Vec3 D_006D63B0;
extern f32 gEnemySpeeds[][3];

void Actor_SetTrackRestartMarks(DrawObjFull *o);
void GammaHunter_ChooseAction(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void GammaHunter_AlignToFloor(Thing *t, s32 a);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void GammaHunter_StartMoving(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
s32 Enemy_PickTarget(Thing *t, s32 range);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

void GammaHunter_GlideToSavedSpot(Thing *t);
void GammaHunter_IdleCycle(Thing *t);
void GammaHunter_GrabSwallowFront(Thing *t);
void GammaHunter_GrabSwallowJump(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_WalkRoute(Thing *t);
void GammaHunter_ChaseTarget(Thing *t);
void GammaHunter_FinishFall(Thing *t);

extern u8 D_0023A830[8];
extern Vec3 D_006D6320;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 slot);
void Player_ClearFrameCounterD2C(DrawObjFull *o);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Log_NoteHelpfulHit(DrawObjFull *o);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
void *Enemy_FindAttacker(Thing *t);
u16 Enemy_GetPlayerAngleFromFacing(Thing *t, s8 player);

void GammaHunter_CheckWaterEdge(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_StepSwallowPull(Thing *t);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0xD0];
            f32 grav;       /* 0xD0 */
            u8 padD4[ENM_VER(0xD04, 0xD1C) - 0xD4];
            f32 pullVel[3]; /* 0xD04 / 0xD1C */
        };
    };
} GammaBallisticView;


#endif

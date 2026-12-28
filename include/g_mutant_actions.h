/* BOTH GAMES | include > g_mutant_actions.h */
#ifndef G_MUTANT_ACTIONS_H
#define G_MUTANT_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_angles.h"
#include "enemy_knock.h"

/* One key of a joint's scale track: the scale to reach, in how many frames, -1 on the last key. */
typedef struct {
    f32 scale;
    s16 duration;
    s8 last;
    u8 pad7;
} ScaleKey;

/* Which tracks a joint swells by (the first of its three) and its bone. */
typedef struct {
    u8 group;
    u8 joint;
} GMutantJoint;

/* A joint's swelling: X, Y and Z each run along their own track. */
typedef struct {
    s16 frames[3];          /* 0x00: left until the axis reaches its key; [0] also counts the wait before the start */
    u8 stopFlag;            /* 0x06: it was hit: run the hit's track once, then go back to its own */
    u8 stepIdx;             /* 0x07 */
    ScaleKey *key[3];       /* 0x08 */
    f32 scale[3];           /* 0x14 */
    f32 change[3];          /* 0x20: a frame */
    f32 goal[3];            /* 0x2C */
    u8 pad38;
    u8 joint;               /* 0x39 */
    u8 group;               /* 0x3A */
    u8 pad3B;
} GMutantScaleSlot;

typedef struct {
    u8 pad0[0x38];
    f32 pos[3];
    u8 pad44[CHARACTER_SIZE - 0x44];
} GMutantPlayerSlot;

typedef struct {
    u8 setDelay;
    u8 pad1[0x5F];
} GMutantSetDelay;

typedef struct {
    u8 pad0[0x820];
    FlBone *bones[83];      /* 0x820 */
} GMutantModelView;

typedef struct {
    u8 pad0[0x9A];
    s16 rotVelY;
    u8 pad9C[0x11C - 0x9C];
    void *partner;
    u8 pad120[0x13C - 0x120];
    u8 hitStopByte;
    u8 pad13D[0x148 - 0x13D];
    u8 hitFromGeom;
    u8 pad149[0x1E8 - 0x149];
    f32 motionEnd;
    u8 pad1EC[0x1F2 - 0x1EC];
    u16 motionTag;
    u8 pad1F4[VER(0x553, 0x54F) - 0x1F4];
    u8 drawReady;
    u8 pad554[VER(0xC83, 0xC9F) - VER(0x554, 0x550)];
#ifdef VERSION_F2
    s8 narrowTurn;
#else
    u8 narrowTurn;
#endif
    s8 turnSide;
    u8 padC85[VER(0xCE8, 0xD00) - (VER(0xC83, 0xC9F) + 2)];
    u8 swayA;
    u8 padCE9[VER(0xCFC, 0xD14) - VER(0xCE9, 0xD01)];
    u8 swayB;
    u8 padCFD[VER(0xD08, 0xD20) - VER(0xCFD, 0xD15)];
    s32 cueValue;
    u16 *motionSeq;
    s16 timerCur;
    s16 cueTicks;
    s16 burstTicks;
    s16 timerSaved;
    s16 timerReload;
    u8 hitSide;
    u8 padD1B[6];
    u8 cueMask;
    u8 padD22;
    u8 patRow;
    u8 patCol;
    u8 scaleGroup;
    u8 hitPlayerIdx;
    u8 motionCycle;
    u8 padD28;
    u8 hitCountA;
    u8 hitCountB;
    u8 seenFlag;
    u8 attackByte;
    u8 hitPendingClear;
} GMutantActor;

extern u8 gFrameStep;
extern s16 gLoopIndex;
extern f32 D_0023BF20;
extern void *gGMutantAttacker;
extern void *gGMutantTarget;
extern s8 D_0023BF2C;
extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern u8 gGMutantFlinchMotionsSide1[8];
extern u8 gGMutantFlinchMotionsSide2[8];
extern u8 D_0023ACF8[8];
extern s16 D_0023AD00[4];
extern s16 D_249D38[4];
extern u8 D_0023AD08[8];
extern u8 gEnemySetTimer[];
extern GMutantPlayerSlot gPlayers[];
extern u16 D_006E0650[];
extern u16 D_006E065E[];
extern u16 D_006E0670[];
extern u16 D_006E0680[];
extern u16 D_006E0688[];
extern Vec4f **D_006F4CF4[];
extern void (*gHitEffects[])(Thing *, u8);
extern GMutantScaleSlot gGMutantJointScales[];
extern GMutantJoint gGMutantScaleJoints[22];
extern s8 gGMutantScaleDelays[22];
extern ScaleKey *D_006DF170[15];
extern EnemySet gEnemySets[];
extern GMutantSetDelay D_0071A060[];

s32 Enemy_ApplyHitDamage(Thing *t, void *who, s16 max);
void Player_ClearFrameCounterD2C(DrawObjFull *who);
void Shot_CreateSilent(
    DrawObjFull *t, f32 *mtx, f32 *preset, s16 *rot, s32 a, s32 b);
void effect_family_noop();
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 Math_SafeSqrt(f32 x);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Geom_PitchAndHeadingTo();
void Enemy_StartKind34Action();
#ifdef VERSION_F2
/* File 2's own copy of Enemy_TurnTowardPos. */
s32 Enemy_TurnTowardPosF2(Thing *t, SeePos *goal, s32 step, u16 a, s8 b);
void Actor_ClearTrackRestartMarks(Actor *o);
#endif
s32 GMutant_CanAct(Thing *t);
s32 GMutant_SyncSecondTrack(Thing *t, s32 a);
void GMutant_ChooseNext(Thing *t);
void GMutant_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void GMutant_RunHitEffect(Thing *t);
/* match: declared s32 so G-Mutant checks v0 without an 8-bit sign-extension. */
s32 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c);
void Knockback_StartRandomPair(u8 *tbl, Knock *slots);
s16 Enemy_HoldTargetForRandomFrames(Thing *t);
void *memset(void *p, s32 c, u32 n);
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
s32 Enemy_TurnTowardPos(
    Thing *t, SeePos *goal, s32 step, u16 a, s8 b);
void Player_CountHit(DrawObjFull *o);
/* match: declared u32 so G-Mutant comparisons use sltu without a 16-bit mask. */
u32 Enemy_BearingToPlayer();
u32 return_geometric_target_bearing_relative();
s16 Enemy_RollWaitByDifficulty(Thing *t, u8 a);
void GMutant_StartFollowPattern(Thing *t);
void GMutant_StartNextPatternStep(Thing *t);
void set_flag28_only_for_scenario23();
s32 Enemy_IsRunByThisMachine(Thing *t);
s32 GMutant_IsInDeathRouteStep(Thing *t);
void *Enemy_FindAttacker(Thing *t);
s32 Enemy_IsInView(Actor *t, f32 *pos, u32 ang);
s32 Enemy_PickTarget(Thing *t, s32 range);
s8 Actor_AdvanceMotionTracks(DrawObjFull *t, f32 speed);

void GMutant_Init(Thing *t);
void GMutant_WalkAlongRoute(Thing *t);
void GMutant_HeavyHitSequence(Thing *t);
void GMutant_StaggerSequence(Thing *t);
void GMutant_DeathSequence(Thing *t);
void GMutant_ChaseAlongRoute(Thing *t);
void GMutant_TakeHit(Thing *t);
void GMutant_RunPendingCues(Thing *t);

#endif

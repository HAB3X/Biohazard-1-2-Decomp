/* FILE 1 ONLY | include > dog_f1.h */
#ifndef DOG_F1_H
#define DOG_F1_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"
#include "vu0.h"

#define DOG_FLIGHT_FRAMES 18.0f /* the length of the animation of a dog knocked through the air */
#define DOG_LANDING_FRAMES 14   /* the length of its landing, and the shortest a fall may take */

typedef struct {
    u8 pad0[0x828];
    Mat44 *jointMtx;
} DogModelBones;

typedef struct {
    u8 pad0[ENM(0xCD8)];
    u8 knockBuf[0x34];
    f32 recoilVel[3];   /* 0xD0C */
} DogRecoilView;

extern f32 D_00239E14;
extern f32 kTwoPi;
extern u8 gDogKnockbackPairs[8];
extern u8 gFrameStep;
extern u8 gEnemySetTimer[];
extern Vec3 gDogBiteOffset;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
void Dog_ChooseNextAction();
void Player_ClearFrameCounterD2C(DrawObjFull *o);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Enemy_ForgetTargets(Thing *t);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Log_NoteHelpfulHit(DrawObjFull *o);
u16 random_number(s32 n);
void Enemy_StartSetTimer(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_StartDown(Thing *t);
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 blend);
s8 Enemy_BothOnUnmarkedFloor(Thing *t);
s32 Enemy_NoticesCharacter(
    Thing *t, DrawObjFull *target, u32 cone, s32 mode, f32 dist);
void *Enemy_FindAttacker(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);
u16 Enemy_GetAngleFromPlayer(Actor *t, s8 player);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

f32 flAbs(f32 x);
void Dog_PickIdleStep(Thing *t);
void Dog_StartStepTimers(Thing *t);
s32 Enemy_ChooseAnswerToTarget(Thing *t, s32 range, s32 a, f32 far);

void Dog_BiteHeldTarget(Thing *t);
void Dog_StepBallisticRecoil(Thing *t);
void Dog_LieDownAndTwitch();
void Dog_ChooseTargetAction(Thing *t);
s32 Dog_TakeHit(Thing *t);

#endif

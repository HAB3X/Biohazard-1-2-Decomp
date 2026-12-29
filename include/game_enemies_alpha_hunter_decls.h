/* BOTH GAMES | include > game_enemies_alpha_hunter_decls.h */
#ifndef GAME_ENEMIES_ALPHA_HUNTER_DECLS_H
#define GAME_ENEMIES_ALPHA_HUNTER_DECLS_H

#include "common.h"
#include "game_enemies_alpha_hunter_file_types.h"
#include "thing.h"
#include "actord.h"

void AlphaHunter_EaseAimBack(ActorD *a);
s16 AlphaHunter_GetTurnToTarget(ActorD *a, void *target);

/* The step tables. File 2's (F2) are typed by its own enemy record. */
extern void (*gAlphaHunterAttackStepsF2[])(ActorD *a);
extern void (*gAlphaHunterHurtStepsF2[])(ActorD *a);
extern void (*gAlphaHunterHiddenStepsF2[])(ActorD *a);
extern void (*gAlphaHunterDownStepsF2[])(ActorD *a);
extern void (*gAlphaHunterHurtSteps[])(Thing *t);
extern void (*gAlphaHunterDownSteps[])(Thing *t);
extern void (*gAlphaHunterAttackSteps[])(Thing *t);
extern void (*gAlphaHunterEntranceSteps[])(Thing *t);
extern void (*gAlphaHunterHiddenSteps[])(Thing *t);
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s16 step);
extern void (*gAlphaHunterResetSteps)(Thing *t);
void Effect_SpawnCeilingDebris();
void AlphaHunter_SetStepTimers(Thing *t);
void AlphaHunter_ChangeMotionNoBlendF2();
extern f32 kTwoPi;
void AlphaHunter_LeanWithFloor();
extern u8 gEnemySetsStartDelay[];
extern void (*gAlphaHunterResetStepsF2[2])(ActorD *a);
extern void (*gAlphaHunterMoveSteps[])(Thing *t);  /* the steps of action 1 */
extern void (*gAlphaHunterMoveSteps[])(Thing *t);
extern s16 gHunterAppearTimes[];
extern void (*gAlphaHunterActions[])(Thing *t);  /* its actions */
extern u8 D_006DAE10[];
s32 AlphaHunter_TakeHit(Thing *t);
void Enemy_SendScenarioMessageOnce(Thing *t, s32 n);
extern void *D_0023AB1C[];               /* its shadow */
extern void *D_0023AB20[];               /* where it can be hit */
extern u8 gHunterDownMotions[8];                  /* the down motion by side */
extern u8 gHunterHiddenMotions[8];                  /* the hidden motion by entrance */

extern HunterPoseSource *gHunterPoseSources[];

extern f32 gHunterHopGravity;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

#ifdef VERSION_F2
/* File 2's hit check, as AlphaHunter_TakeHit is File 1's. */
s32 AlphaHunter_TakeHit(Thing *t);
#include "actord.h"
void AlphaHunter_ApplyAimTurns(ActorD *a);
#endif

#endif

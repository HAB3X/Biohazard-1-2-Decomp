/* BOTH GAMES | include > game_enemies_alpha_hunter_decls.h */
#ifndef GAME_ENEMIES_ALPHA_HUNTER_DECLS_H
#define GAME_ENEMIES_ALPHA_HUNTER_DECLS_H

#include "common.h"
#include "game_enemies_alpha_hunter_file_types.h"
#include "thing.h"
#include "actord.h"

void AlphaHunter_EaseAimBack(ActorD *a);
s16 AlphaHunter_GetTurnToTarget(ActorD *a, void *target);

extern void (*jtbl_006DAEB0[])(Thing *t);
extern void (*jtbl_006DAEE0[])(Thing *t);
extern void (*jtbl_006DAE90[])(Thing *t);
extern void (*jtbl_006DAF30[])(Thing *t);
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s16 step);
extern u8 D_0071A04E[];
extern void (*jtbl_23AB48)(Thing *t);
extern void (*jtbl_006DAF00[])(Thing *t);
void Effect_SpawnCeilingDebris();
void AlphaHunter_SetStepTimers(Thing *t);
void AlphaHunter_ChangeMotionNoBlendF2();
extern f32 kTwoPi;
void func_005F1A50(ActorD *a, s32 x, s32 y);
extern u8 gEnemySetsStartDelay[];
extern void (*jtbl_0071CEE0[])(ActorD *a);
extern void (*jtbl_0071CF00[])(ActorD *a);
extern void (*jtbl_0071CF70[])(ActorD *a);
extern void (*jtbl_249B48[2])(ActorD *a);
extern void (*D_006DAE50[])(Thing *t);  /* the steps of action 1 */
extern void (*D_0071CEB0[])(Thing *t);
extern void (*jtbl_0071CF50[])(ActorD *a);
extern s16 D_0071CFD0[];
extern void (*D_006DAE20[])(Thing *t);  /* its actions */
extern u8 D_006DAE10[];
s32 AlphaHunter_TakeHit(Thing *t);
void Enemy_SendScenarioMessageOnce(Thing *t, s32 n);
extern void *D_0023AB1C[];               /* its shadow */
extern void *D_0023AB20[];               /* where it can be hit */
extern u8 D_23BEB0[8];                  /* the down motion by side */
extern u8 D_23BEB8[8];                  /* the hidden motion by entrance */
extern u8 D_0071A052[];               /* the room byte of gEnemySets[0] (rows of 0x60) */

extern HunterPoseSource *gHunterPoseSources[];

extern f32 D_00239E3C;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

#ifdef VERSION_F2
/* File 2's hit check, as AlphaHunter_TakeHit is File 1's (still assembly). */
s32 AlphaHunter_TakeHit(Thing *t);
#include "actord.h"
void AlphaHunter_ApplyAimTurns(ActorD *a);
#endif

#endif

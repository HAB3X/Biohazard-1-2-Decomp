/* BOTH GAMES | include > severed_arms.h */
#ifndef SEVERED_ARMS_H
#define SEVERED_ARMS_H

#include "common.h"
#include "enemy_hit.h"
#include "gamedecl.h"

typedef struct {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[0xD34];
#else
    u8 pad0[0xD1C];
#endif
    u8 hitSlots[0x28];  /* 0xD1C / 0xD34: two 20-byte knockback slots */
} SeveredArmsKnocks;

/* match: declared with 2 entries (8 bytes) so that it is addressed through gp, as in the original; its real length is
   not known. */
extern void (*gSeveredArmsAttackSteps[2])(Thing *t);
extern void (*gSeveredArmsHurtSteps[2])(Thing *t);
extern void (*gSeveredArmsDeadSteps[2])(Thing *t);
extern void (*gSeveredArmsPutAwaySteps[2])(Thing *t);
extern u8 gSeveredArmsShakes[8];
extern void (*gSeveredArmsIdlePieces[2])(Thing *t);
extern void (*gSeveredArmsWaitPieces[2])(Thing *t);
extern u8 gFrameStep;
extern void (*gSeveredArmsReachPieces[])(Thing *t);

/* match: empty parameter list accepts Thing * while agreeing with player_3.c. */
void Actor_SetTrackRestartMarks();
void SeveredArms_StartAction(Thing *t, s32 a, s32 b);
void SeveredArms_SetMotion(Thing *t, s32 motion);
s32 Enemy_PickTarget(Thing *t, s32 range);
void SeveredArms_StartDeadAction(Thing *t);
s32 SeveredArms_StartHurtAction(Thing *t);

s32 SeveredArms_TakeHit(Thing *t, s32 unused);

#endif

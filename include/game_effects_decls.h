/* BOTH GAMES | include > game_effects_decls.h */
#ifndef GAME_EFFECTS_DECLS_H
#define GAME_EFFECTS_DECLS_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "effect.h"

void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);
void Effect_ShowFromMask(Obj250L *p);
void Effect_SpawnInZone(const f32 *at);
void Effect_SpawnPlayerFollowers(DrawObjFull *player);
void Effect_StartOwnerEffect(void *owner, s32 mode);
void Effect_UpdateThenFadeOnEventFlag(Obj250L *e);
void Effect_UpdateTrailAfterParent(Obj250L *e);
void Effect_WaitThenStart(Obj250L *e);
void Char_StartLightPulse(Actor *a, s32 flags);
void play_bank_12_sound_when_tagged(Thing *t, s32 a, s32 b);

extern s8 gPulseFramesLeft[];
extern u8 gPulseColour[];
extern Vec3 *gDelayedShotPlaces[2];
extern u8 gDelayedShotCounts[8];
extern f32 gJointEffectHeights[];        /* per character: two heights */
extern f32 gPlayerFallStartHeight[4];
Obj250L *Effect_SpawnSurfaceEffect(DrawObjFull *owner, s32 kind, f32 *ofs);
extern Vec3 gBlastPlaces[];
extern s32 gBlastSounds[];
extern Vec3 *gShotPlaces[];
extern s16 gBlastTurns[4];
extern u8 gShotPlaceCounts[8];
extern void (*gOwnerEffectSteps[])(Obj250L *e);
extern void (*gSparkSteps[])(Obj250L *e);
extern u32 gGlobalFlags[];        /* flags */
extern s8 gOwnerEffectRoomHeights[];         /* per room: the height of the effect that follows its owner (0: none) */
extern f32 D_00239D44;
extern s32 D_006D81E0[];
extern void *D_006D81E4[];
extern f32 D_00239DA4;
s32 Char_BleedingGivesOffEffect(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
extern Vec3 gOwnerJointOffset;
extern Vec3 gOwnerJointOffset; /* File 2's copy of gOwnerJointOffset */
extern f32 D_00239DB0;
extern u8 gEffectFirstDefinition[];
extern s8 gEffectVariantCounts[];
extern f32 D_0048BE14[4];
extern u8 *D_0036396C[];        /* match: one pointer; declared as an array so it is not gp-addressed */
extern s8 gSplashBoneSets[4][2];     /* per kind: its first SplashBone, how many */
extern f32 D_006D8580[][3];
extern u16 D_0048AEAA[];

#ifdef VERSION_F2
void Effect_RunOwnerEffectStep(Obj250L *e);
#endif

extern u8 gEffectMasks[];

#endif

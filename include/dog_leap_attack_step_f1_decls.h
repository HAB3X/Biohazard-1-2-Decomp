/* FILE 1 ONLY | include > dog_leap_attack_step_f1_decls.h */
#ifndef DOG_LEAP_ATTACK_STEP_F1_DECLS_H
#define DOG_LEAP_ATTACK_STEP_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct SndOwner SndOwner;

extern Vec3 gDogBounceOffset;
extern u8 gFrameStep;
void Dog_ChangeMotion(Thing *t, s32 motion, f32 blend);
void Attack_StartFromList(SndOwner *owner, s32 id, u8 table);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 Enemy_HasTouchedCharacter(Thing *t);
void Dog_StartAction(Thing *t, s32 act, s32 step);
#endif

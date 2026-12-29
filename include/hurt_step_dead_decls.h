/* BOTH GAMES | include > hurt_step_dead_decls.h */
#ifndef HURT_STEP_DEAD_DECLS_H
#define HURT_STEP_DEAD_DECLS_H

#include "common.h"
#include "motion_ref.h"

extern MotRef gCryStepMotion[];
extern MotRef gHitTurnAwayMotions[];
extern MotRef gHitThenDieMotions[];
extern MotRef gHitByOwnerMotions[];
extern MotRef gHitThenDieMotionsB[];
void Char_SendUpdate(DrawObjFull *o, u8 kind);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void Effect_HitOnRandomBodyPart();
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);

#endif

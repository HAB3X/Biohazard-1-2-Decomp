/* BOTH GAMES | include > action_three_dispatch_f1_decls.h */
#ifndef ACTION_THREE_DISPATCH_F1_DECLS_H
#define ACTION_THREE_DISPATCH_F1_DECLS_H

#include "common.h"
#include "thing.h"

s32 is_locally_controlled_actor(DrawObjFull *o);
s32 func_00596850(DrawObjFull *o);
void Actor_StartDead(DrawObjFull *o);
void Char_RestoreBaseMotion(DrawObjFull *o);
void Char_StepGetUp(DrawObjFull *o);
void Char_StepFallAndKnockDown(DrawObjFull *o);
void Char_StepDoorHit(DrawObjFull *o);
void tick_secondary_three_motion_30C(DrawObjFull *o);
void Actor_StepFall(DrawObjFull *o);
void Char_StepShoved(DrawObjFull *o);
void Char_StepBlownAway(DrawObjFull *o);
void Actor_StepHitTurnAway(DrawObjFull *o);
void Actor_StepHitByOwner(DrawObjFull *o);
void Actor_StepHitThenDie(DrawObjFull *o);
void hurt_three_second_forwards_to_ballistic(void *o);
void Char_StepSideDrop(DrawObjFull *o);
void Actor_StepHitThenDieB(DrawObjFull *o);
void Actor_StepKnockdownByHitter(DrawObjFull *o);
void hurt_three_forwards_to_ballistic(void *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *t);
#endif

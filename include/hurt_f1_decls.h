/* BOTH GAMES | include > hurt_f1_decls.h */
#ifndef HURT_F1_DECLS_H
#define HURT_F1_DECLS_H

#include "common.h"
#include "motion_ref.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void request_random_actor_sound_variant(DrawObjFull *o);
void Effect_RecordHeight(Actor *o);

#endif

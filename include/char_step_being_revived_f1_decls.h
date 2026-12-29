/* FILE 1 ONLY | include > char_step_being_revived_f1_decls.h */
#ifndef CHAR_STEP_BEING_REVIVED_F1_DECLS_H
#define CHAR_STEP_BEING_REVIVED_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "hurt_decls.h"

extern u16 D_0038968C[];
DrawObjFull * Char_GetLinked(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *t);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
#endif

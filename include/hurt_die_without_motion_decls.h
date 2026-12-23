/* BOTH GAMES | include > hurt_die_without_motion_decls.h */
#ifndef HURT_DIE_WITHOUT_MOTION_DECLS_H
#define HURT_DIE_WITHOUT_MOTION_DECLS_H

#include "common.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

#endif

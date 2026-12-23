/* BOTH GAMES | include > floor_effects_and_bone_points_decls.h */
#ifndef FLOOR_EFFECTS_AND_BONE_POINTS_DECLS_H
#define FLOOR_EFFECTS_AND_BONE_POINTS_DECLS_H

#include "common.h"
#include "effect.h"

extern Vec3 D_006D7DF0;
extern s16 D_006D7D08[][2];
extern s16 D_006D7D0A[][2];
void Camera_AskForKind5View(s16 a, u8 b, s16 c, f32 d);
s32 test_actor_below_surface_type81_query(DrawObjFull *o);
void tick_surface_mark(Obj250L *e);
void request_bank2_sound_remapped(f32 *pos, s32 a);

#endif

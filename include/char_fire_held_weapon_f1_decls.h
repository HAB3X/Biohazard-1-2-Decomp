/* FILE 1 ONLY | include > char_fire_held_weapon_f1_decls.h */
#ifndef CHAR_FIRE_HELD_WEAPON_F1_DECLS_H
#define CHAR_FIRE_HELD_WEAPON_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

extern f32 D_00239E94; /* a quarter turn back */
extern f32 gQuarterTurn; /* a quarter turn */
void construct_positioned_dual_pool_transient(Thing *t, f32 *pos);
void Effect_SpawnContactStyle(Obj250L *o, Mat44 *m, f32 *pos, s32 style);
void Effect_StartLocalFlight(void *owner, f32 *m, s32 style);
#endif

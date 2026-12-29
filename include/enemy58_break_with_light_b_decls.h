/* BOTH GAMES | include > enemy58_break_with_light_b_decls.h */
#ifndef ENEMY58_BREAK_WITH_LIGHT_B_DECLS_H
#define ENEMY58_BREAK_WITH_LIGHT_B_DECLS_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "game_enemies_type_58_decls.h"
#include "enums/act_type_58.h"

void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 a);
void Attack_StartFromList();
#ifdef VERSION_F2
#include "shot.h"
void *Enemy_FindAttacker(Thing *t);
struct Shot *Shot_CreateAt(DrawObjFull *owner, Mat44 *m, Vec3 *pos, u8 kind);
#endif

#endif

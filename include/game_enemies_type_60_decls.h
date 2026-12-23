/* BOTH GAMES | include > game_enemies_type_60_decls.h */
#ifndef GAME_ENEMIES_TYPE_60_DECLS_H
#define GAME_ENEMIES_TYPE_60_DECLS_H

#include "common.h"
#include "thing.h"

void Enemy60_SetStepTimers(Thing *t);
extern void (*D_00708460[])(Thing *);
void Enemy60_StartAction(Thing *t, s32 a, s32 b);
extern void (*D_0023B390[2])(Thing *t);
extern void (*D_0023B398[2])(Thing *t);
extern void (*D_0023B394[2])(Thing *t);
void construct_actor_surface_tagged_orange(Thing *t, f32 *pos);

#endif

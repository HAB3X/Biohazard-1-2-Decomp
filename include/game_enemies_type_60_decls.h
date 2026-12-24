/* BOTH GAMES | include > game_enemies_type_60_decls.h */
#ifndef GAME_ENEMIES_TYPE_60_DECLS_H
#define GAME_ENEMIES_TYPE_60_DECLS_H

#include "common.h"
#include "thing.h"

void Enemy60_SetStepTimers(Thing *t);
extern void (*gEnemy60Actions[])(Thing *);
void Enemy60_StartAction(Thing *t, s32 a, s32 b);
extern void (*gEnemy60WaitSteps[2])(Thing *t);
extern void (*gEnemy60HiddenSteps[2])(Thing *t);
extern void (*gEnemy60AppearSteps[2])(Thing *t);
void construct_actor_surface_tagged_orange(Thing *t, f32 *pos);

#endif

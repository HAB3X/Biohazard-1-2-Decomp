/* FILE 1 ONLY | include > enemy_set_run_route_steps_f1_decls.h */
#ifndef ENEMY_SET_RUN_ROUTE_STEPS_F1_DECLS_H
#define ENEMY_SET_RUN_ROUTE_STEPS_F1_DECLS_H

#include "common.h"
#include "enemy.h"
#include "enemy_set_route_work.h"

extern s8 D_0048BF88[];
extern u8 gEnemySetTimer[];
s8 EnemySet_Respawns(EnemySet *set);
s8 EnemySet_DeadRespawnsNoTimer(EnemySet *set);
void EnemySet_MoveAndTell(EnemySet *set, f32 *pos);
void EnemySet_PlaceOnRoute(EnemySet *set, EnemySetRouteWork *work);
/* match: the last numbers are handed over cut to their size, as the original does (the function takes whole words). */
void EnemySet_StartRouteWork(EnemySet *set, EnemySetRouteWork *work, s16 hp, u8 dead, s8 *nodes, u8 at);

#endif

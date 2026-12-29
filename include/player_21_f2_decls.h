/* FILE 2 ONLY | include > player_21_f2_decls.h */
#ifndef PLAYER_21_F2_DECLS_H
#define PLAYER_21_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"

extern EnemySet gEnemySets[];
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);

#endif

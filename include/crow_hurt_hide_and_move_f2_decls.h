/* FILE 2 ONLY | include > crow_hurt_hide_and_move_f2_decls.h */
#ifndef CROW_HURT_HIDE_AND_MOVE_F2_DECLS_H
#define CROW_HURT_HIDE_AND_MOVE_F2_DECLS_H

#include "common.h"
#include "enemy.h"
#include "actor_f2.h"

void Enemy_SetFullColour(ActorF2 *a);
extern EnemySet gEnemySets[];
extern void (*jtbl_249820[1])(Thing *t); /* the steps of the crow's action 10, in main's small data */

#endif

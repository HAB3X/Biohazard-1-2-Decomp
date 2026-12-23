/* FILE 2 ONLY | include > enemy_targeting_f2.h */
/* File 2's own targeting functions, as Enemy_PickTarget (targeting.c) calls them. */
#ifndef ENEMY_TARGETING_F2_H
#define ENEMY_TARGETING_F2_H

#include "common.h"

/* match: declared without parameters, like Enemy_PickBestPlayer in targeting.c, so that Enemy_PickTarget passes its
   range as it is. Defined in targeting_f2.c. */
void Enemy_PickEnemyTarget();

#endif

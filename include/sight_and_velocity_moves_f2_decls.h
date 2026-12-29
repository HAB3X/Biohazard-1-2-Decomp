/* FILE 2 ONLY | include > sight_and_velocity_moves_f2_decls.h */
#ifndef SIGHT_AND_VELOCITY_MOVES_F2_DECLS_H
#define SIGHT_AND_VELOCITY_MOVES_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"

void Actor_CheckSpecialFloor(ActorF2 *a);
void Enemy44_ChooseNextStep(ActorF2 *a);
void Enemy44_SetAction(ActorF2 *a, u8 act, u8 step);

#endif

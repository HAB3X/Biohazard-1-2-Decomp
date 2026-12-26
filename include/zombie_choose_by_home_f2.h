/* FILE 2 ONLY | include > zombie_choose_by_home_f2.h */
#ifndef ZOMBIE_CHOOSE_BY_HOME_F2_H
#define ZOMBIE_CHOOSE_BY_HOME_F2_H

#include "common.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "enemy_attack_steps_f2.h"
#include "enums/act_zombie.h"



void Zombie_SetWait();
void Enemy_SetEventCode();
f32 Math_SafeSqrt(f32);

void Zombie_ChooseStepByHomeDistance(ActorF2 *t);

#endif

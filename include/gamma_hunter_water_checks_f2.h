/* FILE 2 ONLY | include > gamma_hunter_water_checks_f2.h */
#ifndef GAMMA_HUNTER_WATER_CHECKS_F2_H
#define GAMMA_HUNTER_WATER_CHECKS_F2_H

#include "common.h"
#include "actor_f2.h"

extern u8 gFrameStep;

void GammaHunter_StartAction();
s8 test_actor_target_floor_bit_clear();
s32 Coll_IsBlockedOnGrid0();
u16 random_number(s32 n);
f32 flAbs(f32 x);

s32 GammaHunter_TryStepByWater(ActorF2 *o);

#endif

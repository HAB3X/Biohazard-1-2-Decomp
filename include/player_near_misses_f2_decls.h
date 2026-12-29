/* FILE 2 ONLY | include > player_near_misses_f2_decls.h */
#ifndef PLAYER_NEAR_MISSES_F2_DECLS_H
#define PLAYER_NEAR_MISSES_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"

extern ActorF2 *gEnemy41Target;
s32 Enemy_NoticeBrainTargetB(ActorF2 *a, s32 x, f32 y);
void Enemy41_PickSpottedActionB(ActorF2 *a);
void Thanatos_PickAttackSecondCopy(ActorF2 *a);
void Enemy41_SendEverySecond(ActorF2 *a);

#endif

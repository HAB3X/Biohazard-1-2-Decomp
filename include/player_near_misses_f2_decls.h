/* BOTH GAMES | include > player_near_misses_f2_decls.h */
#ifndef PLAYER_NEAR_MISSES_F2_DECLS_H
#define PLAYER_NEAR_MISSES_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"

extern ActorF2 *D_24B2C4;
s32 Enemy_NoticeBrainTargetB(ActorF2 *a, s32 x, f32 y);
void func_007086A0(ActorF2 *a);
void Thanatos_PickAttackSecondCopy(ActorF2 *a);
void Npc_TickLoopTimer(ActorF2 *a);

#endif

/* FILE 2 ONLY | include > player_20_f2_decls.h */
#ifndef PLAYER_20_F2_DECLS_H
#define PLAYER_20_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "actord.h"

void reroll_actor_step(ActorD *a);
void Actor_ChangeMotionSlow(ActorD *a, s32 motion, f32 start);
/* match: the original passes these callees an argument register it did not set (a third value in a2, the character
slot in a1), so they are declared without a prototype. */
void Enemy_SendChangedMessage();
s32 Enemy_CheckDeathOrHit(ActorF2*);
s8 Enemy44_AnswerNearestPlayer(ActorF2 *a);
void Enemy44_SetStepTimer(ActorF2 *a);
s32 get_first_room_owner(s32 room);

#endif

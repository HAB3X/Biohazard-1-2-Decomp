/* BOTH GAMES | include > player_9_f2_decls.h */
#ifndef PLAYER_9_F2_DECLS_H
#define PLAYER_9_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"

extern SpeedRow gEnemySpeeds[];
extern u16 gOptionsRoom[];
void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void Enemy_ChangeShape(ActorF2 *o, u8 shape);
void hand_actor_over_to_target(ActorF2 *a);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Enemy_UpdateRouteGoal();
s32 get_first_room_owner(s32 room);
void Enemy_PlaceFourOfKind63(ActorF2 *a);
s8 Enemy_CountActiveKind3F(ActorF2 *a);
void Npc_PickRouteSpot(ActorF2 *a, s32 node, s32 slot);
void func_00701600(ActorF2 *a, f32 *pos, s32 x);
void func_00707800(ActorF2 *a, f32 *pos, s32 x);
s8 Boss_NearestMarkerLine(ActorF2 *a, f32 *x);

#endif

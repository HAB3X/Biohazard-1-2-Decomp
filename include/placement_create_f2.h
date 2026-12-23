/* FILE 2 ONLY | include > placement_create_f2.h */
#ifndef PLACEMENT_CREATE_F2_H
#define PLACEMENT_CREATE_F2_H

#include "common.h"
#include "enemy.h"
#include "thing.h"

extern u16 D_490C10[]; /* the enemy types that go from room to room */
extern u8 D_00720030[]; /* per room: how many enemy sets it has */
extern u8 D_007200B0[]; /* per room: the first */

Thing *Enemy_Alloc(s32 back);
void Enemy_LoadAssets(u8 n, u8 slot, u8 type, u8 def, s32 shared);
void Enemy_HideByType(Thing *t);
void Enemy_SetUpFromSet(Thing *t, EnemySet *e);
void Enemy_LoadTargetPriorities(Thing *t);
void load_enemy_type_sounds(u8 *types);
s32 Enemy_IsTypeAllowed(s32 id);
s32 Actor_InViewRoomGroup(u8 *actor);
void Actor_DrawByKind();

#endif

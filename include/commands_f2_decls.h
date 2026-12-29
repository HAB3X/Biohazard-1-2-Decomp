/* FILE 2 ONLY | include > commands_f2_decls.h */
#ifndef COMMANDS_F2_DECLS_H
#define COMMANDS_F2_DECLS_H

#include "common.h"
#include "npc.h"
#include "enemy.h"
#include "object.h"

extern DrawObjFull gPlayers[];
extern Npc *gNpcList;
extern DrawObjFull *gEnemyList;
extern EnemySet gEnemySets[];

f32 Char_GetDistance(DrawObjFull *o, f32 *pos);

#ifdef NON_MATCHING

void Switch_PlaceById(u8 a, s32 b);
void func_34A530(f32 radius, f32 *pos, u16 yaw);
void Npc_SendActionToOthers(Npc *o, u8 kind);
f32 Char_GetFloorDistance(DrawObjFull *a, f32 *to);
#endif

#endif

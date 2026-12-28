/* FILE 1 ONLY | include > npc_door_f1.h */
#ifndef NPC_DOOR_F1_H
#define NPC_DOOR_F1_H

/* File 1 doorway and room-transition follow helper for NPCs. */

#include "npc.h"

s32 read_zone_link_endpoint(u8 id, u8 *kind, u8 *room, u8 *bit);
s32 Npc_IsRecordModelLoaded(s32 i, s32 scenario);
s32 Room_NodeNamesNeighbour(s8 from, s8 id);
s32 Char_FindPosePlace(u8 id, DrawObjFull *o, f32 *pos, s32 *angle, u8 side);
void queue_pair_actor_message(u8 id, s32 b, s32 c);
void Npc_QueueTransitionMessage(Npc *n, u8 kind);
void func_00347240(f32 a, f32 *pos, u16 b);
s32 Npc_FollowThroughDoor(Npc *n);

#endif

/* FILE 2 ONLY | game > rooms > nearest_route_node_f2.c */
/* Two route node searches File 2 adds: the nearest node that can be seen, and the nearest node facing a heading. A
   route node is one of the marked points a room has for finding a way across it (characters and enemies walk from
   node to node). Both call Nav_NearestNodeFiltered (game/rooms/rooms.c) with one of its choice marks;
   Npc_FindWayToPlayer calls them. */

#include "common.h"
#include "actor_steps_f2.h"

/* The route node nearest pos (in group, unless negative) that can be seen from pos: Nav_NearestNodeFiltered with
   choice mark 2 ("must be in sight"). Out: the node's number. */
s32 Nav_NearestVisibleNode(const f32 *pos, s32 group) {
    return Nav_NearestNodeFiltered(pos, group, 0, 2);
}

/* The route node nearest pos (in group, unless negative), preferring one within 45 degrees of heading ang (0x10000 is
   a full turn): Nav_NearestNodeFiltered with choice mark 1 ("facing"). Out: the node's number. */
s32 Nav_NearestNodeFacing(const f32 *pos, s32 group, s32 ang) {
    return Nav_NearestNodeFiltered(pos, group, ang, 1);
}

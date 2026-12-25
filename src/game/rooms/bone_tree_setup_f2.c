/* FILE 2 ONLY | game > rooms > bone_tree_setup_f2.c */
/* Two route node searches File 2 adds: the nearest node that can be seen, and the nearest node facing a heading. A
   route node is one of the marked points a room has for finding a way across it (characters and enemies walk from
   node to node). Both call Nav_NearestNodeFiltered (game/rooms/rooms.c) with one of its choice marks; nothing in C
   calls them: only the code at 0x006F9420 does (not in C yet; who it serves is not worked out yet).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_steps_f2.h"

/* The route node nearest pos (in group, unless negative) that can be seen from pos: Nav_NearestNodeFiltered with
   choice mark 2 ("must be in sight"). The code at 0x006F9420 (not in C yet) calls it when it looks for a way across
   the room. Out: the node's number.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Nav_NearestVisibleNode(const f32 *pos, s32 group) {
    return Nav_NearestNodeFiltered(pos, group, 0, 2);
}

/* The route node nearest pos (in group, unless negative), preferring one within 45 degrees of heading ang (0x10000 is
   a full turn): Nav_NearestNodeFiltered with choice mark 1 ("facing"). The code at 0x006F9420 (not in C yet) calls it
   when it looks for a way across the room. Out: the node's number.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Nav_NearestNodeFacing(const f32 *pos, s32 group, s32 ang) {
    return Nav_NearestNodeFiltered(pos, group, ang, 1);
}

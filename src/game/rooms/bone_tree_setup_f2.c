/* FILE 2 ONLY | game > rooms > bone_tree_setup_f2.c */
/* Two route node searches File 2 adds, reached through a table: the nearest node that can be seen, and the nearest
   node facing a heading. Both call Nav_NearestNodeFiltered (game/rooms/rooms.c) with one of its flags; nothing in C
   calls them.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_steps_f2.h"

/* The route node nearest pos (in group, unless negative) that can be seen from pos: Nav_NearestNodeFiltered with
   flags 2. Only a table calls it.

   Games: File 2 only.
   Versions: Japanese. */
s32 Nav_NearestVisibleNode(const f32 *pos, s32 group) {
    return Nav_NearestNodeFiltered(pos, group, 0, 2);
}

/* The route node nearest pos (in group, unless negative), preferring one within 45 degrees of heading ang:
   Nav_NearestNodeFiltered with flags 1. Only a table calls it.

   Games: File 2 only.
   Versions: Japanese. */
s32 Nav_NearestNodeFacing(const f32 *pos, s32 group, s32 ang) {
    return Nav_NearestNodeFiltered(pos, group, ang, 1);
}

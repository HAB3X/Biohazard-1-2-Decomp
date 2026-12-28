/* FILE 1 ONLY | game > rooms > objects > grid_counts_f1.c */
/* File 1's room objects: how many characters stand on each.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "vu0.h"
#include "roomslot.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "game_rooms_collision_decls.h"
#include "game_rooms_objects_f1_decls.h"
#include "game_rooms_objects_types.h"

extern RoomExtraSlot gRoomObjects[32];

/* Counts one more character on room object id, up to the number its type allows. Grid_RebuildOccupancy,
   Grid_EntryHalfHeight and the online lift step call it when a character steps on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_IncrementCount(u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id & 0x1F];

    if (g->used != 0 && g->standing < gRoomObjTypes[g->kind].mostStanding) {
        g->standing++;
    }
}

/* Counts one character fewer on room object id, not below 0. The same callers use it when a character steps off (and
   Player_BecomeZombie when our character turns).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_DecrementCount(u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id & 0x1F];

    if (g->used != 0 && g->standing > 0) {
        g->standing--;
    }
}

/* Says whether room object id can take one more character: 1 when it is in use, not moving (flag 2 clear) and below
   its type's limit, else 0. The side area's climb offer checks it before a character climbs on
   (Zone_MarkTouchingCharacter), and the online code before it moves a shared object.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_HasCapacity(u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id & 0x1F];

    if (g->used == 0) {
        return 0;
    }
    if (g->flags & 2) {
        return 0;
    }
    return g->standing < gRoomObjTypes[g->kind].mostStanding;
}

/* FILE 2 ONLY | game > rooms > objects > test_grid_slot_edge_free_f2.c */
/* GAME.BIN, File 2: whether a room object can be pushed one way (File 1's copy is Grid_IsPushAllowed in
   objects.c). */
#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "script.h"
#include "gamedecl.h"
#include "game_rooms_objects_decls.h"
#include "room_objects.h"

/* Whether room object number id can be pushed one square the way sides picks (1, 2, 4 or 8, one of the sides it is
   pushed from): 1 yes, 0 no.
   No when it is not in use, has mark 0x10 (a mark that stops pushes), has someone standing on it (standing: one mark
   for each player on it), cannot be pushed (pushNeed, the pushing it needs, is 0), or the squares beyond that side are
   not free. It first marks who stands where on the grid (the code at 0x00689A90, File 2's Grid_RebuildOccupancy).
   What the player sees: a box only slides when nothing is in its way and no one stands on it.
   When the game runs it: as a push is checked (Grid_GetPushStatus). */
s8 Grid_IsSideFree(s32 id, s32 sides) {
    s8 free;
    RoomExtraSlot *r;
    s32 mask;

    free = 0;
    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0 || (mask = sides & 0xFF) == 0) {
        return 0;
    }
    if (r->flags & 0x10) {
        return 0;
    }
    if (r->standing != 0) {
        return 0;
    }
    if (r->pushNeed <= 0) {
        return 0;
    }
    Grid_RebuildOccupancyF2();
    switch (r->sides & mask) {
    case 1:
        free = Grid_IsFrontFree(r);
        break;
    case 2:
        free = Grid_IsRightFree(r);
        break;
    case 4:
        free = Grid_IsBackFree(r);
        break;
    case 8:
        free = Grid_IsLeftFree(r);
        break;
    }
    return free;
}

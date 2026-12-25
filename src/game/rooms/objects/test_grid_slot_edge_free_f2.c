/* FILE 2 ONLY | game > rooms > objects > test_grid_slot_edge_free_f2.c */
/* GAME.BIN, File 2: whether a room object can be pushed one way (File 1's copy is Grid_IsPushAllowed in
   objects.c).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "script.h"
#include "gamedecl.h"
#include "game_rooms_objects_decls.h"
#include "game_rooms_objects_f2_decls.h"
extern RoomObjRec gRoomObjects[];

/* Whether room object number id can be pushed one square the way sides picks (1, 2, 4 or 8, one of the sides it
   is pushed from): 1 yes, 0 no.
   No when it is not in use, has mark 0x10 (a mark that stops pushes), has someone standing on it (byte 0x19, unk19:
   one mark for each player on it), cannot be pushed (byte 0x25, unk25, the pushing it needs, is 0), or the squares
   beyond that side are not free. It first marks who stands where on the grid (the code at 0x00689A90, File 2's
   Grid_RebuildOccupancy, not in C yet).
   What the player sees: a box only slides when nothing is in its way and no one stands on it.
   When the game runs it: as a push is checked (Grid_GetPushStatus).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Grid_IsSideFree(s32 id, s32 sides) {
    s8 free;
    RoomObjRec *r;
    s32 mask;

    free = 0;
    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0 || (mask = sides & 0xFF) == 0) {
        return 0;
    }
    if (r->flags & 0x10) {
        return 0;
    }
    if (r->unk19 != 0) {
        return 0;
    }
    if (r->unk25 <= 0) {
        return 0;
    }
    func_00689A90();
    switch (r->unk18 & mask) {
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

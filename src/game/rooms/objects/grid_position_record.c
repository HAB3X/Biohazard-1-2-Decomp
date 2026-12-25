/* BOTH GAMES | game > rooms > objects > grid_position_record.c */
/* GAME.BIN: the scripts' way to move a room object's model to its grid square.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"

/* One of the room's extra object slots (gRoomObjects[32]; roomslot.h has File 1's members). */
typedef struct {
    u8 unk0[VER(0x3C, 0x40)];
} RoomExtraSlot;

extern RoomExtraSlot gRoomObjects[32];

#ifdef VERSION_F2
#define Grid_UpdatePos func_00688950
#endif
void Grid_UpdatePos(RoomExtraSlot *s);

/* Moves room object number slot (0 to 31) to the place its grid square gives; the room scripts call it.
   Name: from a community label (not checked against the game).
   Games: Both games.
   Versions: Japanese. */
void Grid_UpdatePositionRecord(u8 slot) {
    Grid_UpdatePos(&gRoomObjects[slot & 0x1F]);
}

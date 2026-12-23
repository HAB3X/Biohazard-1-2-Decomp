/* BOTH GAMES | game > rooms > objects > grid_position_record.c */
/* GAME.BIN: small functions of the room objects, the actors and the item message window: a few stores, one test or
   one call. */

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

/* Updates a room grid object's position record.
   Both games. */
void Grid_UpdatePositionRecord(u8 slot) {
    Grid_UpdatePos(&gRoomObjects[slot & 0x1F]);
}

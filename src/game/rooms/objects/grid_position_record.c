/* BOTH GAMES | game > rooms > objects > grid_position_record.c */
/* GAME.BIN: the scripts' way to move a room object's model to its grid square. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "room_objects.h"



#ifdef VERSION_F2
#define Grid_UpdatePos func_00688950
#endif
void Grid_UpdatePos(RoomExtraSlot *s);

/* Moves room object number slot (File 1 has 32, File 2 has 16) to the place its grid square gives (Grid_UpdatePos; File
   2's copy is func_00688950).
   What the player sees: a box or cabinet is put exactly on its square.
   When the game runs it: when a room script places an object (script_op_set_grid_object_pos), and as the character
   who led a push ends it (Char_EndPush).
   Name: from a fan's label list. */
void Grid_UpdatePositionRecord(u8 slot) {
    Grid_UpdatePos(&gRoomObjects[slot & 0x1F]);
}

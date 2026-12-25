// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > rooms > objects > world_position_to_grid_cell_f2.c */
/* GAME.BIN, File 2: which room object grid square a point is in.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "game_rooms_objects_f2_decls.h"
extern s8 gRoomObjectsActive;
extern f32 gRoomGrid[];

/* Works out which square of the room object grid (50 units a square) the point pos is in.
   In: pos, the point; out, where to write the square (column, row), or NULL. Out: 1 when the square is inside the
   grid; 0 when there is no point, the room has no grid, or the square is outside.
   The grid's corner is gRoomGrid[0] (x) and D_00397218 (z); D_0039721C and D_0039721E are its columns and rows.
   When the game runs it: whenever File 2 turns a point into a grid square: the push side and push start tests
   (Grid_IsAtPushSide, Grid_CanStartPush, Grid_CanPushFromCell) and the code at 0x0063E290.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 world_position_to_grid_cell(s32 *out, f32 *pos) {
    f32 col;
    f32 row;

    if (pos == NULL) {
        return 0;
    }
    if (gRoomObjectsActive == 0) {
        return 0;
    }
    /* the square: distance from the grid's corner, in squares */
    col = (pos[0] - gRoomGrid[0]) / 50.0f;
    row = (pos[2] - D_00397218[0]) / 50.0f;
    if (out != NULL) {
        out[0] = col;
        out[1] = row;
    }
    if (col < 0.0f || col >= D_0039721C[0] || row < 0.0f || row >= D_0039721E[0]) {
        return 0;
    }
    return 1;
}

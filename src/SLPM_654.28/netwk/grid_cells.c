/* NETWK.BIN, File 1: what a scene's fifty-unit grid holds at a position. */
#include "common.h"
#include "mh1/types.h"

/* A scene's grid header (load_scene_grid_header_and_fixed_bitmap): the origin, the size in cells and one bit per
   cell, 96 columns of 3 words. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 w;
    s16 h;
    u32 blocked[96][3];             /* 0x10 */
} NetGridMap;

s32 convert_xz_point_to_fifty_unit_grid_coordinates(s32 *cell, f32 *pos, NetGridMap *g);

/* The cell at pos: 2 outside the grid, 1 blocked, 0 clear; -1 without a cell or position. */
s8 classify_grid_position_clear_blocked_or_outside(s32 *cell, f32 *pos, NetGridMap *g) {
    s8 r = 0;

    if (cell == 0 || pos == 0) {
        return -1;
    }
    if ((s8)convert_xz_point_to_fifty_unit_grid_coordinates(cell, pos, g) != 0) {
        if (g->blocked[cell[0]][cell[1] >> 5] & (1 << (cell[1] & 0x1F))) {
            r = 1;
        }
    } else {
        r = 2;
    }
    return r;
}

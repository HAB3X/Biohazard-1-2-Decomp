// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_get_pos_f2.c */
/* File 2's place of a thing on the room's grid (File 1's is in objects_f1.c). */

#include "common.h"
#include "grid_get_pos_f2.h"

/* Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on what it takes up.
   File 2 only. */
void Grid_GetPos(f32 *out, RoomExtraSlot *s) {
    if (s == NULL || s->used == 0) {
        return;
    }
    if (out == NULL) {
        return;
    }
    *(Vec3 *)out = gRoomGrid;
    out[0] += 50.0f * s->x;
    out[2] += 50.0f * s->y;
    out[0] += 0.5f * (50.0f * s->w);
    out[2] += 0.5f * (50.0f * s->h);
}

/* FILE 1 ONLY | game > rooms > objects > grid_is_push_path_free_f1.c */
/* One function of File 1: Grid_IsPushPathFree. */

#include "common.h"
#include "vu0.h"
#include "grid_is_push_path_free_f1_decls.h"


/* Whether the grid object in slot id can move one cell towards dir (1 +y, 2 +x, 4 -y, 8 -x): the strip of mask
   cells it would enter is free and no other object takes the matching real cells.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_IsPushPathFree(s32 id, s32 dir) {
    s8 px;
    s8 py;
    GridObject *s = &gRoomObjects[(u8)id & 0x1F];
    s32 n;
    s32 ret = 0;

    if (s == 0 || s->active == 0) {
        return 0;
    }
    if (s->x < 0 || s->x >= gRoomGrid.width) {
        return 0;
    }
    if (s->y < 0 || s->y >= gRoomGrid.height) {
        return 0;
    }
    px = s->x + 1;
    py = s->y + 1;
    switch ((u8)dir) {
    case 2:
        px += s->w;
        for (n = 0; n < s->h; n++, py++) {
            if (gRoomGrid.taken[px][py >> 5] & (1 << (py & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(px - 1, py - 1) >= 0) {
                return 0;
            }
        }
        ret = 1;
        break;
    case 1:
        py += s->h;
        for (n = 0; n < s->w; n++, px++) {
            if (gRoomGrid.taken[px][py >> 5] & (1 << (py & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(px - 1, py - 1) >= 0) {
                return 0;
            }
        }
        ret = 1;
        break;
    case 8:
        px--;
        for (n = 0; n < s->h; n++, py++) {
            if (gRoomGrid.taken[px][py >> 5] & (1 << (py & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(px - 1, py - 1) >= 0) {
                return 0;
            }
        }
        ret = 1;
        break;
    case 4:
        py--;
        for (n = 0; n < s->w; n++, px++) {
            if (gRoomGrid.taken[px][py >> 5] & (1 << (py & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(px - 1, py - 1) >= 0) {
                return 0;
            }
        }
        ret = 1;
        break;
    }
    return ret;
}

// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_get_pos_f2.c */
/* Where File 2's room objects (boxes and the like on the room's grid of squares) are in the room, and where a character
   stands to climb onto one. File 1 works out the place in objects.c. */

#include "common.h"
#include "grid_get_pos_f2.h"

/* Works out where room object s stands in the room, into out: the middle of the grid squares it takes up. Does nothing
   when s is not in use or out is missing.
   match: static, so that Grid_SetClimbStart knows which registers it uses.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void Grid_GetPos(f32 *out, RoomExtraSlot *s) {
    if (s == NULL || s->used == 0) {
        return;
    }
    if (out == NULL) {
        return;
    }
    *(Vec3 *)out = gRoomGrid;
    out[0] += GRID_SQUARE_SIZE * s->x;
    out[2] += GRID_SQUARE_SIZE * s->y;
    out[0] += 0.5f * (GRID_SQUARE_SIZE * s->w);
    out[2] += 0.5f * (GRID_SQUARE_SIZE * s->h);
}

/* Sets where a character has to stand to climb onto an object: before its side, not too near a corner.
   File 2 only. */
void Grid_SetClimbStart(ActorF2 *o, u8 slot) {
    Vec3 at;
    f32 w;
    f32 h;
    f32 low;
    f32 high;
    RoomExtraSlot *r = &gRoomObjects[slot & 0x1F];

    if (r == NULL || r->used == 0) {
        return;
    }
    Grid_GetPos(&at.x, r);
    w = 0.5f * (GRID_SQUARE_SIZE * r->w);
    h = 0.5f * (GRID_SQUARE_SIZE * r->h);
    switch ((u8)(1 << ((((u16)o->rot[1] + 0x2000) / 0x4000) & 3))) {
    case 2:
        o->standPos[0] = at.x - (50.0f + w);
        low = 20.0f + (at.z - h);
        high = (at.z + h) - 20.0f;
        if (o->pos[2] < low) {
            o->standPos[2] = low;
        }
        if (o->pos[2] > high) {
            o->standPos[2] = high;
        }
        o->standHeading = 0x4000;
        break;
    case 8:
        o->standPos[0] = at.x + (50.0f + w);
        low = 20.0f + (at.z - h);
        high = (at.z + h) - 20.0f;
        if (o->pos[2] < low) {
            o->standPos[2] = low;
        }
        if (o->pos[2] > high) {
            o->standPos[2] = high;
        }
        o->standHeading = 0xC000;
        break;
    case 1:
        o->standPos[2] = at.z - (50.0f + h);
        low = 20.0f + (at.x - w);
        high = (at.x + w) - 20.0f;
        if (o->pos[0] < low) {
            o->standPos[0] = low;
        }
        if (o->pos[0] > high) {
            o->standPos[0] = high;
        }
        o->standHeading = 0;
        break;
    case 4:
        o->standPos[2] = at.z + (50.0f + h);
        low = 20.0f + (at.x - w);
        high = (at.x + w) - 20.0f;
        if (o->pos[0] < low) {
            o->standPos[0] = low;
        }
        if (o->pos[0] > high) {
            o->standPos[0] = high;
        }
        o->standHeading = 0x8000;
        break;
    }
}

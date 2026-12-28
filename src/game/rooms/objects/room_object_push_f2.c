// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > room_object_push_f2.c */
/* How File 2 moves a character that stands in the way of a room object (a box on the room's grid of squares) clear of
   it, without pushing them into a wall. nudge_actor_by_surface_offset (player_36_f2.c) asks these each frame. */

#include "common.h"
#include "room_object_push_f2.h"

/* Turns a direction round, or makes it longer.
   File 2 only. */
static inline void Turn(Vec3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

/* match: the place and the side bits are static here, so that the push knows which registers they use. */
/* Works out where a room object stands: the grid's corner plus 50 game units a square and 25 a half square. It leaves
   out alone when the object is not in use.
   In: out, the place to fill; r, the object. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static void GridRecord_GetPosition(Vec3 *out, RoomExtraSlot *r) {
    if (r == NULL || r->used == 0) {
        return;
    }
    if (out != NULL) {
        *out = *(Vec3 *)gRoomGrid;
        out->x += GRID_SQUARE_SIZE * r->x;
        out->z += GRID_SQUARE_SIZE * r->y;
        out->x += 0.5f * (GRID_SQUARE_SIZE * r->w);
        out->z += 0.5f * (GRID_SQUARE_SIZE * r->h);
    }
}

/* How far a room object's item (the thing it carries) must move to stand 51 game units from the object's place, on the
   ground only. nudge_actor_by_surface_offset uses it to push a character standing there.
   In: r, the object; out, the move to fill. Out: 0 with out filled, or 1 when they are less than a game unit apart.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063E440(RoomExtraSlot *r, Vec3 *out) {
    Vec3 pos;
    Vec3 delta;
    Vec3 dir;

    GridRecord_GetPosition(&pos, r);
    delta.x = pos.x - r->obj->pos[0];
    delta.y = pos.y - r->obj->pos[1];
    delta.z = pos.z - r->obj->pos[2];
    /* on the ground only: no height (match: written as a store into the array, as the original has it) */
    ((f32 *)&delta)[1] = 0.0f;
    if (flvecCalcLength(&delta.x) < 1.0f) {
        return 1;
    }
    dir = delta;
    flvecNormalize(&dir.x);
    dir.x *= 51.0f;
    dir.y *= 51.0f;
    dir.z *= 51.0f;
    dir.x -= delta.x;
    dir.y -= delta.y;
    dir.z -= delta.z;
    *out = dir;
    return 0;
}

/* Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x. The two functions below test
   the bits against the object's walled sides.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static s32 Dir_ToBits(f32 *p) {
    s32 r = 0;

    if (p[0] > 0.0f) {
        r |= 2;
    } else if (p[0] < 0.0f) {
        r |= 8;
    }
    if (p[2] > 0.0f) {
        r |= 1;
    } else if (p[2] < 0.0f) {
        r |= 4;
    }
    return r;
}

/* Tells whether a move away from a room object would push the character into a wall: returns the sides the move points
   to that have a wall next to them (blockedSides, with the bits of Dir_ToBits), or 0 when the way is free.

   Games: File 2 only.
   Versions: Japanese. */
s32 Grid_FindBlockedSides(RoomExtraSlot *r, Vec3 *move) {
    Vec3 dir;

    dir = *move;
    flvecNormalize(&dir.x);
    return r->blockedSides & Dir_ToBits(&dir.x);
}

/* How far a character must move to stand clear of a room object: off the nearest side with no wall next to it, 11 game
   units beyond its edge. nudge_actor_by_surface_offset uses it when the plain push goes towards a wall.
   In: r, the object; from, where the character stands; out, the move to fill. Out: 0 with out filled, or 1 when no side
   is left.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063E650(RoomExtraSlot *r, Vec3 *from, Vec3 *out) {
    f32 reach;
    f32 w;
    f32 h;
    f32 k;
    Vec3 d;
    Vec3 at;
    Vec3 dir;

    GridRecord_GetPosition(&at, r);
    d.x = from->x - at.x;
    d.y = from->y - at.y;
    d.z = from->z - at.z;
    ((f32 *)&d)[1] = 0.0f;
    if (flAbs(((f32 *)&d)[0]) < D_00249320) {
        ((f32 *)&d)[0] = D_002492C0;
    }
    if (flAbs(((f32 *)&d)[2]) < D_00249320) {
        ((f32 *)&d)[2] = D_002492C0;
    }
    w = GRID_SQUARE_SIZE * (f32)r->w / 2.0f;
    h = GRID_SQUARE_SIZE * (f32)r->h / 2.0f;
    dir = d;
    if (w - flAbs(((f32 *)&dir)[0]) < h - flAbs(((f32 *)&dir)[2])) {
        ((f32 *)&dir)[2] = 0.0f;
        reach = w;
    } else {
        ((f32 *)&dir)[0] = 0.0f;
        reach = h;
    }
    if (r->blockedSides & Dir_ToBits((f32 *)&dir)) {
        Turn(&dir, -1.0f);
        if (r->blockedSides & Dir_ToBits((f32 *)&dir)) {
            if (!(flAbs(((f32 *)&dir)[0]) <= flAbs(((f32 *)&dir)[2]))) {
                ((f32 *)&dir)[0] = 0.0f;
                reach = h;
                ((f32 *)&dir)[2] = ((f32 *)&d)[2];
            } else {
                reach = w;
                ((f32 *)&dir)[0] = ((f32 *)&d)[0];
                ((f32 *)&dir)[2] = 0.0f;
            }
            if (r->blockedSides & Dir_ToBits((f32 *)&dir)) {
                Turn(&dir, -1.0f);
                if (r->blockedSides & Dir_ToBits((f32 *)&dir)) {
                    return 1;
                }
            }
        }
    }
    *out = dir;
    flvecNormalize(out);
    k = 10.0f + (1.0f + reach);
    out->x *= k;
    out->y *= k;
    out->z *= k;
    out->x -= ((f32 *)&dir)[0];
    out->y -= ((f32 *)&dir)[1];
    out->z -= ((Vec3 *)&dir)->z;
    return 0;
}

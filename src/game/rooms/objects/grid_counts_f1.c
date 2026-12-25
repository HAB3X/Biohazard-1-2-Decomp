/* FILE 1 ONLY | game > rooms > objects > grid_counts_f1.c */
/* File 1's room objects: how many characters stand on each, whether one can be pushed a cell, and its collision
   walls.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "vu0.h"
#include "roomslot.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "game_rooms_collision_decls.h"
#include "game_rooms_objects_f1_decls.h"

/* The room objects' grid (gRoomGrid): its corner (game units), its size in squares of 50 game units, and from 0x490
   one row of 96 bits per column: the squares the room itself takes (walls, fixed furniture). */
typedef struct {
    f32 pos[3];
    s16 width;
    s16 height;
    u8 pad10[0x490 - 0x10];
    u32 taken[96][3];
} GridDef;

/* Per shape (0x14 bytes, D_006EF480): its height in cells of 50 units at 0x11. */
typedef struct {
    u8 unk0[0x11];
    s8 height;
    u8 unk12[2];
} GridShape;

typedef struct {
    f32 v[4][3];
} GridNormals;

typedef struct {
    s8 v[8][3];
} GridTris;

extern RoomExtraSlot gRoomObjects[32];
extern GridShape D_006EF480[];
extern GridNormals D_006E58C0;
extern GridTris D_006E58F0;
extern GridNormals D_006E5910;
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
extern GridDef gRoomGrid;

/* Counts one more character on room object id, up to the number its type allows. Grid_RebuildOccupancy,
   Grid_EntryHalfHeight and the online lift step call it when a character steps on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_IncrementCount(u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id & 0x1F];

    if (g->used != 0 && g->standing < gRoomObjTypes[g->kind].mostStanding) {
        g->standing++;
    }
}

/* Counts one character fewer on room object id, not below 0. The same callers use it when a character steps off (and
   Player_BecomeZombie when our character turns).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_DecrementCount(u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id & 0x1F];

    if (g->used != 0 && g->standing > 0) {
        g->standing--;
    }
}

/* Says whether room object id can take one more character: 1 when it is in use, not moving (flag 2 clear) and below
   its type's limit, else 0. The side area's climb offer checks it before a character climbs on
   (Zone_MarkTouchingCharacter), and the online code before it moves a shared object.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_HasCapacity(u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id & 0x1F];

    if (g->used == 0) {
        return 0;
    }
    if (g->flags & 2) {
        return 0;
    }
    return g->standing < gRoomObjTypes[g->kind].mostStanding;
}

s32 Grid_IsPushPathFree(s32 id, s32 dir);
/* Says whether the room object in slot id can be pushed one square (50 game units) towards dir: 1 towards +y (the
   grid's y runs along the room's z, front to back), 2 towards +x (across), 4 towards -y, 8 towards -x. Out: 1 when the
   strip of squares it would move into is free on the grid (no wall or fixed furniture there) and no other object
   stands there, else 0.
   What the player sees: a character on top of the box only climbs down a side with room below it.
   When the game runs it: when a character on top of an object faces a side to climb down (Char_TurnToGridExitSide,
   push_zone.c).
   Code note: not yet rebuilt exactly (NON_MATCHING): 272 compiled instructions against the original's 256 (the early
   endings put the last read in another place, and the object's address and number are kept in other places), so the
   game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
s32 Grid_IsPushPathFree(s32 id, s32 dir) {
    RoomExtraSlot *s = &gRoomObjects[(u8)id & 0x1F];
    s8 px;
    s8 py;
    s8 edge;
    s8 c;
    s32 n;

    if (s == 0 || s->used == 0) {
        return 0;
    }
    if (s->x < 0 || s->x >= gRoomGrid.width) {
        return 0;
    }
    if (s->y < 0 || s->y >= gRoomGrid.height) {
        return 0;
    }
    /* the room's taken-square table counts squares from 1, objects from 0; check the row the push enters. A row of the
       table is 96 on/off marks in three 32-bit words: square c is mark c % 32 ("& 0x1F") of word c / 32 (">> 5"). */
    px = s->x + 1;
    py = s->y + 1;
    switch ((u8)dir) {
    case 2:
        edge = px + s->w;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (gRoomGrid.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 1:
        edge = py + s->h;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (gRoomGrid.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 8:
        edge = px - 1;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (gRoomGrid.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 4:
        edge = py - 1;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (gRoomGrid.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (Grid_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 0;
    }
}
#endif

void Grid_AddCollision(RoomExtraSlot *s);
/* Makes room object s solid: its box (its squares, its own height) becomes collision walls; a side with something
   within 90 game units in front of it is pushed out by that much. Only objects people may stand on (their kind's
   mostStanding above 0) get side areas to climb from (Grid_MakeAreas) and keep their own height; the walls of any
   other object go up to at least 300 game units, so nobody can climb onto it.
   The box's sides: D_006E5910 gives the way each side faces (for the 90-unit look), D_006E58F0 the corners of each
   side's two triangles, D_006E58C0 the facing given to each triangle; the shape's height comes from D_006EF480 (the
   place shapes: one row per shape).
   What the player sees: characters bump into the box instead of walking through it.
   When the game runs it: when the object is placed in a room (Grid_SetUpRoom) or moves.
   Code note: not yet rebuilt exactly (NON_MATCHING): 345 compiled instructions against the original's 342 (the
   original keeps the object's address and the corner shifts in other places and uses more room on the stack, its
   store of temporary values), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Grid_AddCollision(RoomExtraSlot *s) {
    s32 hit;
    f32 c[3];
    f32 to[3];
    f32 dir[3];
    f32 box[8][3];
    f32 offs[8][3];
    GridNormals nrm = D_006E58C0;
    GridTris tris = D_006E58F0;
    GridNormals dirs = D_006E5910;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    s8 *r;
    s32 i;
    s32 j;
    s32 k;

    if (s->flags & 4) {
        x0 = gRoomGrid.pos[0] + 50.0f * s->x;
        x1 = gRoomGrid.pos[0] + 50.0f * (s->x + s->w);
        y0 = gRoomGrid.pos[1];
        y1 = gRoomGrid.pos[1] + 50.0f * s->d;
        z0 = gRoomGrid.pos[2] + 50.0f * s->y;
        z1 = gRoomGrid.pos[2] + 50.0f * (s->y + s->h);
    } else {
        r = Grid_ResolveRotatedCells((RoomExtraSlot *)s);
        x0 = gRoomGrid.pos[0] + 50.0f * (s->x + r[0]);
        x1 = gRoomGrid.pos[0] + 50.0f * (s->x + r[2]);
        y0 = gRoomGrid.pos[1];
        y1 = gRoomGrid.pos[1] + 50.0f * D_006EF480[gRoomObjTypes[s->kind].shape].height;
        z0 = gRoomGrid.pos[2] + 50.0f * (s->y + r[1]);
        z1 = gRoomGrid.pos[2] + 50.0f * (s->y + r[3]);
    }
    /* no one may stand on it (no side areas to climb from): make it too tall to climb, at least 300 game units */
    if (gRoomObjTypes[s->kind].mostStanding <= 0 && y1 - y0 < 300.0f) {
        y1 = 300.0f + y0;
    }
    box[0][0] = x0;
    box[0][1] = y1;
    box[0][2] = z0;
    box[1][0] = x0;
    box[1][1] = y0;
    box[1][2] = z0;
    box[2][0] = x0;
    box[2][1] = y1;
    box[2][2] = z1;
    box[3][0] = x0;
    box[3][1] = y0;
    box[3][2] = z1;
    box[4][0] = x1;
    box[4][1] = y1;
    box[4][2] = z1;
    box[5][0] = x1;
    box[5][1] = y0;
    box[5][2] = z1;
    box[6][0] = x1;
    box[6][1] = y1;
    box[6][2] = z0;
    box[7][0] = x1;
    box[7][1] = y0;
    box[7][2] = z0;
    /* for each side: look 90 game units out from its middle; when something is there, move the side's four corners
       out */
    memset(offs, 0, sizeof(offs));
    for (i = 0; i < 8; i += 2) {
        j = (i + 2) & 7;
        k = (i + 3) & 7;
        c[0] = (box[k][0] + (box[j][0] + (box[i][0] + box[i + 1][0]))) / 4.0f;
        c[1] = (box[k][1] + (box[j][1] + (box[i][1] + box[i + 1][1]))) / 4.0f;
        c[2] = (box[k][2] + (box[j][2] + (box[i][2] + box[i + 1][2]))) / 4.0f;
        Vec3_Scale(dir, dirs.v[i / 2], 90.0f);
        Vec3_Add(to, c, dir);
        /* 0x4FFFF: which walls count for this look (every kind, the low 16 marks, with wall flag 0x40000) */
        if (Coll_IsBlockedOnGrid0(c, to, 0x4FFFF, 0, &hit)) {
            Vec3_Add(offs[i], offs[i], dir);
            Vec3_Add(offs[i + 1], offs[i + 1], dir);
            Vec3_Add(offs[j], offs[j], dir);
            Vec3_Add(offs[k], offs[k], dir);
        }
    }
    /* then the box's eight triangles (two per side) as walls */
    for (i = 0; i < 8; i++) {
        Vec3_Add(box[i], box[i], offs[i]);
    }
    for (i = 0; i < 8; i++) {
        Coll_AddObjectTriangle(box[tris.v[i][0]], box[tris.v[i][1]], box[tris.v[i][2]], nrm.v[i / 2]);
    }
}
#endif

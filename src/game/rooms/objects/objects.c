// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > rooms > objects > objects.c */
/* GAME.BIN: room objects, the things in a room that a player can push from square to square.

   Each room that has them has a grid of squares 50 game units wide (gRoomGrid: its corner, its size, and which
   squares the room itself blocks). Up to 32 room objects (gRoomObjects) each stand on squares of it: a position
   (x, y), a turn (one of four quarter turns), and a shape (place_shapes_f1.c) or a size of its own (flag 4). This file:
   - places them: where an object stands (Grid_GetPos), moving its model there (Grid_UpdatePos);
   - gives them a body: the areas a player reaches them in (Grid_MakeAreas) and the walls that stop characters
     walking through them (Grid_AddCollision);
   - keeps the grid of taken squares, one for each floor height (Grid_BuildBlockedGrid, Grid_BuildGrid,
     Grid_AtCell);
   - pushes them: whether a player stands at a side they can be pushed from (Grid_IsAtPushSide), whether the
     squares beyond are free (Grid_IsFreeBeyondPlusX and its three twins), how a push goes (Grid_ClassifyPush), and
     the move itself (Grid_UpdateActor).
   Ways on the grid: x is the grid's column (across the room), y its row (along the room's z, front to back). A push
   way is one of four marks: 1 towards +row, 2 towards +column, 4 towards -row, 8 towards -column.
   An object's flags: 1 placed in the room, 2 moving (a push under way), 4 its own size (w, h, d) instead of a shape,
   8 its model hidden, 0x10 and 0x20 two marks that stop pushes (what sets them is not worked out yet).
   The grid of taken squares (D_00710C00, D_00711080) is 96 rows of three 32-bit words: square c of a row is mark
   c % 32 ("& 0x1F") of word c / 32 (">> 5"); a set mark is taken.
   File 2 has its own copies of most of these (the _f2 files of this folder).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "roomslot.h"
#include "vu0.h"
#include "collection_f2.h"
#include "game_rooms_collision_decls.h"
#include "game_rooms_objects_types.h"
#include "crow_actions.h"
#include "game_rooms_objects_decls.h"

/* Four directions, one for each side of a box. */
typedef struct {
    f32 v[4][3];
} SlotNormals;

/* Eight triangles, each as three corner numbers of a box. */
typedef struct {
    s8 v[8][3];
} SlotTris;

extern PlaceShape D_006EF480[];
extern u32 D_00711080[4][96][3];   /* per floor: the grid's taken cells, 96 x 96 bits */
extern s8 D_0023AE60[4];        /* the floors */
extern u8 D_003967B0[8][4];        /* eight marked squares: in use, column, row, the object on it */
extern s8 gRoomObjectsActive;
extern RoomExtraSlot gRoomObjects[32];
extern RoomExtra gRoomGrid;
extern SlotNormals D_006E58C0;  /* the sides' normals */
extern SlotTris D_006E58F0;     /* the sides' triangles (corner numbers) */
extern SlotNormals D_006E5910;  /* the sides' outward directions */

extern u8 D_0023BF44;               /* set to 1 when a room object starts moving a square */

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

/* The four corners (x, z) of the area round room object s, into out: its own size in squares, turned the way it
   faces, with each corner moved 10 game units further out on both sides (D_006E5800, the four corners' directions,
   gives the way out). Nothing when s is not in use.
   When the game runs it: when the object's areas are made (Grid_MakeAreas) and as the object moves (Grid_UpdatePos,
   Grid_UpdateActor), so the area a player pushes it from goes with it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Grid_GetFootprintCorners(RoomExtraSlot *s, s32 (*out)[2]) {
    f32 m[16];
    SlotDirs dirs = D_006E5800;
    f32 v[3];
    f32 c[3];
    f32 w;
    f32 d;
    s32 i;

    if (s == NULL || s->used == 0) {
        return;
    }
    w = GRID_SQUARE_SIZE * s->w;
    d = GRID_SQUARE_SIZE * s->h;
    Grid_GetPos(c, s);
    for (i = 0; i < 4; i++) {
        Mtx_SetAngles(0, s->dir << 14, 0, (Mat44 *)m);
        v[0] = w * dirs.v[i][0];
        v[1] = 0.0f;
        v[2] = d * dirs.v[i][1];
        flvecApplyMat33_2(v, m);
        out[i][0] = c[0] + v[0] + 10.0f * dirs.v[i][0];
        out[i][1] = c[2] + v[2] + 10.0f * dirs.v[i][1];
    }
}

s32 Zone_Free();
s32 create_active_type81_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top);
s32 create_active_type82_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top, s32 side);
s32 create_active_type83_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top);
void Grid_GetSideAreaQuads(RoomExtraSlot *s, s32 (*a)[2], s32 (*b)[2]);
void Grid_BuildFootprintQuad(RoomExtraSlot *s, s32 (*c)[2]);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void Grid_AddCollision(RoomExtraSlot *s);

/* NOT USED BY FILE 2: its own is in game/rooms/objects/grid_load_f2.c. */
/* Loads the room's object grid from room data d when the room is entered: its corner, size, the squares the room
   itself blocks, and its eight marked squares (each: on, its column and row from the data's bits 16 to 22 and 24 to
   30, and unk3, the object standing there, set later; -1 none yet). Only when the scenario has room objects
   (D_0023BF54, how many rows of the object list are in use, not 0) and one of them is in this room; then it marks the
   grid active and builds the grid of taken squares.
   When the game runs it: as a room is entered and its data is read (the original's room loading code calls it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_LoadGrid(RoomExtraDef *d) {
    s32 i;
    RoomExtraSlot *s;
    s32 j;
    u16 room;

    if (D_0023BF54 != 0) {
        room = gOptions.room;
        for (s = gRoomObjects, i = 0; i < 32; i++, s++) {
            if (s->used != 0 && s->room == room) {
                *(Vec3 *)gRoomGrid.pos = *(Vec3 *)d->pos;
                gRoomGrid.unkC = d->unkC; /* the grid's width, in squares */
                gRoomGrid.unkE = d->unk10; /* and its depth */
                memcpy(gRoomGrid.a, d->a, sizeof(d->a));
                memcpy(gRoomGrid.b, d->b, sizeof(d->b));
                for (j = 0; j < 8; j++) {
                    if (d->flags[j] & 1) {
                        gRoomGrid.e[j].on = 1;
                        gRoomGrid.e[j].x = (d->flags[j] >> 16) & 0x7F;
                        gRoomGrid.e[j].y = (d->flags[j] >> 24) & 0x7F;
                    }
                    gRoomGrid.e[j].unk3 = -1;
                }
                gRoomObjectsActive = 1;
                break;
            }
        }
        Grid_BuildBlockedGrid();
    }
}

/* The squares room object s takes up for the way it faces, measured from its own square (from D_006EF480,
   the place shapes: one row per shape, one entry per turn).
   When the game runs it: whenever an object's squares are needed (where it stands, its walls, the taken squares).
   match: (kept this way to rebuild the original exactly) a function for this file only ("static"): its callers keep
   some numbers in the places the compiler uses for short-lived values while it runs, which only such a function
   allows (zombie_go_to_target_f2.c's callers, from the same original file, use their own copy).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
static PlaceCells *Grid_ResolveRotatedCells(RoomExtraSlot *s) {
    return &D_006EF480[gRoomObjTypes[s->kind].shape].rect[s->dir & 3];
}

#ifdef VERSION_F1 /* File 2 has its own, in grid_get_pos_f2.c */
/* Works out where room object s stands in the room, into out: the middle of the grid squares it takes up. Does nothing
   when s is not in use or out is missing.
   When the game runs it: whenever the object's place is needed: its model, its areas, its corners.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_GetPos(f32 *out, RoomExtraSlot *s) {
    PlaceCells *r;

    if (s == NULL || s->used == 0) {
        return;
    }
    if (out == NULL) {
        return;
    }
    *(Vec3 *)out = *(Vec3 *)gRoomGrid.pos;
    out[0] += GRID_SQUARE_SIZE * s->x;
    out[2] += GRID_SQUARE_SIZE * s->y;
    if (s->flags & ROOM_OBJECT_OWN_SIZE) { /* its own size: the middle of its w by h squares */
        out[0] += 0.5f * (GRID_SQUARE_SIZE * s->w);
        out[2] += 0.5f * (GRID_SQUARE_SIZE * s->h);
    } else { /* a shape: the middle of the squares it takes up for its turn */
        r = Grid_ResolveRotatedCells(s);
        out[0] += 0.5f * (GRID_SQUARE_SIZE * (r->x0 + r->x1));
        out[2] += 0.5f * (GRID_SQUARE_SIZE * (r->y0 + r->y1));
    }
}
#endif

/* Moves room object s, and its model, to where its squares say it stands; finds the floor under it, and moves its
   own area along.
   What the player sees: the box sits exactly on its square.
   When the game runs it: as an object is made in the room (Grid_MakeActor), when a push is ended (Grid_ResetRequest)
   and when a script places it (Grid_UpdatePositionRecord).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_UpdatePos(RoomExtraSlot *s) {
    f32 p[3];

    if (s == NULL || s->used == 0) {
        return;
    }
    Grid_GetPos(p, s);
    *(Vec3 *)s->pos = *(Vec3 *)p;
    if (s->obj != NULL) {
        *(Vec3 *)s->obj->pos = *(Vec3 *)p;
        Coll_GetFloorSubKind(s->pos, s->obj->unk241, 0xFF); /* the floor's sub-kind under it goes in byte 0x241 */
    }
    if (s->area != 0) {
        Grid_GetFootprintCorners(s, (s32 (*)[2])s->area);
    }
}

/* Makes the areas (zones) round room object s again, by what its kind asks for: an area round it to push it from (zone
   kind 0x81, for a kind that can be pushed and has sides it is reached from), the two side areas to climb it from
   (zone kind 0x82) and an area on top of it (zone kind 0x83), the last three only for a kind people may stand on.
   Old areas are freed first. Nothing for shape 7, which has none. The three makers (create_active_type81_proxy and
   its two twins) are raw labels: each makes a zone of that kind with the given corners, base and top.
   What the player sees: the places where a player can push the box, climb onto it and stand on it.
   When the game runs it: as the object's model is made in the room (Grid_MakeActor).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_MakeAreas(RoomExtraSlot *s) {
    s32 c[4][2];
    s32 b[4][2];
    s32 y;
    s32 top;
    s8 shape;

    if (s == NULL || s->obj == NULL) {
        return;
    }
    shape = gRoomObjTypes[s->kind].shape;
    if (shape == 7) {
        return;
    }
    /* the areas reach from the object's base to its top */
    y = s->obj->pos[1];
    top = y + D_006EF480[shape].height * 50 - 1;
    if (gRoomObjTypes[s->kind].fewestPushers > 0 && (s->sides & 0xF)) {
        Grid_GetFootprintCorners(s, c);
        if (s->area != 0) {
            Zone_Free(s->area);
        }
        s->area = create_active_type81_proxy(s->obj, c, y, top);
    }
    if (gRoomObjTypes[s->kind].mostStanding > 0) {
        Grid_GetSideAreaQuads(s, c, b);
        if (s->sideAreaA != 0) {
            Zone_Free(s->sideAreaA);
        }
        if (s->sideAreaB != 0) {
            Zone_Free(s->sideAreaB);
        }
        s->sideAreaA = create_active_type82_proxy(s->obj, c, y, top, 0);
        s->sideAreaB = create_active_type82_proxy(s->obj, b, y, top, 1);
        Grid_BuildFootprintQuad(s, c);
        if (s->topArea != 0) {
            Zone_Free(s->topArea);
        }
        s->topArea = create_active_type83_proxy(s->obj, c, top, top + 50);
    }
}

/* NOT USED BY FILE 2: its own is in game/rooms/objects/grid_blocked_and_collision_f2.c. */
/* Gives room object s solid walls, so characters cannot walk through it: a box over its squares, made of eight wall
   triangles (two for each side).
   The box is as tall as its shape. Only objects people may stand on (their kind's mostStanding above 0) get side areas
   to climb from (Grid_MakeAreas); the code tests the same thing here, and the walls of any other object go up to at
   least 300 game units, so nobody can climb onto it. A side with a room wall less than 90 game units in front of it
   is moved out by 90, so no gap is left that a character could squeeze into.
   The box's sides: D_006E5910 gives the way each side faces (for the 90-unit look), D_006E58F0 the corners of each
   side's two triangles, D_006E58C0 the facing given to each triangle.
   What the player sees: characters bump into the box instead of walking through it.
   When the game runs it: when the room's objects get their walls (Grid_AddAllCollision), as the room is set up
   (Grid_SetUpRoom) and after a push.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_AddCollision(RoomExtraSlot *s) {
    f32 c[3];
    f32 to[3];
    f32 dir[3];
    s32 hit;
    f32 box[8][3];
    f32 offs[8][3];
    SlotNormals nrm = D_006E58C0;
    SlotTris tris = D_006E58F0;
    SlotNormals dirs = D_006E5910;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    PlaceCells *r;
    s32 i;

    if (s->flags & ROOM_OBJECT_OWN_SIZE) {
        x0 = gRoomGrid.pos[0] + GRID_SQUARE_SIZE * s->x;
        x1 = gRoomGrid.pos[0] + GRID_SQUARE_SIZE * (s->x + s->w);
        y0 = gRoomGrid.pos[1];
        y1 = gRoomGrid.pos[1] + GRID_SQUARE_SIZE * s->d;
        z0 = gRoomGrid.pos[2] + GRID_SQUARE_SIZE * s->y;
        z1 = gRoomGrid.pos[2] + GRID_SQUARE_SIZE * (s->y + s->h);
    } else {
        r = Grid_ResolveRotatedCells(s);
        x0 = gRoomGrid.pos[0] + GRID_SQUARE_SIZE * (s->x + r->x0);
        x1 = gRoomGrid.pos[0] + GRID_SQUARE_SIZE * (s->x + r->x1);
        y0 = gRoomGrid.pos[1];
        y1 = gRoomGrid.pos[1] + GRID_SQUARE_SIZE * D_006EF480[gRoomObjTypes[s->kind].shape].height;
        z0 = gRoomGrid.pos[2] + GRID_SQUARE_SIZE * (s->y + r->y0);
        z1 = gRoomGrid.pos[2] + GRID_SQUARE_SIZE * (s->y + r->y1);
    }
    /* the box's corners */
    if (gRoomObjTypes[s->kind].mostStanding <= 0 && y1 - y0 < 300.0f) {
        y1 = 300.0f + y0;
    }
    box[0][0] = box[1][0] = box[2][0] = box[3][0] = x0;
    box[4][0] = box[5][0] = box[6][0] = box[7][0] = x1;
    box[1][1] = box[3][1] = box[5][1] = box[7][1] = y0;
    box[0][1] = box[2][1] = box[4][1] = box[6][1] = y1;
    box[0][2] = box[1][2] = box[6][2] = box[7][2] = z0;
    box[4][2] = box[5][2] = box[2][2] = box[3][2] = z1;
    /* each side: look 90 game units out from its middle; on a wall, move that side's corners out */
    memset(offs, 0, sizeof(offs));
    for (i = 0; i < 8; i += 2) {
        s32 j = (i + 2) & 7;
        s32 k = (i + 3) & 7;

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
    for (i = 0; i < 8; i++) {
        Vec3_Add(box[i], box[i], offs[i]);
    }
    /* the eight wall triangles */
    for (i = 0; i < 8; i++) {
        Coll_AddObjectTriangle(box[tris.v[i][0]], box[tris.v[i][1]], box[tris.v[i][2]], nrm.v[i / 2]);
    }
}

/* NOT USED BY FILE 2: its own is in game/rooms/objects/grid_blocked_and_collision_f2.c. */
/* Builds the square grids of floors 1 to 3 (D_00711080[1] to [3]): every square starts set, then the squares of
   the room objects in this room whose height is that floor's (D_0023AE60, the height of each floor, in steps of 50
   game units) and that have side areas are cleared: on floors 1 to 3 the free squares are the tops of the objects of
   that height, where a character may walk. It builds floor 0's grid first (Grid_BuildGrid) and then works out which
   object stands on each of the eight marked squares (D_003967B0, the grid's eight marked squares).
   When the game runs it: when a room's grid is loaded (Grid_LoadGrid), and every frame after an object has moved
   (Game_UpdateFrame).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_BuildBlockedGrid(void) {
    u32 (*grid)[3];
    s32 k;
    PlaceCells *r;
    s32 i;
    s32 x;
    s32 j;
    u32 *row;
    s32 x0;
    s32 x1;
    s32 y;
    RoomExtraSlot *o;
    s32 y1;
    u8 (*e)[4];

    if (gRoomObjectsActive == 0) {
        return;
    }
    Grid_BuildGrid();
    for (k = 1; k < 4; k++) {
        grid = D_00711080[k];
        memset(grid, 0xFF, sizeof(D_00711080[k]));
        for (o = gRoomObjects, i = 0; i < 32; i++, o++) {
            if (o->used == 0 || !(o->flags & 1) || o->room != gOptions.room ||
                gRoomObjTypes[o->kind].mostStanding <= 0 || o->d != D_0023AE60[k]) {
                continue;
            }
            if (o->flags & ROOM_OBJECT_OWN_SIZE) {
                x0 = o->x;
                y = o->y;
                x1 = x0 + o->w;
                y1 = y + o->h;
            } else {
                r = Grid_ResolveRotatedCells(o);
                x0 = o->x + r->x0;
                x1 = o->x + r->x1;
                y = o->y + r->y0;
                y1 = o->y + r->y1;
            }
            for (x = x0; x < x1; x++) {
                row = grid[x];
                for (j = y; j < y1; j++) {
                    row[j >> 5] &= ~(1u << (j & 0x1F)); /* square j of this row: free on this floor */
                }
            }
        }
    }
    /* which object stands on each marked square */
    for (i = 0, e = D_003967B0; i < 8; i++, e++) {
        if ((s8)(*e)[0] != 0) {
            (*e)[3] = Grid_AtCell((*e)[1], (*e)[2]);
        }
    }
}

/* Builds the grid of taken squares for floor 0 (a set mark is taken): the squares the room itself blocks, plus the
   squares of every room object in this room.
   When the game runs it: each time the floors' grids are built (Grid_BuildBlockedGrid).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_BuildGrid(void) {
    s32 i;
    RoomExtraSlot *s;
    s32 x;
    s32 xi;
    s32 x1;
    PlaceCells *r;
    s32 y0;
    s32 y;
    s32 y1;

    memcpy(D_00711080[0], gRoomGrid.a, sizeof(gRoomGrid.a));
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == gOptions.room) {
            if (s->flags & ROOM_OBJECT_OWN_SIZE) {
                x = s->x;
                x1 = s->x + s->w;
                y0 = s->y;
                y1 = s->y + s->h;
            } else {
                r = Grid_ResolveRotatedCells(s);
                x = s->x + r->x0;
                x1 = s->x + r->x1;
                y0 = s->y + r->y0;
                y1 = s->y + r->y1;
            }
            for (xi = x; xi < x1; xi++) {
                for (y = y0; y < y1; y++) {
                    D_00711080[0][xi][y >> 5] |= 1 << (y & 0x1F); /* square y of this row: taken */
                }
            }
        }
    }
}

/* The number of the room object that takes square (x, y) of the grid; -1 when none does or the square is off the
   grid (outside its width, unkC, and depth, unkE, in squares). An object's squares come from its own size (flag 4) or
   from its shape for its turn.
   When the game runs it: whenever the game asks what stands on a square: the push path test, the floor under a
   character, the moves of characters on the grid, the eight marked squares.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Grid_AtCell(s8 x, s8 y) {
    s32 i;
    RoomExtraSlot *s;
    s8 x1;
    s8 x0;
    s8 y0;
    s8 y1;
    PlaceCells *r;

    if (x < 0 || x >= gRoomGrid.unkC || y < 0 || y >= gRoomGrid.unkE) {
        return -1;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == gOptions.room) {
            if (s->flags & ROOM_OBJECT_OWN_SIZE) {
                x0 = s->x;
                x1 = s->x + s->w - 1;
                y0 = s->y;
                y1 = s->y + s->h - 1;
            } else {
                r = Grid_ResolveRotatedCells(s);
                x0 = s->x + r->x0;
                x1 = s->x + r->x1 - 1;
                y0 = s->y + r->y0;
                y1 = s->y + r->y1 - 1;
            }
            if (x >= x0 && x <= x1 && y >= y0 && y <= y1) {
                return i;
            }
        }
    }
    return -1;
}

/* Works out which grid square point p is in, into cell (column, row) when given. Out: 1 when the square is on the
   grid (within its width, unkC, and depth, unkE, in squares), 0 when it is off it or p is missing.
   When the game runs it: whenever a point must be turned into a square: the taken squares, the push side test, the
   floor under a character.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_GetCell(s32 *cell, const f32 *p) {
    f32 x;
    f32 z;

    if (p == NULL) {
        return 0;
    }
    x = (p[0] - gRoomGrid.pos[0]) / GRID_SQUARE_SIZE;
    z = (p[2] - gRoomGrid.pos[2]) / GRID_SQUARE_SIZE;
    if (cell != NULL) {
        cell[0] = x;
        cell[1] = z;
    }
    if (x < 0.0f || x >= gRoomGrid.unkC || z < 0.0f || z >= gRoomGrid.unkE) {
        return 0;
    }
    return 1;
}

/* Whether player o is in place to push room object number item: 1 yes, 0 no.
   The point in front of the player (its reach: the player's reach point, sphere, turned the way the player faces,
   mtx) must not be on the object's own squares; the way the player faces must be one of the sides the object is
   pushed from; and the point must be within that side's length.
   What the player sees: a push starts only when the player stands square on to a side of the box.
   When the game runs it: while a player touches a push zone (Count_PushContact) and when a zone asks whether its item
   allows the action (Zone_ItemAllows).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Grid_IsAtPushSide(Character *o, u8 item) {
    s32 c[2];
    Vec3 p;
    s32 r;
    RoomExtraSlot *s;
    s32 lo;
    s32 hi;

    s = &gRoomObjects[item & 0x1F];
    r = 0;

    if (s == NULL || s->used == 0) {
        return 0;
    }
    /* the point in front of the player; not on the object itself */
    flvecApplyMat33(&p.x, o->sphere, o->mtx);
    Vec3_Add(&p.x, &p.x, o->pos);
#ifdef VERSION_F2
    if (world_position_to_grid_cell(c, &p.x) && item == (s8)Grid_FindOccupant((s8)c[0], (s8)c[1])) {
        return 0;
    }
#else
    if (Grid_GetCell(c, &p.x) && item == (s8)Grid_AtCell((s8)c[0], (s8)c[1])) {
        return 0;
    }
#endif
    /* the way the player faces, rounded to the nearest quarter turn: one of four marks (1, 2, 4, 8), kept only when
       the object is pushed from that side; then the point must be within that side's length */
    switch ((1 << ((((u16)o->rot[1] + 0x2000) / 0x4000) & 3)) & s->sides & 0xFF) {
    case 2:
    case 8:
        lo = (s32)gRoomGrid.pos[2] + s->y * 50;
        hi = lo + s->h * 50;
        if (!(p.z < (f32)lo) && p.z <= (f32)hi) {
            r = 1;
        }
        break;
    case 1:
    case 4:
        lo = (s32)gRoomGrid.pos[0] + s->x * 50;
        hi = lo + s->w * 50;
        if (!(p.x < (f32)lo) && p.x <= (f32)hi) {
            r = 1;
        }
        break;
    }
    return r;
}

/* The every-frame update of a room object's model o. It is drawn unless flag 8 hides it. When the object has had as
   many push strokes as its kind asks (push, counted once a stroke by Grid_CountPush, against fewestPushers), it moves
   one square the way it is pushed (1 +row, 2 +column, 4 -row, 8 -column), its areas follow, it is marked as moving
   (flag 2) and D_0023BF44 is set (a room object started moving). While it moves, its area follows the model.
   What the player sees: after enough shoves the box slides one square.
   When the game runs it: once a frame for each room object's model (its update, from File 1's update table).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_UpdateActor(ItemObj *o) {
    RoomExtraSlot *s = &gRoomObjects[o->index];

    if (o->flags & 8) {
        o->modelLoaded = 0;
    } else {
        o->modelLoaded = 1;
    }
    if (gRoomObjTypes[s->kind].fewestPushers > 0) {
        if (s->flags & 2) {
            if (s->area != 0) {
                Grid_GetFootprintCorners(s, (s32 (*)[2])s->area);
                *(Vec3 *)s->pos = *(Vec3 *)o->pos;
            }
        } else if (s->push >= gRoomObjTypes[s->kind].fewestPushers) { /* pushed long enough: move one square */
            if (s->move != 0) {
                switch (s->move) {
                case 1:
                    s->y++;
                    break;
                case 2:
                    s->x++;
                    break;
                case 4:
                    s->y--;
                    break;
                case 8:
                    s->x--;
                    break;
                }
                if (s->sideAreaA != 0 && s->sideAreaB != 0) {
                    Grid_GetSideAreaQuads(s, (s32 (*)[2])s->sideAreaA,
                            (s32 (*)[2])s->sideAreaB);
                }
                if (s->topArea != 0) {
                    Grid_BuildFootprintQuad(s, (s32 (*)[2])s->topArea);
                }
                s->flags |= 2; /* moving */
                s->move = 0;
                D_0023BF44 = 1; /* a room object started moving a square */
            }
        }
    }
    if (o->flags & 8) {
        *(Vec3 *)&o->mat[12] = *(Vec3 *)o->pos;
    }
}

/* NOT USED BY FILE 2: its own is in game/rooms/objects/grid_load_f2.c. */
/* Gives every room object of the current room its walls (Grid_AddCollision), after the code at 0x005E8600 (not in C
   yet) empties the old object walls.
   What the player sees: characters bump into the boxes where they now stand.
   When the game runs it: when an object is brought back, taken away or a push is reset (Grid_EnableById,
   Grid_Disable, Grid_ResetRequest).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_AddAllCollision(void) {
    s32 i;
    RoomExtraSlot *s;

    func_005E8600();
    for (s = gRoomObjects, i = 0; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == gOptions.room) {
            Grid_AddCollision(s);
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/rooms/objects/grid_find_by_id_f2.c. */
/* Finds the room object with number id among the 32 (its number is byte 2 of its record); returns it, or none (NULL,
   a pointer to nothing) when no object has that number or id is below 0.
   When the game runs it: when a script brings an object back or takes it away (Grid_EnableById, Grid_Disable).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
RoomExtraSlot *Grid_FindById(s8 id) {
    RoomExtraSlot *s;
    s32 i;

    if (id < 0) {
        return NULL;
    }
    for (s = gRoomObjects, i = 0; i < 32; i++, s++) {
        if (FIELD(s, u8, 0x2) == id) {
            return s;
        }
    }
    return NULL;
}

/* The next four functions tell whether room object s can move one square one way: 1 when every square just beyond
   that edge is on the grid and free (D_00710C00: the squares taken this frame, by the room and by the people
   standing there, Grid_RebuildOccupancy; a set mark is taken), 0 otherwise. The edge comes from the object's own size
   (flag 4) or its shape's squares. The push check (Grid_IsPushAllowed) asks the one for the way of the push. */
extern u32 D_00710C00[][3];

/* Whether room object s can move one square towards +column (across the room): every square of the column just
   beyond its edge, along its rows, must be on the grid and free.
   What the player sees: a box will not slide that way into a wall, another box or a person.
   When the game runs it: when a push that way is checked (Grid_IsPushAllowed).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_IsFreeBeyondPlusX(RoomExtraSlot *s) {
    PlaceCells *r;
    s32 x;
    s32 z;
    s32 zmax;
    s32 nz;
    u32 *row;

    if (s->flags & ROOM_OBJECT_OWN_SIZE) {
        x = s->x + s->w;
        z = s->y;
        zmax = s->y + (s->h - 1);
    } else {
        r = Grid_ResolveRotatedCells(s);
        x = s->x + r->x1;
        z = s->y + r->y0;
        zmax = s->y + (r->y1 - 1);
    }
    if (x >= gRoomGrid.unkC) {
        return 0;
    }
    nz = gRoomGrid.unkE;
    row = D_00710C00[x];
    for (; z <= zmax; z++) {
        if (z < 0 || z >= nz) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & row[z >> 5]) {
            return 0;
        }
    }
    return 1;
}

/* Whether room object s can move one square towards -column: every square of the column just before its first
   column, along its rows, must be on the grid and free (as Grid_IsFreeBeyondPlusX, the other way).
   What the player sees: a box will not slide that way into a wall, another box or a person.
   When the game runs it: when a push that way is checked (Grid_IsPushAllowed).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_IsFreeBeyondMinusX(RoomExtraSlot *s) {
    PlaceCells *r;
    s32 x;
    s32 z;
    s32 zmax;
    s32 n;
    u32 *row;

    if (s->flags & ROOM_OBJECT_OWN_SIZE) {
        x = s->x - 1;
        z = s->y;
        zmax = s->y + (s->h - 1);
    } else {
        r = Grid_ResolveRotatedCells(s);
        x = s->x + r->x0 - 1;
        z = s->y + r->y0;
        zmax = s->y + (r->y1 - 1);
    }
    if (x < 0) {
        return 0;
    }
    n = gRoomGrid.unkE;
    row = D_00710C00[x];
    for (; z <= zmax; z++) {
        if (z < 0 || z >= n) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & row[z >> 5]) {
            return 0;
        }
    }
    return 1;
}

/* Whether room object s can move one square towards +row (along the room's z): every square of the row just beyond
   its last row, along its columns, must be on the grid and free (as Grid_IsFreeBeyondPlusX, along the rows).
   What the player sees: a box will not slide that way into a wall, another box or a person.
   When the game runs it: when a push that way is checked (Grid_IsPushAllowed).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_IsFreeBeyondPlusZ(RoomExtraSlot *s) {
    PlaceCells *r;
    s32 x;
    s32 z;
    s32 xmax;
    s32 nx;

    if (s->flags & ROOM_OBJECT_OWN_SIZE) {
        x = s->x;
        xmax = s->x + (s->w - 1);
        z = s->y + s->h;
    } else {
        r = Grid_ResolveRotatedCells(s);
        x = s->x + r->x0;
        xmax = s->x + (r->x1 - 1);
        z = s->y + r->y1;
    }
    if (z >= gRoomGrid.unkE) {
        return 0;
    }
    nx = gRoomGrid.unkC;
    for (; x <= xmax; x++) {
        if (x < 0 || x >= nx) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & D_00710C00[x][z >> 5]) {
            return 0;
        }
    }
    return 1;
}

/* Whether room object s can move one square towards -row: every square of the row just before its first row, along
   its columns, must be on the grid and free (as Grid_IsFreeBeyondPlusX, along the rows, the other way).
   What the player sees: a box will not slide that way into a wall, another box or a person.
   When the game runs it: when a push that way is checked (Grid_IsPushAllowed).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_IsFreeBeyondMinusZ(RoomExtraSlot *s) {
    PlaceCells *r;
    s32 x;
    s32 z;
    s32 xmax;
    s32 nx;

    if (s->flags & ROOM_OBJECT_OWN_SIZE) {
        x = s->x;
        xmax = s->x + (s->w - 1);
        z = s->y - 1;
    } else {
        r = Grid_ResolveRotatedCells(s);
        x = s->x + r->x0;
        xmax = s->x + (r->x1 - 1);
        z = s->y + r->y0 - 1;
    }
    if (z < 0) {
        return 0;
    }
    nx = gRoomGrid.unkC;
    for (; x <= xmax; x++) {
        if (x < 0 || x >= nx) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & D_00710C00[x][z >> 5]) {
            return 0;
        }
    }
    return 1;
}

/* Whether room object number id can be pushed towards dir (1 +row, 2 +column, 4 -row, 8 -column): 1 yes, 0 no.
   No when it has mark 0x10 (a mark that stops pushes), when someone stands on it (standing, byte 0x1B, above 0), when
   its kind cannot be pushed (fewestPushers 0), when it is not pushed from that side, or when the squares beyond are
   not free (it first marks who stands where, Grid_RebuildOccupancy).
   When the game runs it: each time a push is classified (Grid_ClassifyPush).
   match: (kept this way to rebuild the original exactly) each answer is cut to one byte (a number from -128 to 127),
   as the original does.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
static s32 Grid_IsPushAllowed(s32 id, s32 dir) {
    s32 r;
    RoomExtraSlot *s;
    s32 d;

    s = &gRoomObjects[(u8)id & 0x1F];
    r = 0;
    if (s->used == 0 || (d = (u8)dir) == 0) {
        return 0;
    }
    if (s->flags & 0x10) {
        return 0;
    }
    if (s->standing > 0) {
        return 0;
    }
    if (gRoomObjTypes[s->kind].fewestPushers <= 0) {
        return 0;
    }
    Grid_RebuildOccupancy();
    switch (s->sides & d) {
    case 1:
        r = (s8)Grid_IsFreeBeyondPlusZ(s);
        break;
    case 2:
        r = (s8)Grid_IsFreeBeyondPlusX(s);
        break;
    case 4:
        r = (s8)Grid_IsFreeBeyondMinusZ(s);
        break;
    case 8:
        r = (s8)Grid_IsFreeBeyondMinusX(s);
        break;
    }
    return r;
}

/* How a push by character t on room object number id goes, by the way t faces:
   0 it can be pushed (and is not moving another way), 1 it cannot (not in use, mark 0x10, or the push is not allowed:
   Grid_IsPushAllowed), 2 it is already being pushed another way, 3 mark 0x20 is set (a second mark that stops
   pushes; what sets it is not worked out yet), 4 it is moving now (flag 2).
   What the player sees: the character pushes, shoves, joins, or lets go, as the answer says.
   When the game runs it: as the push steps decide what to do next (Grid_SettleSharedPusher, Char_JoinSharedGridPush,
   route_grid_slot_request_by_answer).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_ClassifyPush(s32 id, Actor *t) {
    s32 r;
    RoomExtraSlot *s;
    u8 m;
    u8 v;

    r = 1;
    s = &gRoomObjects[(u8)id & 0x1F];
    if (s->used == 0) {
        return r;
    }
    if (s->flags & 0x10) {
        return r;
    }
    if (s->flags & 2) {
        return 4;
    }
    if (s->flags & 0x20) {
        return 3;
    }
    m = (1 << (((s32)(u16)t->rot[1] + 0x2000) / 0x4000 & 3)) & s->sides;
    if (Grid_IsPushAllowed(id, m) != 0) {
        v = s->move;
        if (v == 0) {
            return 0;
        }
        r = 2;
        if (v == m) {
            r = 0;
        }
    }
    return r;
}

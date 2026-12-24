// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > rooms_route_search.c */
/* Finding the way from room to room (the scenario's route table), and two questions about the room's floor grid.

   How the games differ: File 2 has its own copy of search_room_route.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_set_routes_f2.h"

static s8 *Route_FindNodeList(s8 from, s8 *tbl);
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps);


/* One floor grid of the room: squares (cells) of a set size laid out from a corner. */
typedef struct {
    u32 cellWidth;      /* 0x00: a square's size left-right */
    u32 cellDepth;      /* 0x04: a square's size front-back */
    u32 ny;             /* 0x08: squares along left-right */
    u32 nx;             /* 0x0C: squares along front-back */
    u32 originX;        /* 0x10: the grid's corner, left-right */
    u32 originZ;        /* 0x14: the grid's corner, front-back */
    s32 **cells;        /* 0x18 */
    u8 *list;           /* 0x1C */
} CollGrid;

typedef struct {
    CollGrid g[2];
    s32 unk40[2];
} CollGrids;

extern CollGrids gCollGrids;

/* Finds which room to go to next on the way from one room to another, and by which door: used to send an enemy or
   a person on towards a room that is not next door.

   When the game runs it: whenever someone needs the next room on a route.
   In: from, the room it is in; to, the room it is going to; next, where the door's number is written. Out: the next
   room (to itself when it is next door), or -1 when it is already there or no way is found.

   How the route table reads (D_006D8EB0, one per scenario): a list, ended by NULL, with one entry per room. Each entry
   is the room's number and then three bytes for each neighbouring room (its number, a door number, the door to take
   from here), ended by -1. A neighbour named directly answers at once; otherwise search_room_route searches the table.

   Written this way so it rebuilds the original exactly; the game plays the same. match: the loop is written with gotos
   because that form compiles to the original.

   Games: Both games.
   Versions: Japanese. */
s8 Room_NextRoomOnRoute(s8 from, s8 to, s8 *next) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the loop is written with
       gotos because that form compiles to the original. */
    s32 steps;
    s8 *tbl = D_006D8EB0[gOptionsScenario[0]];
    s8 *p;
    s8 r;

    steps = 0;
    if (from == to) { /* already there */
        return -1;
    }
    /* A neighbour that is the goal: its door, at once. */
    if ((p = Route_FindNodeList(from, tbl)) != NULL) {
        goto test;
    loop:
        if (to == p[0]) {
            *next = p[2];
            return to;
        }
        p += 3;
    test:
        if (p[0] != -1) {
            goto loop;
        }
    }
    /* Otherwise search. */
    r = search_room_route(from, to, tbl, 0, &steps);
    *next = steps - 1;
    return r;
}

/* NOT USED BY FILE 2: its own is in game/rooms/enemy_set_routes_f2.c. */
/* Searches the scenario's route table for a way from one room to another, trying each neighbour in turn and
   going deeper from it (up to 128 rooms deep). A room already on the way is not entered again (D_0070E650 holds the
   rooms on the way so far).

   When the game runs it: from Room_NextRoomOnRoute, when the goal is not next door; it calls itself for each step
   deeper.
   In: from, the room to search from; to, the goal; tbl, the scenario's route table; depth, how deep this call is;
   steps, where the answer's door is written (plus one; 0 while nothing is found). Out: the first room to go to on the
   way found, or -1.

   How the games differ: File 2 has its own copy (enemy_set_routes_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps) {
    s32 i;
    s8 *p;

    /* Already on the way: do not go round in a circle. */
    for (i = 0; i < depth; i++) {
        if (D_0070E650[i] == from) {
            return -1;
        }
    }
    D_0070E650[depth] = from; /* note this room as on the way */
    if ((p = Route_FindNodeList(from, tbl)) != NULL) {
        /* Each neighbour in turn, until a way is found: the goal itself, or a search from it. */
        for (; p[0] != -1 && *steps == 0; p += 3) {
            if (to == p[0]) {
                *steps = p[1] + 1;
            } else if (depth + 1 < 0x80) {
                search_room_route(p[0], to, tbl, depth + 1, steps);
            }
        }
        /* Found: answer the neighbour just tried (the loop has moved past it) and its door. */
        if (*steps != 0) {
            *steps = p[-1] + 1;
            return p[-3];
        }
    }
    return -1;
}

/* Finds a room's entry in a route table.

   In: v, the room's number; strings, the table (a list of entries, ended by NULL; each starts with its room's number).
   Out: the entry's neighbour list (the bytes after the room's number), or NULL when the room has none.

   Games: Both games.
   Versions: Japanese. */
static s8 *Route_FindNodeList(s8 v, s8 *strings) {
    s8 **list = (s8 **)strings;
    s8 *p;

    for (p = *list++; p != NULL; p = *list++) {
        if (*p++ == v) {
            return p;
        }
    }
    return NULL;
}

/* Tells whether a room's route entry has a neighbour with a given door number (the second of its three bytes).

   When the game runs it: from scripted_jobs.c, to check a scripted person's door target.
   In: from, the room; id, the door number. Out: 1 if one does, 0 if not.

   Written this way so it rebuilds the original exactly; the game plays the same. match: Route_FindNodeList is static
   so that its registers are known here (the original keeps id in a2 across the call).

   Games: Both games.
   Versions: Japanese. */
s32 Room_NodeNamesNeighbour(s8 from, s8 id) {
    s8 *p = Route_FindNodeList(from, D_006D8EB0[gOptionsScenario[0]]);

    if (p != NULL) {
        for (; p[0] != -1; p += 3) {
            if (p[1] == id) {
                return 1;
            }
        }
    }
    return 0;
}

/* Coll_CellQuarter: Coll_ stands for collision.
   Tells which quarter of its square of the room's floor grid a place is in.

   The room's floor is cut into a grid of squares ("cells"), for finding the walls and floors near a place quickly.
   In: p, the place. Out: 0 to 3: 1 is added in the square's far half left-right, 2 in its far half front-back.

   Games: Both games.
   Versions: Japanese. */
s32 Coll_CellQuarter(const f32 *p) {
    s32 cz;
    f32 dx;
    s32 cx;
    f32 dz;
    s32 r;
    u32 w;
    u32 d;

    s32 grid = 0; /* always the first grid; a variable in the original: the loads keep its order */

    /* Which square it is in, and how far into the grid; then is it past the middle of that square? */
    r = 0;
    dz = p[2] - gCollGrids.g[grid].originZ;
    d = gCollGrids.g[grid].cellDepth;
    cz = dz / d;
    w = gCollGrids.g[grid].cellWidth;
    dx = p[0] - gCollGrids.g[grid].originX;
    cx = dx / w;
    if (!(dx < w / 2 + cx * w)) {
        r = 1;
    }
    if (!(dz < d / 2 + cz * d)) {
        r += 2;
    }
    return r;
}

/* Coll_IsOverGrid0: Coll_ stands for collision.
   Tells whether a place lies over the room's first floor grid.

   In: p, the place. Out: 1 if it does, 0 if it is outside the grid.

   Games: Both games.
   Versions: Japanese. */
s32 Coll_IsOverGrid0(const f32 *p) {
    s32 r;

    if (p[0] < gCollGrids.g[0].originX || p[2] < gCollGrids.g[0].originZ) {
        r = 0;
    } else if (p[0] < gCollGrids.g[0].originX + gCollGrids.g[0].cellWidth * gCollGrids.g[0].ny &&
               p[2] < gCollGrids.g[0].originZ + gCollGrids.g[0].cellDepth * gCollGrids.g[0].nx) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

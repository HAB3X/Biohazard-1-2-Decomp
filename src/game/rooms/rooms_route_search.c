// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > rooms_route_search.c */
/* Finding the way from room to room (the scenario's route table), and two questions about the room's floor grid.

   How the games differ: File 2 has its own copy of search_room_route.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "coll_grid.h"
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



/* Finds which room to go to next on the way from one room to another, and by which door: used to send an enemy or
   a person on towards a room that is not next door.

   When the game runs it: whenever an enemy or a helper character needs the next room on a route (an enemy waiting
   at a door, an enemy following its route, the map marks of enemies and helpers). You see it when a zombie comes
   through the right door after you.
   In: from, the room it is in; to, the room it is going to; next, where the door's number is written. Out: the next
   room (to itself when it is next door), or -1 when it is already there or no way is found.
   Name: worked out from what it does (first given by a fan's label list).

   How the route table reads (one table per scenario, in the game's data): a list, ended by an empty entry (NULL),
   with one entry per room. Each entry is the room's number and then three bytes for each neighbouring room (its
   number, a door number, the door to take from here), ended by -1. A neighbour named directly answers at once;
   otherwise search_room_route searches the table.

   Code note: match: (kept this way to rebuild the original exactly) the loop is written with jumps (goto) because
   only that form builds the original's code.

   Games: Both games.
   Versions: Japanese. */
s8 Room_NextRoomOnRoute(s8 from, s8 to, s8 *next) {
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
   going deeper from it (up to 128 rooms deep). A room already on the way is not entered again (a list of up to 128
   rooms, kept by the game, holds the rooms on the way so far).

   When the game runs it: from Room_NextRoomOnRoute, when the goal is not next door. To look further, it starts a new
   search of its own from each neighbour (it calls itself), one room deeper each time, until a way is found.
   In: from, the room to search from; to, the goal; tbl, the scenario's route table; depth, how many rooms deep this
   search is; steps, where the door to take is written. It is stored as the door's number plus one, so that 0 can
   stand for "nothing found yet". Out: the first room to go to on the way found, or -1.
   Name: worked out from what it does.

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

   Used by the route searches in this file and File 2's copy of search_room_route. Name: worked out from what it does
   (first given by a fan's label list).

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

   When the game runs it: when a helper character follows you through a door (Npc_FollowThroughDoor), to check
   whether that door leads on from its room.
   In: from, the room; id, the door number. Out: 1 if one does, 0 if not.
   Name: worked out from what it does (first given by a fan's label list).

   Code note: match: (kept this way to rebuild the original exactly) Route_FindNodeList is private to this file
   (static), so the compiler knows which working places it leaves alone and keeps id in one of them across the call,
   as the original does.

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
   Tells which quarter of its square of the room's floor grid a place is in. Coll_ in the name stands for collision.

   The room's floor is cut into a grid of squares ("cells"), for finding the walls and floors near a place quickly.
   In: p, the place. Out: 0 to 3: 1 is added in the square's far half left-right, 2 in its far half front-back.

   The collision tests for round shapes ask it (Coll_SweepSphereContacts and the test of the four squares nearest a
   place), so they check the right neighbouring squares. Name: worked out from what it does.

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

    s32 grid = 0; /* always the first grid. match: kept as a named number, as the original reads it, so the reads
                     come in the original's order */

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
   Tells whether a place lies over the room's first floor grid. Coll_ in the name stands for collision.

   In: p, the place. Out: 1 if it does, 0 if it is outside the grid.

   The collision tests for round shapes ask it (Coll_SweepSphereContacts and the test of the four squares nearest a
   place) before they read the grid. Name: worked out from what it does.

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

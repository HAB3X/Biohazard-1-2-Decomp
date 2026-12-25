/* BOTH GAMES | game > rooms > rooms_route_lists.c */
/* Enemies that walk from room to room on their own (an enemy set's route): the list of rooms each one walks
   round, where it is on that list, the rooms either side of it, how long it waits, and the first step of its walk.

   An "enemy set" is one row of gEnemySets: one place an enemy can appear at, and what the game remembers about that
   enemy while it is not in the player's room. Its "route work" is the small record that says where it is going on its
   route and how long it still waits (EnemySetRouteWork in enemy_set_routes.h).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "game_rooms_decls.h"
#include "rooms_route_lists_decls.h"
#include "enemy.h"
#include "enemy_set_routes.h"

extern u8 gEnemySetTimer[0x100];    /* per enemy set: its wait timer (0xFF: off) */
/* The route lists: by scenario, then by the enemy type's number for the room, then by the set's route number (byte
   0x5D). Each list is rooms in the order the enemy walks them, ended by a negative number. */
extern s8 **gScenarioRouteLists[];
void write_record_pose(EnemySet *e, f32 *pos, s32 a, s32 b, s8 c);
void EnemySet_PlaceOnRoute(void);

/* Finds the list of rooms an enemy set walks round, for the scenario being played.

   When the game runs it: when a wandering enemy is set up or moves on to its next room.
   In: the enemy set. Out: its list of rooms (ended by a negative number), or NULL when this enemy has no route.

   Games: Both games.
   Versions: Japanese. */
s8 *EnemySet_FindRouteList(EnemySet *s) {
    /* The enemy type's number for this room (0xFFFF: the scenario has no such type here). */
    u16 m = lookup_halfword_from_one_two_matching((s8)s->type, s->room);
    s8 **t;
    s8 *list;

    if (m == 0xFFFF) {
        return NULL;
    }
    /* The scenario's lists for that type. */
    t = (s8 **)gScenarioRouteLists[gOptions.scenario][m];
    if (t == NULL) {
        return NULL;
    }
    /* This set's own list, by its route number (byte 0x5D). */
    list = t[s->unk5B[2]];
    if (list == NULL) {
        return NULL;
    }
    /* An empty list counts as none. */
    if (list[0] < 0) {
        return NULL;
    }
    return list;
}

/* Finds where a room is on a route list.
   In: the room, and the list (ended by a negative number). Out: its place on the list (0 first), or -1 when the room
   is not on it.

   Games: Both games.
   Versions: Japanese. */
s8 Route_FindRoom(s8 room, s8 *list) {
    s8 i;
    s8 r;

    i = 0;
    r = -1;
    for (; list[i] >= 0; i++) {
        if (room == list[i]) {
            r = i;
            break;
        }
    }
    return r;
}

/* Finds the rooms just before and just after a place on an enemy's route, so the game knows where it came from and
   where it goes next.

   In: o, the enemy set; ring, its route list; at, its place on the list. Out (three rooms): out[0] the room before,
   out[1] the set's own room, out[2] the room after. The list goes round: before the first room is the last, after the
   last is the first. A list that ends with 0 rather than a negative number has no way round: the enemy stays in its
   own room at that end.

   Games: Both games.
   Versions: Japanese. */
void Route_RoomsEitherSide(u8 *o, s8 *ring, s8 at, s8 *out) {
    s8 i;

    /* The set's own room (byte 0x22). */
    out[1] = o[0x22];
    /* The room before: at the start of the list, step to its end. */
    i = at - 1;
    if (i < 0) {
        for (i = 0; ring[(s8)(s32)i] > 0; i++) {
        }
    }
    if ((out[0] = ring[(s8)(s32)i]) <= 0) {
        if (out[0] == 0) {
            out[0] = out[1];    /* the list ends with 0: no room before, stay */
        } else {
            out[0] = ring[(s8)(s32)i - 1];  /* past the end marker: the last room */
        }
    }
    /* The room after: past the end, back to the first room (or stay when the list ends with 0). */
    if ((out[2] = ring[at + 1]) <= 0) {
        if (out[2] == 0) {
            out[2] = out[1];
        } else {
            out[2] = ring[0];
        }
    }
}

/* Starts an enemy set's wait before it walks on: ten times its own wait number (the two bytes at 0x3C), or 150
   frames when that number is not above 0.
   In: the enemy set and its route work.

   Games: Both games.
   Versions: Japanese. */
void EnemySet_StartRouteWait(EnemySet *e, EnemySetRouteWork *t) {
    s16 n = FIELD(e, s16, 0x3C) * 10;

    t->wait = n;
    if (n <= 0) {
        t->wait = 150;
    }
}

/* How many frames an enemy of this type waits at a closed door before it tries again: 30 for most types, 90 for type
   1 (gEnemyTypeRouteWait, one number per type).

   Games: Both games.
   Versions: Japanese. */
s16 EnemySet_RouteWaitValue(EnemySet *e) {
    return gEnemyTypeRouteWait[e->type];
}

/* Answers 1 when this enemy comes back after it dies (the set's respawn byte is 1), else 0.

   Games: Both games.
   Versions: Japanese. */
s8 EnemySet_Respawns(EnemySet *e) {
    s8 r = 0;

    if (e->respawn == 1) {
        r = 1;
    }
    return r;
}

/* Puts a wandering enemy on its route at the start: picks the route point nearest to where it stands and a point to
   walk to, starts its wait, and records its new position.

   In: e, the enemy set; t, its route work; a and b, passed on to write_record_pose; v, three rooms (as
   Route_RoomsEitherSide gives them: before, its own, after); c, passed on to write_record_pose.

   Games: Both games.
   Versions: Japanese. */
void EnemySet_StartRouteWork(EnemySet *e, EnemySetRouteWork *t, s32 a, s32 b, s8 *v, s32 c) {
    f32 pos[3];

    /* Where it stands now (the set keeps whole numbers). */
    pos[0] = e->pos[0];
    pos[1] = e->pos[1];
    pos[2] = e->pos[2];
    /* The nearest route point in its room, then the point it walks to (pos is moved there). */
    t->nearestPoint = Route_FindNearestPoint(pos, v[1], v[2], v[0]);
    t->endPoint = Route_PickPointNearby(pos, v[1], v[2], v[0], (s8)t->nearestPoint);
    EnemySet_StartRouteWait(e, t);
    /* Record the new position (and tell the other players). */
    write_record_pose(e, pos, a, b, (s8)c);
    t->step = 0;
}

/* Picks the first step of an enemy set's route work, by its state.

   When the game runs it: when the scenario starts an enemy set's route work (route kind 3).
   In: the enemy set and its route work. Out: always 0. The step it picks:
     8     the set is not let out yet (its released byte is 0);
     0x14  it is dead and comes back (dead bit 0, and EnemySet_Respawns);
     0x15  it is dead for good (dead bit 0);
     0x16  dead bit 1 is set (what that bit is is not known yet);
     0xA   otherwise, once its route is set up, when D_0048BF88 is set (it is left as it was when that is 0).

   How the games differ: File 1 also has Room_ChooseRecordStep (rooms_2.c), which picks the same steps but starts the
   route with EnemySet_PlaceInRoom.

   Games: Both games.
   Versions: Japanese. */
s32 EnemySet_InitRouteWorkPhase(EnemySet *e, EnemySetRouteWork *t) {
    if (e->released == 0) {
        t->step = 8;
    } else if (e->dead & 1) {
        if (EnemySet_Respawns(e)) {
            t->step = 0x14;
        } else {
            t->step = 0x15;
        }
    } else if (e->dead & 2) {
        t->step = 0x16;
    } else {
        /* Start it on its route (rooms_2.c; called with no arguments, as the original does). */
        EnemySet_PlaceOnRoute();
        if (D_0048BF88[0] != 0) {
            t->step = 10;
        }
    }
    return 0;
}

/* Moves an enemy set on to the next room of its route list (its route node, byte 0x40), back to the first room after
   the last.

   Games: Both games.
   Versions: Japanese. */
void EnemySet_AdvanceRouteCursor(EnemySet *e, s8 *list) {
    e->routeNode++;
    if (list[e->routeNode] < 0) {
        e->routeNode = 0;
    }
}

/* Answers 1 when an enemy set is dead (dead bit 0), comes back after it dies (respawn 1) and its wait timer is off
   (0xFF), else 0.

   Games: Both games.
   Versions: Japanese. */
s8 EnemySet_DeadRespawnsNoTimer(EnemySet *e) {
    s8 r = 0;

    if ((e->dead & 1) && e->respawn == 1 && gEnemySetTimer[e->index] == 0xFF) {
        r = 1;
    }
    return r;
}

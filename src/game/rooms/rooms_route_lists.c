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
/* The route lists: by scenario, then by the enemy type's number for the room, then by the set's route number. Each
   list is rooms in the order the enemy walks them, ended by a negative number. */
extern s8 **gScenarioRouteLists[];
void write_record_pose(EnemySet *e, f32 *pos, s32 a, s32 b, s8 c);
void EnemySet_PlaceOnRoute(EnemySet *e, EnemySetRouteWork *t);

/* Finds the list of rooms an enemy set walks round, for the scenario being played.

   When the game runs it: when a wandering enemy is set up or moves on to its next room (zombies, Thanatos, File 2's
   enemy 45, the enemy list). You see it later, when the enemy turns up in another room.
   In: the enemy set. Out: its list of rooms (ended by a negative number), or NULL when this enemy has no route.
   Name: worked out from what it does (first given by a fan's label list).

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
    /* This set's own list, by its route number. */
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

   Runs when a wandering enemy's route starts (start_enemy_set_route, EnemySet_PlaceOnRoute) and when the enemy list
   looks a route up. Name: worked out from what it does.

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

   Runs when a wandering enemy's route starts (start_enemy_set_route, EnemySet_PlaceOnRoute) and when an enemy looks
   for the door to its next room (Enemy_FindNextRouteDoorPose). Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Route_RoomsEitherSide(u8 *o, s8 *ring, s8 at, s8 *out) {
    s8 i;

    /* The set's own room (kept in the set's record). */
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

/* Starts an enemy set's wait before it walks on: its own wait number (from the set) times 10 frames, so each unit is
   a third of a second at 30 frames a second; or 150 frames (5 seconds) when that number is not above 0.
   In: the enemy set and its route work.

   Runs when a wandering enemy is put on its route or reaches the next room (EnemySet_PlaceOnRoute,
   EnemySet_StartRouteWork, advance_enemy_set_route). You see it as the pause before the enemy moves on.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void EnemySet_StartRouteWait(EnemySet *e, EnemySetRouteWork *t) {
    s16 n = FIELD(e, s16, 0x3C) * 10;

    t->wait = n;
    if (n <= 0) {
        t->wait = 150;
    }
}

/* How many frames an enemy of this type waits at a closed door before it tries again: 30 (1 second at 30 frames a
   second) for most types, 90 (3 seconds) for enemy type 1 (gEnemyTypeRouteWait, one number per type).

   Runs from the door waits of a wandering enemy (EnemySet_WaitAtDoor, poll_enemy_set_door_gate and others).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s16 EnemySet_RouteWaitValue(EnemySet *e) {
    return gEnemyTypeRouteWait[e->type];
}

/* Answers 1 when this enemy comes back after it dies (the set's respawn byte is 1), else 0. Asked when an enemy set's
   route work starts (Room_ChooseRecordStep, EnemySet_InitRouteWorkPhase). Name: worked out from what it does.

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

   In: e, the enemy set; t, its route work; a, b and c, three more values for the record of its pose
   (write_record_pose; what they hold is not known yet); v, three rooms (as Route_RoomsEitherSide gives them: before,
   its own, after).

   Runs from the route step machines (File 1's service_record_route_substates_... and
   advance_record_route_work_phase_..., File 2's EnemySet_RunRouteSteps) when an enemy that came back starts its walk
   again.
   Name: worked out from what it does.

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

   When the game runs it: when the scenario starts an enemy set's route work (route kind 3). You see nothing at once;
   the step decides whether the enemy later walks, waits or stays gone.
   In: the enemy set and its route work. Out: always 0. The step numbers are those of the route step machine that
   runs each frame; the step it picks:
     8   the set is not let out yet (its "released" byte is 0);
     20  it is dead and will come back (its "dead" bit is set, and EnemySet_Respawns);
     21  it is dead for good (its "dead" bit is set);
     22  its second dead bit is set (what that bit stands for is not known yet);
     10  otherwise, once its route is set up, while a byte that the end of an event scene clears is set (with that
         byte 0 the step is left as it was).
   Name: worked out from what it does (first given by a fan's label list).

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
        /* Start it on its route (rooms_2.c). */
        EnemySet_PlaceOnRoute(e, t);
        if (D_0048BF88[0] != 0) {
            t->step = 10;
        }
    }
    return 0;
}

/* Moves an enemy set on to the next room of its route list (its place on the list), back to the first room after the
   last.

   Runs when a wandering enemy goes through a door to its next room (zombies, Thanatos, File 2's enemy 45,
   advance_enemy_set_route). Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void EnemySet_AdvanceRouteCursor(EnemySet *e, s8 *list) {
    e->routeNode++;
    if (list[e->routeNode] < 0) {
        e->routeNode = 0;
    }
}

/* Answers 1 when an enemy set is dead, comes back after it dies (its respawn byte is 1) and has no wait timer running
   (its timer reads 0xFF, "off"), else 0. Such an enemy is ready to start coming back: the route step machines (File
   1's service_record_route_substates_... and advance_record_route_work_phase_..., File 2's EnemySet_RunRouteSteps) ask
   it before they start its walk again. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 EnemySet_DeadRespawnsNoTimer(EnemySet *e) {
    s8 r = 0;

    if ((e->dead & 1) && e->respawn == 1 && gEnemySetTimer[e->index] == 0xFF) {
        r = 1;
    }
    return r;
}

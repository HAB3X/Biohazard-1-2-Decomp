/* FILE 1 ONLY | game > rooms > enemy_set_routes_f1.c */
/* Enemy sets that walk from room to room, File 1.

   An enemy set that is not in the room can keep walking a route of rooms. The route is a list of room numbers, each
   pair of neighbours is joined by a door, and the set's room number and route cursor say where it is. These functions
   are File 1's part of that code, in the game's order; the rest of it is in rooms_2.c to rooms_route_search.c:
   - run_hellfire_enemy_set_operation is Hellfire's call into the route code (its mode
     picks the step; the name is the original's, the game's own description of it is not known);
   - start_enemy_set_route puts a set on its route at the room's respawn point;
   - EnemySet_RunRouteSteps runs one step of the walk;
   - poll_enemy_set_door_gate and poll_enemy_set_two_way_door say whether the set may go through the next door. The
     step that sets a set up for its next walk is in scenario_room_tasks_f1.c: the original compiled it there, with
     another declaration of the door lookup. */

#include "common.h"
#include "world_state.h"
#include "enemy_set_routes.h"
#include "enemy_set_run_route_steps_f1_decls.h"
#include "gamedecl.h"
#include "vu0.h"



/* While the gate byte is 0, mode 0 chooses the enemy set's interaction step and mode 1 runs its route step; returns the
   step's result, or 0.
   File 1 only. */
s32 run_hellfire_enemy_set_operation(s32 a, s32 b, s32 gate, s32 mode) {
    s32 ret = 0;
    s32 m = mode & 0xFF;

    if (m == 0) {
        if (gate & 0xFF) {
            ret = 0;
        } else {
            ret = Room_ChooseRecordStep();
        }
    }
    if (m == 1) {
        if (gate & 0xFF) {
            return ret;
        }
        ret = Leechman_MoveToNextRoom((void *)a, (void *)b);
        return ret;
    }
    return ret;
}

/* Returns the value that goes with an enemy type when it goes through a door (60 for most types).
   File 1 only. */
s32 get_enemy_type_route_value(EnemySet *s) {
    return gEnemyTypeRouteValue[s->type];
}

/* Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the
   nearest route point and a jittered end point, sets its wait to 30 times the seconds it holds and writes its pose.
   File 1 only. */
void start_enemy_set_route(EnemySet *rec, EnemySetRouteWork *place) {
    s8 node[3];
    f32 pos[3];
    s8 *seq;
    s8 at;
    s8 *p2;
    s8 *p1;
    RelocRecord *r;

    if ((seq = EnemySet_FindRouteList(rec)) != NULL) {
        at = Route_FindRoom(rec->room, seq);
        if (at >= 0) {
            Route_RoomsEitherSide((u8 *)rec, seq, at, node);
            r = (RelocRecord *)Epp_LookUpRespawnPoint(rec->room,
                                                                                gWorldState.roomVariant[rec->room],
                                                                                rec->params[9]);
            if (r != NULL) {
                /* Written this way so it rebuilds the original exactly; the game plays the same. match: p1 and p2
                   keep the nodes' addresses in registers; node[1] and node[2] do not. */
                p2 = &node[2];
                p1 = &node[1];
                pos[0] = r->pos[0];
                pos[1] = r->pos[1];
                pos[2] = r->pos[2];
                place->nearestPoint =
                    Route_FindNearestPoint(pos, *p1, *p2, node[0]);
                place->endPoint = Route_PickPointNearby(
                    pos, *p1, *p2, node[0], (s8)place->nearestPoint);
                place->wait = *(s16 *)&rec->unk3Ba[1] * 30;
                rec->dead &= 0xFC;
                EnemySet_SetPoseResetAndTell(rec, pos, rec->maxHp, rec->dead, at);
            }
        }
    }
}

/* Runs one step of an enemy set's walk along its route of rooms, for a set that is not in our room: it waits at each
   point, passes doors and breaks those that are shut, and when it has died or was left behind it comes back at the
   right place. Returns 1 when it has gone on to another room, else 0.
   Name: worked out from what it does (its twin in File 2 has it).
   File 1 only. */
s32 EnemySet_RunRouteSteps(void *set, void *work) {
    EnemySetRouteWork *w = work;
    s8 tri[3];
    f32 pos[3];
    EnemySet *rec = set;
    s32 ret = 0;
    s8 *p2;
    s8 at;
    s8 *seq;

    if ((seq = EnemySet_FindRouteList(rec)) == NULL) {
        return 0;
    }
    switch (w->step) {
    case 0:
        if (rec->released == 0) {
            w->step = 8;
            break;
        }
        if (rec->dead & 1) {
            if (EnemySet_Respawns(rec)) {
                w->step = 0x14;
            } else {
                w->step = 0x15;
            }
            break;
        }
        if (rec->dead & 2) {
            w->step = 0x16;
            break;
        }
        if (D_0048BF88[0] != 0) {
            w->step = 0xA;
            break;
        }
        if (w->endPoint < 0) {
            return 0;
        }
        if (rec->routeNode == 0xFF) {
            return 0;
        }
        Route_RoomsEitherSide((u8 *)rec, seq, (s8)rec->routeNode, tri);
        if (--w->wait <= 0) {
            EnemySet_StartRouteWait(rec, w);
            if (w->endPoint == 0) {
                w->nearestPoint = (u16)w->nearestPoint + 1; /* match: read without its sign */
                w->endPoint = Route_PickPointNearby(
                    pos, tri[1], tri[2], tri[0], (s8)w->nearestPoint);
                EnemySet_MoveAndTell(rec, pos);
            } else {
                w->step++;
                w->wait = 0x5A;
            }
        }
        break;
    case 1:
        Route_RoomsEitherSide((u8 *)rec, seq, (s8)rec->routeNode, tri);
        p2 = &tri[2];
        switch ((s8)poll_enemy_set_door_gate(rec, w, *p2)) {
        case 1:
            advance_enemy_set_route(rec, w, *p2, seq);
            w->step = 0;
            ret = 1;
            break;
        case -1:
            w->step++;
            break;
        }
        break;
    case 2:
        Route_RoomsEitherSide((u8 *)rec, seq, (s8)rec->routeNode, tri);
        p2 = &tri[2];
        if (poll_enemy_set_two_way_door(rec, w, *p2)) {
            advance_enemy_set_route(rec, w, *p2, seq);
            w->step = 0;
            ret = 1;
        }
        break;
    case 8:
        if (rec->released != 0) {
            EnemySet_PlaceOnRoute(rec, w);
        }
        break;
    case 0xA:
        if (D_0048BF88[0] == 0) {
            EnemySet_PlaceOnRoute(rec, w);
        }
        break;
    case 0x14:
        if (EnemySet_DeadRespawnsNoTimer(rec)) {
            w->step = 0;
            start_enemy_set_route(rec, w);
        }
        break;
    case 0x15:
        if ((seq = EnemySet_FindRouteList(rec)) == NULL) {
            return 0;
        }
        at = Route_FindRoom((s8)rec->room, seq);
        if (at < 0) {
            return 0;
        }
        Route_RoomsEitherSide((u8 *)rec, seq, (s8)rec->routeNode, tri);
        if (rec->room == tri[1]) {
            at = (s8)rec->routeNode;
        }
        Route_RoomsEitherSide((u8 *)rec, seq, at, tri);
        if (gEnemySetTimer[rec->index] == 0xFF) {
            EnemySet_StartRouteWork(rec, w, rec->maxHp, 0, tri, at);
            w->step = 0;
        }
        break;
    case 0x16:
        if ((seq = EnemySet_FindRouteList(rec)) == NULL) {
            return 0;
        }
        at = Route_FindRoom((s8)rec->room, seq);
        if (at < 0) {
            return 0;
        }
        Route_RoomsEitherSide((u8 *)rec, seq, (s8)rec->routeNode, tri);
        if (rec->room == tri[1]) {
            at = (s8)rec->routeNode;
        }
        Route_RoomsEitherSide((u8 *)rec, seq, at, tri);
        EnemySet_StartRouteWork(rec, w, rec->hp, rec->dead & ~2, tri, at);
        w->step = 0;
        break;
    }
    return ret;
}

/* The gate of an enemy set walking along a route to room `to`: counts its wait down. While the wait still runs, or when
   the route has no door to `to`, answers 0. When the wait has run out it answers 1 (go on), or -1 and reloads the
   wait when the next door's edge has one of two flags set (the code treats them as "blocked"; what they are for is not
   known).
   File 1 only. */
s32 poll_enemy_set_door_gate(EnemySet *rec, EnemySetRouteWork *t, s8 to) {
    s32 r = 0;
    s8 next;

    if (Room_NextRoomOnRoute(rec->room, to, &next) < 0) {
        return 0;
    }
    if (--t->wait <= 0) {
        if (next < 0x10 && (Route_Word3BitSet(rec->room, next) != 0 ||
                            Route_Word0BitSet(rec->room, next) != 0)) {
            t->wait = EnemySet_RouteWaitValue(rec);
            r = -1;
        } else {
            r = 1;
        }
    }
    return r;
}

/* Checks that the route has a door to the target room in both directions. When the wait runs out it reloads it and
   gives both ends of the door the enemy type's value (and tells the other players); answers 1 when neither door bit is
   set at the target.
   File 1 only. */
s32 poll_enemy_set_two_way_door(EnemySet *rec, EnemySetRouteWork *place, s8 to) {
    s8 edgeFwd;
    s8 edgeBack;
    s32 aux;
    s32 r = 0;

    if (Room_NextRoomOnRoute(rec->room, to, &edgeFwd) < 0) {
        return 0;
    }
    if (Room_NextRoomOnRoute(to, rec->room, &edgeBack) < 0) {
        return 0;
    }
    if (--place->wait <= 0) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the value is cut to
           16 bits once, as the original does, before it goes to both calls. */
        aux = (s16)get_enemy_type_route_value(rec);
        place->wait = EnemySet_RouteWaitValue(rec);
        Switch_HoldCounter(rec->room, edgeBack, aux);
        Switch_HoldCounter(to, edgeFwd, aux);
    }
    if (Route_Word3BitSet(to, edgeFwd) == 0 &&
        Route_Word0BitSet(to, edgeFwd) == 0) {
        r = 1;
    }
    return r;
}

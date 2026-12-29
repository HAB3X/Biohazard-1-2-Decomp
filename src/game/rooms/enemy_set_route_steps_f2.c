// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > enemy_set_route_steps_f2.c */
/* File 2's routes of enemy sets from room to room: the next room on the way, and the route all of a kind walk. */

#include "common.h"
#include "enemy_set_route_steps_f2.h"

/* The next room on the way from one room to another in the scenario's routes, with the door's number in that room and
   in this one. -1 when there is none or it is there.
   Runs when func_006B2B60 calls it. */
s8 Room_FindRouteStep(s8 from, s8 to, s8 *farDoor, s8 *nearDoor) {
    s32 steps;
    s8 *p;
    s8 *tbl;
    s8 r;

    tbl = D_006D8EB0[gOptionsScenario[0]];
    steps = 0;
    if (from == to) {
        return -1;
    }
    p = Route_FindNodeList(from, tbl);
    if (p != NULL) {
        while (*p != -1) {
            if (to == *p) {
                *farDoor = p[2];
                *nearDoor = p[1];
                return to;
            }
            p += 3;
        }
    }
    r = search_room_route(from, to, tbl, 0, &steps);
    *farDoor = steps - 1;
    p = Route_FindNodeList(r, D_006D8EB0[gOptionsScenario[0]]);
    if (p != NULL) {
        while (*p != -1) {
            if (*p == from && p[2] == *farDoor) {
                *nearDoor = p[1];
                return r;
            }
            p += 3;
        }
    }
    return -1;
}

/* Starts an enemy set on the fixed route D_00753180: finds its room there and picks its first and last point; off the
   route when the room is not on it. Always 0. Runs when EnemySet_RunWildThingsOp calls it. */
s32 EnemySet_StartOnFixedRoute(void *set, RouteStepWork *w) {
    s8 tri[3];
    s8 at;
    s8 *list;
    f32 pos[3];
    s8 *p2;
    EnemySet *rec;
    s8 *p1;
    rec = set;
    if (((EnemySet *)set)->dead & 1) {
        return 0;
    }
    w->wait = (!gOptionsHalfRate[0]) ? (300) : (150);
    list = D_00753180;
    at = Route_FindRoom((s8)rec->room, list);
    if (at < 0) {
        rec->routeNode = 0xFF;
        EnemySet_SetByte40AndSend(rec, rec->routeNode);
        return 0;
    }
    Route_RoomsEitherSide((u8 *)rec, list, (s8)rec->routeNode, tri);
    p1 = &tri[1];
    if (rec->room == *p1) {
        at = (s8)rec->routeNode;
    }
    Route_RoomsEitherSide((u8 *)rec, list, at, tri);
    p2 = &tri[2];
    pos[0] = rec->pos[0];
    pos[1] = rec->pos[1];
    pos[2] = rec->pos[2];
    w->nearest = Route_FindNearestPoint(pos, *p1, *p2, tri[0]);
    w->end = Route_PickPointNearby(pos, *p1, *p2, tri[0], (s8)w->nearest);
    write_record_position_flags(rec, pos, 0, at);
    w->unk18 = 0;
    return 0;
}

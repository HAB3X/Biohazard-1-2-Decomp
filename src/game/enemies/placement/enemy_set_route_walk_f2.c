// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > placement > enemy_set_route_walk_f2.c */
/* How File 2's enemy sets go on along their route. */

#include "common.h"
#include "enemy_set_route_walk_f2.h"

/* Once in a while: takes a set to the next point of its room, or to the next room of the route when there is none left.
   Returns 1 when it changed the room.
   File 2 only. */
s32 EnemySet_WalkFixedRoute(void *who, RouteStepWork *w) {
    s8 tri[3];
    f32 pos[3];
    u8 room;
    s8 *list;
    s8 to;
    s8 door;
    RouteSet *set;
    s8 next;

    set = who;
    if (set->room != 4) {
        set->unk20 = 1;
    }
    if (D_4912C8[0] != 0) {
        return 0;
    }
    if (set->active == 0) {
        return 0;
    }
    if (set->at == 0xFF) {
        return 0;
    }
    if (set->flags45 & 1) {
        return 0;
    }
    if ((gEventFlags[1] & 0x400000) && !(gEventFlags[1] & 0x800000)) {
        return 0;
    }
    if (--w->wait > 0) {
        return 0;
    }
    list = D_00753180;
    build_previous_current_next_route_node((void *)set, list, (s8)set->at, tri);
    w->wait = gOptionsHalfRate[0] ? 150 : 300;
    if (w->end == 0) {
        w->nearest = (u16)w->nearest + 1;
        w->end = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, tri[1], tri[2], tri[0],
                                                                                        (s8)w->nearest);
        if (w->end >= 0) {
            EnemySet_MoveAndTell(set, pos);
        }
        return 0;
    }
    to = tri[2];
    if (set->room == 4 && to != 6) {
        to = 6;
        set->at = 0;
    } else if (set->room == 6 && to != 5) {
        to = 5;
        set->at = 1;
    } else if (set->room == 12 && to != 5) {
        to = 5;
        set->at = 3;
    }
    if (to <= 0) {
        return 0;
    }
    w->wait = gOptions.halfRate ? 150 : 300;
    if (set->room == to) {
        return 0;
    }
    room = to;
    door = func_005DA960(set->room, room);
    if (door >= 0) {
        EnemySet_AdvanceRouteCursor((void *)set, list);
        w->end = Enemy_PickRoutePoint(pos, to, (s8)set->room);
        if (w->end >= 0) {
            next = list[set->at + 1];
            if (next < 0) {
                next = list[0];
            }
            w->nearest = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, to, next, (s8)set->room);
            w->end = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
                pos, to, next, (s8)set->room, (s8)w->nearest);
        }
        EnemySet_MoveToRoomAndTell(set, room, pos, (u8)door);
        EnemySet_SetByte40AndSend((void *)set, set->at);
        return 1;
    }
    return 0;
}

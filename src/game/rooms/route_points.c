// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > rooms > route_points.c */
/* The points an enemy passes on its way through a room.

   The table (D_00306634): how many rooms, then a key for each (room number and variant), then for each where its
   routes are. A room's routes: how many points and paths, where each point is, then where each path is: from which
   room, to which room, how many points, and their numbers.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "route_points.h"
#include "route_points_decls.h"

/* Picks a spot up to 70 units round point k of the path that leads through a room from one room to another (to -1:
   any). Returns 1 when it is the path's last point, 0 when not, -1 when there is no such path.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Route_PickPointNearby(f32 *pos, ROUTE_TARGET_TYPE room, s8 to, s8 from, s8 k) {
    s32 *table;
    u16 key;
    s32 p;
    s32 found;
    s32 n;
    s32 i;
    s32 *ofs;
    s8 *path;
    s32 *routes;
    u16 turn;
    f32 far;

    table = D_00306634[0];
    found = -1;
    if ((n = *table++) == 0) {
        return -1;
    }
    key = (u16)room << 8 | gRoomVariant[room];
    i = 0;
    do {
        if (key == ((u16 *)table)[i]) {
            found = i;
            break;
        }
        i++;
    } while (i != n);
    if (i == n) {
        return found;
    }
    ofs = (s32 *)((u16 *)table + n * 2);
    routes = (s32 *)((u8 *)ofs + ((u16 *)table)[n + found]);
    if (routes[0] * routes[1] == 0) {
        return -1;
    }
    ofs = routes + (routes[0] + 2);
    for (n = 0; n < routes[1]; n++) {
        path = (s8 *)routes + *ofs++;
        if (path[0] == from && path[1] == to) {
            break;
        }
        if (path[0] == from && to == -1) {
            break;
        }
    }
    if (n == routes[1] || path[2] == 0) {
        return -1;
    }
    p = path[k + 3];
    if (p >= routes[0]) {
        return -1;
    }
    *(Vec3 *)pos = *(Vec3 *)&((u8 *)routes)[routes[p + 2]];
    turn = random_number(1);
    far = random_number(1) % 71;
    pos[0] += far * Angle_Sin16(turn);
    pos[2] += far * Angle_Cos16(turn);
    return k + 1 == path[2];
}

/* Finds which point of the path through a room, from one room to another, is nearest to a place; for a set that starts
   in the room, any path to that other room will do. Returns -1 when there is no such path.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Route_FindNearestPoint(f32 *pos, ROUTE_TARGET_TYPE room, s8 to, s8 from) {
    s32 *table;
    u16 key;
    s32 p;
    s32 found;
    f32 far;
    f32 best;
    s32 n;
    s32 i;
    s32 *ofs;
    s8 *path;
    s32 nearest;
    s32 *routes;
    s32 k;

    table = D_00306634[0];
    found = -1;
    if ((n = *table++) == 0) {
        return -1;
    }
    key = (u16)room << 8 | gRoomVariant[room];
    i = 0;
    do {
        if (key == ((u16 *)table)[i]) {
            found = i;
            break;
        }
        i++;
    } while (i != n);
    if (i == n) {
        return found;
    }
    ofs = (s32 *)((u16 *)table + n * 2);
    routes = (s32 *)((u8 *)ofs + ((u16 *)table)[n + found]);
    if (routes[0] * routes[1] == 0) {
        return -1;
    }
    ofs = routes + (routes[0] + 2);
    for (n = 0; n < routes[1]; n++) {
        path = (s8 *)routes + *ofs++;
        if (path[1] == to && (path[0] == from || room == from)) {
            break;
        }
    }
    if (n == routes[1] || path[2] == 0) {
        return -1;
    }
    for (k = 0; k < path[2]; k++) {
        p = path[k + 3];
        if (p >= routes[0]) {
            return -1;
        }
        far = flvecCalcDistance(pos, (f32 *)((u8 *)routes + routes[p + 2]));
        if (k == 0) {
            best = far;
            nearest = 0;
        } else if (far < best) {
            best = far;
            nearest = k;
        }
    }
    return nearest;
}

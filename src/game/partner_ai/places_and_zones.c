// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > places_and_zones.c */
/* SINGLE.BIN, the computer-controlled partners offline: the places a room has for walking between and the zones a
   partner stands in. Small questions the walking and goal code asks: which place is nearest, free, out of an enemy's
   reach or picked at random; whether the way to a point is clear; how long a walk takes; which zones are under or
   just ahead of the partner. You see the result in where a partner walks and stops.

   The words are finding_the_way.c's: each room has places (gPartnerRooms[room].places, up to 128), each with up to
   four ways (a way has a kind: 0 floor, 1 to 13 doors, climbs and zones). Zones are the room's trigger areas
   (gZoneList, zone.h). A "zone way" is a way of kind 12: it goes through one of those trigger areas. Each place also
   has a group number (who); the "group 0" places are the ones the partners' own questions ask for. Distances are in
   game units.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "actor_step.h"
#include "engine_maths_decls.h"
#include "offline_mode_decls.h"
#include "places_and_zones_decls.h"
#include "enums/condition.h"

f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
s32 collect_matching_region_objects(f32 r, DrawObjFull *obj, f32 *pos, Zone **out);

#pragma push
#pragma optimization_level 4
/* A place to back off to: of the room's free places (in use, held by no one) at least the watched enemy's danger
   distance `which` (0 near, 1 middle, 2 far; the danger table D_00838D60 by the enemy's class, in hundreds of game
   units) from the
   partner, the nearest to pos with a clear line to pos. Answers the place, or -1. Used when the partner keeps its
   distance from an enemy (aiming_and_keeping_distance.c).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 find_clear_room_node_beyond_range(DrawObjFull *obj, const f32 *pos, s32 which) {
    s32 nplaces;
    s32 r;
    s32 room;
    SglPlace *pl;
    s32 j;
    s32 ids[128];
    f32 dist[128];
    s32 hit;
    s32 k;              /* the last pass counts on its own */
    f32 range;
    s32 t;
    s32 i;
    s32 count;
    f32 d;

    /* the enemy class's distance from the danger table; the original adds `which` before the class's row */
    range = 100.0f * (&D_00838D60[0][which])[D_00839AB0[obj->watched->kind] * 4];
    /* The places far enough away, with their distance from pos. */
    room = obj->room;
    count = 0;
    pl = gPartnerRooms[room].places;
    nplaces = gPartnerRooms[room].nplaces;
    for (i = 0; i < nplaces; i++, pl++) {
        if (pl->used != 0 && pl->who == 0 && flvecCalcDistance(pl->pos, obj->pos) >= range) {
            d = flvecCalcDistance(pl->pos, pos);
            ids[count] = i;
            dist[count] = d;
            count++;
        }
    }
    if (count == 0) {
        return -1;
    }
    /* Nearest to pos first. */
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (dist[i] > dist[j]) {
                t = ids[i];
                d = dist[i];
                dist[i] = dist[j];
                ids[i] = ids[j];
                dist[j] = d;
                ids[j] = t;
            }
        }
    }
    /* The first with nothing in the way to pos. */
    r = -1;
    for (k = 0; k < count; k++) {
        if (Coll_IsBlockedOnGrid0(gPartnerRooms[room].places[ids[k]].pos, pos, -1, 0, &hit) == 0) {
            r = ids[k];
            break;
        }
    }
    return r;
}

#pragma pop

#pragma push
#pragma opt_strength_reduction off
/* Whether place `place` of room id has a way of kind 12 (a zone way: one that goes through a trigger area of the
   room). Answers 1 or 0. The follow goals will not walk
   to such a place (following_and_waiting.c).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place) {
    s32 i;
    SglPlace *pl;

    pl = &D_0084E2BC[id].places[place];
    if (pl->n > 0) {
        for (i = 0; i < pl->n; i++) {
            if (*(u8 *)&pl->kind[i] == 12) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma pop

/* Whether pos is at least r game units from to: 1 yes, 0 nearer. The walking code uses it to walk, not run, near the
   end of a route.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Dist_AtLeast(f32 r, f32 *pos, f32 *to) {
    return !(flvecCalcDistance(pos, to) < r);
}

/* The room's zone for switch n: the first zone whose switch byte (byte 0x3F, the zone's switch number plus 1) is
   n + 1. When the switch does not concern this partner (resolve_actor_applicable_room_condition answers -1), it looks
   for a zone whose switch byte is 0 (a zone with no switch) instead, and may answer that one. Answers nothing (NULL)
   when no zone fits. Used by the walking code on a zone way (walking.c), for the heading the zone asks for.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
Zone *Partner_FindChosenZone(DrawObjFull *obj, s32 n) {
    Zone *found = NULL;
    Zone *z;

    n = resolve_actor_applicable_room_condition(obj, n, obj->room);
    for (z = gZoneList; z != NULL; z = z->next) {
        if ((s8)z->unk3F == n + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* The same as Partner_FindChosenZone, looked for among the n zones in the list `zones` (the ones under the partner,
   the zone list D_0084E0A0) instead of the whole room: the first whose switch byte (byte 0x3F) is sw + 1; when the
   switch does not concern this partner, the first whose switch byte is 0. Answers the zone, or nothing (NULL).
   The walking code calls it on a zone way.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
Zone *find_region_for_actor_condition(DrawObjFull *obj, Zone **zones, s32 n, s32 sw) {
    Zone *found = NULL;
    s32 i;

    sw = resolve_actor_applicable_room_condition(obj, sw, obj->room);
    for (i = 0; i < n; i++) {
        Zone *z = zones[i];
        if ((s8)z->unk3F == sw + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* How many places room id has. Partner_ChooseGoal picks no goal in a room with none.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_single_room_node_count(s32 id) {
    return gPartnerRooms[id].nplaces;
}

/* A place of room `room` for the partner to walk to, picked at random by the places' weights: a place with more
   weight is picked more often. Only places in use, with a weight above 0, that it can reach (a route exists), and not
   `not` (the place it stands at); with check 1 not doors into another room either. Answers the place, or -1 when there
   is none. Used by the wander goals (following_and_waiting.c) and the fight (fighting_plans.c).
   It first forgets the doors and places this partner has already tried (clear_link_visits_and_occupancy). Each
   place's weight is one number (0 to 255) in the room's layout (variant) data, at byte 0x20 of the place's 64-byte
   entry.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 choose_weighted_admitted_room_node(DrawObjFull *obj, s32 not, s32 room, s32 check) {
    s32 i;
    s32 n;
    s32 total;
    SglPlace *p;
    s32 off;
    SglPlace *base;
#ifndef VERSION_F2_PAL
    u8 *rv;
    s32 *np;
#endif
    u8 *wt;
    s32 j;
    u8 *wts;
    s32 *pi;
    s32 a;
    s32 b;
    s32 pick;
    s32 place;
    s32 r;
    s8 h;
    s8 g;
    s16 f;
    f32 e;
    f32 c[3];
    f32 d[3];
    s32 list[128];

    /* The places it may pick, and the sum of their weights. */
    clear_link_visits_and_occupancy(obj->kind);
    off = get_single_resource_variant_or_minus_one(obj->room, gWorldState.roomVariant[obj->room]);
    n = 0;
    total = 0;
    base = gPartnerRooms[room].places;
    i = 0;
#ifdef VERSION_F2_PAL
#define rv (&gWorldState.roomVariant[room])
#define np (&gPartnerRooms[room].nplaces)
#else
    rv = &gWorldState.roomVariant[room];
    np = &gPartnerRooms[room].nplaces;
#endif
    for (p = base; i < *np; i++, p++) {
        if (p->used != 0) {
            wt = (u8 *)(off + (s32)p + 0x20);
            if (*wt != 0) {
                if (check == 1 && find_single_cross_room_link_by_triplet(room, *rv, i) != 0) {
                    continue;
                }
                if (dispatch_single_room_route_policy(obj, obj->room, obj->waitPlace, i, &h, &g, c, d, &e, &f,
                        1) != -1 &&
                    not != i) {
                    list[n++] = i;
                    total += *wt;
                }
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    /* Heaviest first. */
    for (i = 0, wts = (u8 *)base + off; i < n - 1; i++) {
        pi = &list[i];
        for (j = i + 1; j < n; j++) {
            a = *pi;
            b = list[j];
            if (wts[a * 0x40 + 0x20] < wts[b * 0x40 + 0x20]) {
                *pi = b;
                list[j] = a;
            }
        }
    }
    /* A random number under the sum; the place whose share of the sum holds it wins. */
    r = random_number(1) & 0xFFFF;
    if (total != 0 && r != 0) {
        total = r % total;
    }
    pick = 0;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the roll's variable sums
       the weights. */
    r = 0;
    for (i = 0; i < n; i++) {
        place = list[i];
        r += ((u8 *)&base[place] + off)[0x20];
        if (total <= r) {
            pick = place;
            break;
        }
    }
    return pick;
}

/* Copies the point of place `place` of room id into out (x, y, z, in game units). Used wherever a partner sets off
   for a place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place) {
    *(F3 *)out = *(F3 *)gPartnerRooms[id].places[place].pos;
}

#pragma push
#pragma optimization_level 4
/* The place of the room nearest to pos: it sorts the room's places by distance, nearest first, then answers one.
   Only places in use, and of group who (any when who is below 0). flags is a set of yes-or-no marks: with mark 1,
   the nearest with a clear way from pos (test_nav_segment_collision); without it, the nearest.
   What it answers when it finds nothing: the working number `best` starts at -1 but the sort also uses it to hold
   the place it is moving. With mark 1 and no clear way, it answers -1 only when the sort moved nothing, else the
   last place moved. Without mark 1 and no place at all, it answers idx[0], a list entry never filled in.
   @bug: both are slips: callers expect -1 for "none".
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 with flags bit 2 (the partner climbing, motion kind 0x1A) looks only at places within
   50 game units of pos on the floor plan and picks the nearest in height; the others count as 100000 away.
   Games: Both games.
   Versions: Japanese. */
s8 sort_nearest_active_room_nodes(f32 *pos, s8 who, s32 room, s32 flags) {
    SglPlace *p;
    s32 n;
    s32 i;
    s32 cnt;
    s32 best;
    s32 j;
    s32 idx[128];
    f32 d[128];
    s32 out;
    f32 t;
#ifndef VERSION_F2_PAL
    SglPlace **pl;
#endif
#ifdef VERSION_F2
    s32 byHeight;
#endif

    best = -1;
    p = gPartnerRooms[room].places;
    n = gPartnerRooms[room].nplaces;
    cnt = 0;
#ifdef VERSION_F2
    byHeight = flags & 2;
#endif
    for (i = 0; i < n; i++, p++) {
        if (p->used != 0 && (who < 0 || p->who == who)) {
#ifdef VERSION_F2
            if (byHeight) {
                Vec3 at = *(Vec3 *)p->pos;
                Vec3 from = *(Vec3 *)pos;

                at.y = 0.0f;
                from.y = 0.0f;
                if (!(flvecCalcDistance((f32 *)&at, (f32 *)&from) <= 50.0f)) {
                    t = 100000;
                } else {
                    t = flAbs(p->pos[1] - pos[1]);
                }
            } else {
                t = flvecCalcDistance(p->pos, pos);
            }
#else
            t = flvecCalcDistance(p->pos, pos);
#endif
            idx[cnt] = i;
            d[cnt] = t;
            cnt++;
        }
    }
    /* Nearest first. */
    for (i = 0; i < cnt - 1; i++) {
        for (j = i + 1; j < cnt; j++) {
            if (!(d[i] <= d[j])) {
                t = d[i];
                best = idx[i];
                d[i] = d[j];
                idx[i] = idx[j];
                d[j] = t;
                idx[j] = best;
            }
        }
    }
    if (flags & 1) {
#ifdef VERSION_F2_PAL
#define pl (&gPartnerRooms[room].places)
#else
        pl = &gPartnerRooms[room].places;
#endif
        for (i = 0; i < cnt; i++) {
            if (test_nav_segment_collision(pos, (*pl)[idx[i]].pos, (u16 *)&out) == 0) {
                best = idx[i];
                break;
            }
        }
    } else {
        best = idx[0];
    }
    return best;
}

#pragma pop

#ifdef VERSION_F2
/* The place of group 0 nearest to pos with a clear way from pos (sort_nearest_active_room_nodes with mark 1); how 1
   (climbing) also turns on mark 2 (nearest by height). Answers the place, or what that function answers when there
   is none (see its @bug).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id, s32 how) {
    s32 flags = 1;

    if (how == 1) {
        flags |= 2;
    }
    return sort_nearest_active_room_nodes(pos, 0, id, flags);
}
#else
/* File 1's copy: the place of group 0 nearest to pos with a clear way from pos (sort_nearest_active_room_nodes with
   mark 1). Answers the place, or what that function answers when there is none (see its @bug).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id) {
    return sort_nearest_active_room_nodes(pos, 0, id, 1);
}
#endif

#ifdef VERSION_F2
/* The place of group 0 nearest to pos, clear way or not; how 1 (climbing) turns on mark 2 (nearest by height).
   Answers the place; with no group 0 place it passes on sort_nearest_active_room_nodes's unset answer, not -1 (see
   its @bug). Used when a partner off screen goes through a door (Partner_TakeWayToRoom).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id, s32 how) {
    s32 flags = 0;

    if (how == 1) {
        flags |= 2;
    }
    return sort_nearest_active_room_nodes(pos, 0, id, flags);
}
#else
/* File 1's copy: the place of group 0 nearest to pos, clear way or not. Answers the place; with no group 0 place
   it passes on sort_nearest_active_room_nodes's unset answer, not -1 (see its @bug). Used when a partner off screen
   goes through a door (Partner_TakeWayToRoom).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id) {
    return sort_nearest_active_room_nodes(pos, 0, id, 0);
}
#endif

/* Whether something stands in the way from `from` to `to`: a line from 10 game units above `from` to the point above
   `to` at `from`'s height plus 20 (the end's height comes from `from`, not `to`), tested against the room's
   collision grid (the room's map of walls and objects). Answers 1 when it hits something a partner cannot pass, 0
   when clear or when what it hit is of a kind it can pass (the kinds 0x4 to 0x100, File 1 also 0x200, 0x800, 0x1000,
   File 2 0x1000 and 0x8000; the collision grid's numbers for kinds of surface, not named yet). The kind it hit is
   written to `hit`. Called when a partner picks a place it can walk to in a straight line.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_nav_segment_collision(f32 *from, f32 *to, u16 *hit) {
    f32 a[4];
    f32 b[4];

    *(F3 *)a = *(F3 *)from;
    *(F3 *)b = *(F3 *)to;
    a[1] += 10.0f;
    b[1] = a[1];
    b[1] += 10.0f;
    if (Coll_IsBlockedOnGrid0(a, b, 0x1FFFF, 0, (s32 *)hit) != 0) {
        switch (*hit) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
#ifdef VERSION_F2   /* File 2's kinds: 0x1000 and 0x8000 */
        case 0x1000:
        case 0x8000:
#else
        case 0x800:
        case 0x200:
        case 0x1000:
#endif
            break;
        default:
            return 1;
        }
    }
    return 0;
}


/* How many frames the partner takes to move from `from` to `to` with motion kind `motion`: the distance over its
   speed (the speed table D_00839280, game units a frame, by row and character). The row comes from the motion and,
   for motion kinds 1
   to 3, its health class (fine or caution, danger, dying). Half as many frames at half rate (30 a second; the
   speeds are per 60th of a second). Used while the partner moves in a room off screen (going_to_other_rooms.c).
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: each choice by health
   names Fine and Caution beside the "any other" case, so the original's own test for Caution is kept.
   Games: Both games.
   Versions: Japanese. */
u32 estimate_actor_travel_units(DrawObjFull *obj, s32 motion, const f32 *from, const f32 *to) {
    f32 d;
    f32 t;
    f32 speed;
    s32 row;

    d = flvecCalcDistance(from, to);
    switch (motion) {
    case 1:
        switch (obj->condition) {
        case CONDITION_FINE:
        case CONDITION_CAUTION:
        default:
            row = 0;
            break;
        case CONDITION_DANGER:
            row = 1;
            break;
        case 3:
            row = 2;
            break;
        }
        break;
    case 2:
        switch (obj->condition) {
        case CONDITION_FINE:
        case CONDITION_CAUTION:
        default:
            row = 3;
            break;
        case CONDITION_DANGER:
            row = 4;
            break;
        case 3:
            row = 5;
            break;
        }
        break;
    case 3:
        switch (obj->condition) {
        case CONDITION_FINE:
        case CONDITION_CAUTION:
        default:
            row = 6;
            break;
        case CONDITION_DANGER:
            row = 1;
            break;
        case 3:
            row = 2;
            break;
        }
        break;
    case 0x1A:
        row = 7;
        break;
    case 0x22:
        row = 8;
        break;
    case 0x23:
        row = 9;
        break;
    case 0x24:
        row = 0xA;
        break;
    case 0x27:
        row = 0xB;
        break;
    case 0x31:
        row = 0xC;
        break;
    case 0x2E:
        row = 0xD;
        break;
    case 0x2F:
        row = 0xE;
        break;
    default:
        row = 0;
        break;
    }
    speed = D_00839280[row][obj->character];
    if (gOptionsHalfRate[0] != 0) {
        t = d / speed / 2.0f;
    } else {
        t = d / speed;
    }
    return t;
}

/* The zones the partner is at, into a (how many it answers): every frame, as the partner looks round
   (choosing_a_goal.c, D_0084E0A0). While climbing (motion kind 0x1A) the zones within 50 game units of where it
   stands; else the zones within 50 of a point 46 game units plus its body's reach (the first number at unk1B4, its
   reach) ahead of it. The code has two more choices that never run (the choice is only ever 0 or 1); the first of
   them would answer a count never set.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 collect_actor_current_or_forward_regions(DrawObjFull *obj, Zone **a) {
    s32 r;
    f32 v[3];
    u8 m;

    switch (obj->motionKind) {
    default:
        m = 1;
        break;
    case 0x1A:
        m = 0;
        break;
    }
    switch (m) {
    case 0:
        v[0] = obj->pos[0];
        v[1] = obj->pos[1];
        v[2] = obj->pos[2];
        r = collect_matching_region_objects(50.0f, obj, v, a);
        break;
    case 1:
        v[0] = obj->pos[0] + (46.0f + obj->unk1B4[0]) * Angle_Sin16(obj->rot[1]);
        v[2] = obj->pos[2] + (46.0f + obj->unk1B4[0]) * Angle_Cos16(obj->rot[1]);
        v[1] = obj->pos[1];
        r = collect_matching_region_objects(50.0f, obj, v, a);
        break;
    case 2:
        v[0] = obj->pos[0] + 46.0f * Angle_Sin16(obj->rot[1]);
        v[2] = obj->pos[2] + 46.0f * Angle_Cos16(obj->rot[1]);
        v[1] = obj->pos[1];
        break;
    case 3:
        v[0] = obj->pos[0] + obj->unk1B4[0] * Angle_Sin16(obj->rot[1]);
        v[2] = obj->pos[2] + obj->unk1B4[0] * Angle_Cos16(obj->rot[1]);
        v[1] = obj->pos[1];
        r = collect_matching_region_objects(60.0f, obj, v, a);
        break;
    }
    return r;
}

/* The room's zones at pos, into the list `out`, sorted by priority (the zone's priority byte, byte 0x32, the
   lowest first); answers how many. Only zones that are switched on, whose byte 0x3D is 0, and whose height fits
   pos (from 200 game units above pos's height down to their bottom, as ZoneAtHeight in fighting_plans_f2.c). Item
   spots (zone kinds 0x80 and 0x81) count within r game units of pos; kind 0x85 (a zone tied to a switch) counts
   when the partner itself stands inside it; every other kind when pos is inside it.
   @bug: the sort never compares against the last zone in the list, so that zone is never moved up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 collect_matching_region_objects(f32 r, DrawObjFull *obj, f32 *pos, Zone **out) {
    s32 ok;
    Zone *z;
    s32 n = 0;
    s32 p[2];
    s32 q[2];
    f32 y;
    f32 top;
    s32 i;
    s32 j;
    Zone **pi;
    Zone *a;
    Zone *b;

    z = gZoneList;
    p[0] = pos[0];
    p[1] = pos[2];
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
        } else if (z->unk3D != 0) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0x80:
            case 0x81:
                if (Polygon_IsPointInsideOrNear(z->corner, p, r, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            case 0x85:
                q[0] = obj->pos[0];
                q[1] = obj->pos[2];
                if (Polygon_ContainsPointInt(z->corner, q, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            default:
                if (Polygon_ContainsPointInt(z->corner, p, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            }
            top = z->top;
            y = pos[1];
            ok = 0;
            if (!(top <= y)) {
                if (top <= 200.0f + y) {
                    ok = 1;
                }
            } else if (top < y) {
                if (!((f32)z->bottom < y)) {
                    ok = 1;
                }
            } else {
                ok = 1;
            }
            if (ok != 0) {
                out[n++] = z;
            }
            z = z->next;
        }
    }
    for (i = 0; i < n - 1; i++) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: declared
           before a and b, as the original's order of working numbers needs. */
        pi = &out[i];
        for (j = i + 1; j < n - 1; j++) {
            a = *pi;
            b = out[j];
            if (a->unk32 > b->unk32) {
                *pi = b;
                out[j] = a;
            }
        }
    }
    return n;
}

/* The place of the partner's room nearest to pos, for the partner. Every frame the look step asks it for the place
   the partner stands at (waitPlace); the follow goals ask it for the place nearest the player.
     mode 2: the nearest with a clear way (find_group_zero_node_with_segment_filter), or -1;
     mode 1: the nearest, clear or not; when there is none, waitPlace gets the nearest clear one;
     mode 0: as mode 1 while the partner is busy or in a room off screen (the off-screen mark unk105B), else as mode
             2 falling back to the nearest.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 asks for the nearest by height (how 1) while the partner climbs (motion kind 0x1A).
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: mode 0 is named beside
   the "any other mode" case, which keeps the original's order of steps.
   Games: Both games.
   Versions: Japanese. */
s32 select_position_node_query_mode(DrawObjFull *obj, f32 *pos, s32 mode) {
    s32 m = 0;
#ifdef VERSION_F2
    s32 how = obj->motionKind == 0x1A;
#define PLACE_HOW , how
#else
#define PLACE_HOW
#endif
    s32 r;

    switch (mode) {
    case 0:
    default:
        if (obj->unk105B == 0) {
            if (Partner_IsBusy(obj)) {
                m = 1;
            }
        } else {
            m = 1;
        }
        break;
    case 1:
        m = 1;
        break;
    case 2:
        m = 2;
        break;
    }
    switch (m) {
    default:
        r = (s8)find_group_zero_node_with_segment_filter(pos, obj->room PLACE_HOW);
        if (r < 0) {
            r = (s8)find_nearest_group_zero_room_node(pos, obj->room PLACE_HOW);
        }
        break;
    case 1:
        r = (s8)find_nearest_group_zero_room_node(pos, obj->room PLACE_HOW);
        if (r < 0) {
            obj->waitPlace = find_group_zero_node_with_segment_filter(pos, obj->room PLACE_HOW);
        }
        break;
    case 2:
        r = (s8)find_group_zero_node_with_segment_filter(pos, obj->room PLACE_HOW);
        break;
    }
    return r;
}
#undef PLACE_HOW

/* Two steps on from place: the place its first way leads to, then the place that place's zone way (kind 12)
   leads to (the last such way when there are more). Answers -1 when either step is missing. Used when a partner goes
   through a door off screen (going_to_other_rooms.c), for where it ends up in the next room.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 find_chained_action_twelve_neighbor(DrawObjFull *obj, s32 room, s32 place) {
    SglPlace *places = gPartnerRooms[room].places;
    SglPlace *p = &places[place];
    s32 r;
    s32 i;
    s32 next;

    if (p->n <= 0) {
        return -1;
    }
    next = p->next[0];
    r = -1;
    if (next == -1) {
        return -1;
    }
    p = &places[next];
    if (p->n <= 0) {
        return -1;
    }
    for (i = 0; i < p->n; i++) {
        if ((u8)p->kind[i] == 0xC) {
            r = p->next[i];
        }
    }
    return r;
}

/* The place the partner heads for: its goal place when it is in its goal room, else the place of the door it is
   walking to (the door's number kept in unk10AA). Partner_TakeWayToRoom asks it on a two-step door.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_actor_destination_node(DrawObjFull *obj) {
    if (obj->room == obj->goalRoom) {
        return obj->goalPlace;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the door's entry is
       found by adding plain numbers, which keeps the original's order. */
    return ((SglLink *)((s32)gPartnerBufs.links + obj->unk10AA * (s32)sizeof(SglLink)))->place;
}

/* The point of the place the partner heads for (get_actor_destination_node), into out. No code we have calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void copy_actor_destination_xyz(f32 *out, DrawObjFull *obj) {
    copy_single_room_node_xyz(out, obj->room, get_actor_destination_node(obj));
}

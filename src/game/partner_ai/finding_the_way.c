// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > finding_the_way.c */
/* SINGLE.BIN, the computer-controlled partners offline: finding the way. You see a partner walk round furniture to a
   place, or through doors into another room, without going back on itself.

   The words: each room has places (up to 128, from the room data), each with up to four ways to other places; a way
   has a kind (0 plain floor, 1 to 13 doors and such), a length and four conditions. A link is a door: a place of a room
   in one layout (variant) that leads into a place of another room; pair is the link at its far end. Switches are the
   room's rules about who may pass. The room data also ranks, for every place and goal, which ways lead there best.

   Three searches inside a room (dispatch_single_room_route_policy's mode): 0 the ranked ways, skipping places the
   partner has passed on this walk; 1 the best way only; 2 the shortest way, trying every way. Between rooms,
   select_single_cross_room_route picks a door, through a chain of doors when needed. Lengths are the room data's
   numbers (10000 is "no way").

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "game_partner_ai_decls.h"

s32 admit_single_cross_room_link_condition(DrawObjFull *obj, SglLink *l);
s8 select_single_cross_room_route(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link);
s32 Partner_SearchLinkChain(DrawObjFull *obj, s32 from, s32 to, u8 *closed);
u8 Links_ReachableBy(s32 i, s32 player);

#ifdef VERSION_F2   /* File 2 keeps collect_sorted_room_links's links in the type it writes */
typedef u16 LinkId;
#else
typedef u8 LinkId;  /* @bug collect_sorted_room_links writes u16s; File 1 reads them back as bytes */
#endif

s8 select_room_route_from_four_rankeds(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 select_room_route_from_first_ranked(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 Route_PickCheapestHop(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s32 admit_single_room_condition_record(DrawObjFull *obj, s32 n, s32 id);
f32 search_neighbor_room_costs(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next, f32 total);

#pragma push
#pragma optimization_level 4
/* Lists the doors (links) out of a room that the partner can use and walk to, nearest first. Used when the partner
   plans a way into another room (select_single_cross_room_route, Partner_SearchLinkChain). A link counts when it
   belongs to room id in its current layout (variant), the partner has not tried it yet (used), its switch lets the
   partner through, and a way reaches it in the room (dispatch_single_room_route_policy, search 1; reverse 1 asks for
   the way from the link back to place).
   Out: idx gets the links' numbers, nearest first; na, nb, pa, pb (unless noPaths) the first two places of each way
   and their positions. Answers how many it listed.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 collect_sorted_room_links(DrawObjFull *obj, s32 id, s32 variant, s32 place, u16 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths) {
    f32 cost[16];
    F3 p;
    F3 q;
    f32 d;
    s16 link;
    s8 a;
    s8 b;
    u8 t;
    s32 i;
    s32 n;
    s32 j;
    s8 r;
    SglLink *l;

    n = 0;
    /* Every door of this room and layout that is untried, open to the partner and reachable. */
    l = gPartnerBufs.links;
    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (used[i] == 0 && l->room == id && l->variant == variant
                && admit_single_cross_room_link_condition(obj, l) != 0) {
            if (reverse == 0) {
                r = dispatch_single_room_route_policy(obj, id, place, l->place, &a, &b, (f32 *)&p, (f32 *)&q, &d,
                                                      &link, 1);
            } else {
                r = dispatch_single_room_route_policy(obj, id, l->place, place, &a, &b, (f32 *)&p, (f32 *)&q, &d,
                                                      &link, 1);
            }
            if (r != -1) {
                idx[n] = i;
                cost[n] = d;
                if (noPaths == 0) {
                    na[n] = a;
                    nb[n] = b;
                    pa[n] = p;
                    pb[n] = q;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    /* Sort them by way length, nearest first (each door's places move with it). */
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cost[i] > cost[j]) {
                t = idx[i];
                d = cost[i];
                idx[i] = idx[j];
                cost[i] = cost[j];
                idx[j] = t;
                cost[j] = d;
                if (noPaths == 0) {
                    a = na[i];
                    b = nb[i];
                    p = pa[i];
                    q = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = p;
                    pb[j] = q;
                }
            }
        }
    }
    return n;
}

/* The same as collect_sorted_room_links, but the links' numbers go into a list of bytes. Used by
   going_to_other_rooms.c.
   Out: idx gets the links' numbers, nearest first; na, nb, pa, pb (unless noPaths) the first two places of each way
   and their positions. Answers how many it listed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_ListReachableLinks8(DrawObjFull *obj, s32 id, s32 variant, s32 place, u8 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths) {
    f32 cost[16];
    F3 p;
    F3 q;
    f32 d;
    s16 link;
    s8 a;
    s8 b;
    u8 t;
    s32 i;
    s32 n;
    s32 j;
    s8 r;
    SglLink *l;

    n = 0;
    /* Every door of this room and layout that is untried, open to the partner and reachable. */
    l = gPartnerBufs.links;
    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (used[i] == 0 && l->room == id && l->variant == variant
                && admit_single_cross_room_link_condition(obj, l) != 0) {
            if (reverse == 0) {
                r = dispatch_single_room_route_policy(obj, id, place, l->place, &a, &b, (f32 *)&p, (f32 *)&q, &d,
                                                      &link, 1);
            } else {
                r = dispatch_single_room_route_policy(obj, id, l->place, place, &a, &b, (f32 *)&p, (f32 *)&q, &d,
                                                      &link, 1);
            }
            if (r != -1) {
                idx[n] = i;
                cost[n] = d;
                if (noPaths == 0) {
                    na[n] = a;
                    nb[n] = b;
                    pa[n] = p;
                    pb[n] = q;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    /* Sort them by way length, nearest first (each door's places move with it). */
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cost[i] > cost[j]) {
                t = idx[i];
                d = cost[i];
                idx[i] = idx[j];
                cost[i] = cost[j];
                idx[j] = t;
                cost[j] = d;
                if (noPaths == 0) {
                    a = na[i];
                    b = nb[i];
                    p = pa[i];
                    q = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = p;
                    pb[j] = q;
                }
            }
        }
    }
    return n;
}

#pragma pop

/* The partner's next two places on its way to its goal place (goalPlace in goalRoom). You see the partner walk on
   toward where it is going. Called by walking.c each time the partner reaches a place. In its own room it searches
   that room (search 0); toward another room it plans through the doors (select_single_cross_room_route). It writes
   the next two places, their positions and the door it will take (unk10AA, -1 none), and answers the next place, or
   -1 when there is no way.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 select_actor_room_route(DrawObjFull *obj, s32 unused, s32 room) {
    s8 r;
    f32 dist;

    /* Inside its own room, or through doors to another. */
    if (obj->room == room) {
        r = dispatch_single_room_route_policy(obj, obj->room, obj->waitPlace, obj->goalPlace, &obj->nextPlace,
                          &obj->prevNextPlace, obj->nextPos, obj->prevNextPos, &dist, &obj->unk10AA, 0);
    } else {
        r = select_single_cross_room_route(obj, obj->room, obj->goalRoom, obj->waitPlace, obj->goalPlace,
                &obj->nextPlace,
                          &obj->prevNextPlace, obj->nextPos, obj->prevNextPos, &obj->unk10AA);
    }
    /* Remember where this plan was made from. */
    obj->searchPlace = obj->waitPlace;
    return r;
}

/* Plans the partner's way from place `from` of room id to place `to` of another room. It lists the doors out of id
   the partner can reach and the doors into `room` that reach `to`, and takes the nearest door out whose other end is
   one of those; else the nearest one from which a chain of doors leads there (Links_ReachableBy, then
   Partner_SearchLinkChain). Out: the first two places of the way, their positions, and the door (*link, -1 none).
   Answers the first place, or -1 (also while status bit 8 is set, not known yet, or bit PARTNER_NO_LINKS). When the
   next place is the chosen door itself, it marks every door out of this room tried, so it will not plan them again.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 select_single_cross_room_route(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link) {
    s32 i;
    u16 out[16];
    s32 r;
    u16 in[16];
    s8 first[16];
    s32 m;
    s32 j;
    s8 second[16];
    F3 posA[16];
    s32 n;
    u8 *used;
    F3 posB[16];
    s32 k;
    u8 closed[512];
    SglLink *l;

    r = -1;
    if (obj->status & 8) {
        return r;
    }
    if (obj->status & PARTNER_NO_LINKS) {
        return r;
    }
    /* The doors out of this room it can reach, and the doors into the goal room that reach the goal place. */
    used = get_single_actor_cross_room_visit_mask(obj->kind);
    n = collect_sorted_room_links(obj, id, gWorldState.roomVariant[id], from, out, first, second, posA, posB, used,
                                  0, 0);
    if (n == 0) {
        return r;
    }
    m = collect_sorted_room_links(obj, room, gWorldState.roomVariant[room], to, in, NULL, NULL, NULL, NULL, used, 1, 1);
    if (m == 0) {
        return r;
    }
    /* First choice: the nearest door out that leads straight onto one of those. */
    for (i = 0; i < n; i++) {
        l = &gPartnerBufs.links[out[i]];
        if (l->toRoom == room) {
            for (j = 0; j < m; j++) {
                if (l->pair == in[j]) {
                    r = i;
                    goto found;
                }
            }
        }
    }
    /* Else: the nearest door out from which a chain of doors leads there (this room's doors count as tried). */
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (Links_ReachableBy(out[i], in[j]) == 1) {
                l = &gPartnerBufs.links[out[i]];
                memcpy(closed, used, gPartnerBufs.size);
                for (k = 0; k < n; k++) {
                    closed[out[k]] = 1;
                }
                r = Partner_SearchLinkChain(obj, l->pair, in[j], closed);
                if (r != -1) {
                    r = i;
                    goto found;
                }
            }
        }
    }
/* Out: the way to the chosen door. */
found:
    *link = -1;
    if (r != -1) {
        k = out[r];
        l = &gPartnerBufs.links[k];
        *link = k;
        *na = first[r];
        *nb = second[r];
        *(F3 *)pa = posA[r];
        *(F3 *)pb = posB[r];
        r = first[r];
        if (l->place == r) {
            for (k = 0; k < n; k++) {
                used[out[k]] = 1;
            }
        }
    }
    return r;
}

#pragma push
#pragma optimization_level 4
/* Follows doors from room to room: from the far end of door `from`, looks for a door out of that room whose other end
   is door `to`; else goes on through each door from which `to` can be reached (Links_ReachableBy). Doors it has
   looked at go into closed, so it never goes round in a circle. Answers the place in the list of the door it found
   (-1 none). Called by select_single_cross_room_route.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_SearchLinkChain(DrawObjFull *obj, s32 from, s32 to, u8 *closed) {
    LinkId ids[16];
    SglLink *l;
    s32 i;
    s32 r;
    s32 n;

    r = -1;
    l = &gPartnerBufs.links[from];
    n = collect_sorted_room_links(obj, l->room, gWorldState.roomVariant[l->room], l->place, (u16 *)ids, NULL, NULL,
                                  NULL, NULL, closed, 0, 1);
    if (n == 0) {
        return r;
    }
    /* A door of that room whose far end is `to`. */
    for (i = 0; i < n; i++) {
        if (ids[i] != from) {
            l = &gPartnerBufs.links[ids[i]];
            if (l->pair == to) {
                r = i;
                goto done;
            }
        }
    }
    /* Else close these doors and go on through each one the table joins to `to`. */
    for (i = 0; i < n; i++) {
        closed[ids[i]] = 1;
    }
    for (i = 0; i < n; i++) {
        if (ids[i] != from && Links_ReachableBy(ids[i], to) == 1) {
            r = Partner_SearchLinkChain(obj, gPartnerBufs.links[ids[i]].pair, to, closed);
        }
    }
done:
    return r;
}

#pragma pop

/* The way from place `from` to place `to` inside room id. mode picks the search: 0 the room's ranked ways, skipping
   places the partner has passed (select_room_route_from_four_rankeds); 1 only each place's best way
   (select_room_route_from_first_ranked); 2 the shortest way, trying every way (Route_PickCheapestHop). A `to` with a
   door the partner may not leave through gives no way. Out: the next two places and their positions, the length
   (*e), and the door at `to` the partner can use (*link, -1 none). Answers the next place, or -1 when there is no way.
   Called whenever the partner plans a walk.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 dispatch_single_room_route_policy(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode) {
    s32 r;
    s32 i;
    SglLink *l;
    u8 *rv;
    f32 v[4];

    /* Already there. */
    if (from == to) {
        *na = from;
        *nb = from;
        copy_single_room_node_xyz(v, id, from);
        *(F3 *)pa = *(F3 *)v;
        *(F3 *)pb = *(F3 *)v;
        r = from;
    } else {
        /* A goal place that is a door the partner may not leave through: no way. */
        if (find_single_cross_room_link_by_triplet(id, gWorldState.roomVariant[id], to) != 0
            && admit_single_room_node_edge(obj, to, -1, id) == 0) {
            return -1;
        }
        /* The search mode asks for. */
        if (mode == 0) {
            r = select_room_route_from_four_rankeds(obj, id, from, to, na, nb, pa, pb, e);
        } else if (mode == 1) {
            r = select_room_route_from_first_ranked(obj, id, from, to, na, nb, pa, pb, e);
        } else {
            r = Route_PickCheapestHop(obj, id, from, to, na, nb, pa, pb, e);
        }
    }
    /* The door at the goal place the partner can use, if any. */
    *link = -1;
    if (r != -1) {
        l = gPartnerBufs.links;
        rv = &gWorldState.roomVariant[id];
        for (i = 0; i < gPartnerBufs.size; i++, l++) {
            if (l->room == id && l->variant == *rv && l->place == to) {
                if (admit_single_cross_room_link_condition(obj, l) == 1) {
                    *link = i;
                    break;
                }
            }
        }
    }
    return r;
}

/* The door at a place of a room in a layout (room, variant, place), or none (NULL). Used to tell whether a place is a
   door.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place) {
    SglLink *l = gPartnerBufs.links;
    s32 i;

    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place) {
            return l;
        }
    }
    return NULL;
}

/* The same as find_single_cross_room_link_by_triplet, but only a door whose switch lets the partner through.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
SglLink *find_admitted_single_cross_room_link(DrawObjFull *obj, s32 room, s32 variant, s32 place) {
    s32 i;
    SglLink *l = gPartnerBufs.links;

    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place) {
            if (admit_single_cross_room_link_condition(obj, l) == 1) {
                return l;
            }
        }
    }
    return NULL;
}

/* Whether a door's switch lets the partner through (admit_single_room_condition_record with the door's switch).
   Answers 1 yes, 0 no.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 admit_single_cross_room_link_condition(DrawObjFull *obj, SglLink *l) {
    return admit_single_room_condition_record(obj, l->unk3, l->room);
}

/* The rest of search 0's walk: from place `at` it follows each place's best way (rank 0 of the room's ranked ways)
   until it reaches `to`, without going back over a place (gRouteSearchMarks). It adds each way's length to *dist and
   writes the second place of the way to *next. Answers 1 when it got there, -1 when not.
   Note: it adds the length of the place's way number k (always 0), not the way c it walks.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 follow_first_ranked_room_route_recursive(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth,
                                             s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got;
    s32 found;
    u8 c;

    /* Mark this place so the walk does not come back to it; the mark comes off on the way back out. */
    gRouteSearchMarks[at] = 1;
    got = -1;
    found = got;
    for (; k < 1; k++) {
        c = gPartnerRooms[id].routes[at * 4 + k + to * gPartnerRooms[id].nplaces * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (gRouteSearchMarks[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (follow_first_ranked_room_route_recursive(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    gRouteSearchMarks[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}

/* Search 2: the shortest way from place `from` to `to` in room id, trying every way from each place
   (search_neighbor_room_costs). Out: the next two places, their positions and the length (10000 when none). Answers
   the next place, or -1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 Route_PickCheapestHop(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    f32 best;
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    SglPlace *pl;
    s32 next;
    f32 d;

    best = 10000;
    r = nb2;
    pl = gPartnerRooms[id].places;
    /* Already there: the way is that one place. */
    if (from == to) {
        r = from;
    } else {
        /* Each of the four ways out of `from`: the length of the shortest way on from there; keep the shortest. */
        for (k = 0; k < 4; k++) {
            hop = pl[from].next[k];
            if (hop < 0) {
                continue;
            }
            if (admit_single_room_node_edge(obj, from, hop, id) == 0) {
                continue;
            }
            if (hop == to) {
                r = hop;
                break;
            }
            memset(gRouteSearchMarks, 0xFF, 0x80);
            gRouteSearchMarks[from] = 1;
            d = search_neighbor_room_costs(obj, id, pl, hop, to, 1, &next, (u32)pl[from].cost[k]);
            if (!(best <= d)) {
                r = hop;
                best = d;
                nb2 = next;
            }
        }
    }
    /* Out: the next two places (the second is `to` when the next one is already beside it) and their positions. */
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
        *dist = best;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

/* The rest of search 2: from place `at` it tries all four ways out, and on from each, without going back over a place.
   Answers the length of the shortest way to `to` (10000 when none) and writes its second place to *next.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 search_neighbor_room_costs(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                               f32 total) {
    f32 r;
    f32 best = 10000;
    s32 k;
    f32 d;
    s32 hop;
    s32 n = 0;
    s32 got = -1;

    gRouteSearchMarks[at] = 1;
    /* Each way out that is open and leads to a place not on this walk yet: its length, and the shortest way on. */
    for (k = 0; k < 4; k++) {
        hop = pl[at].next[k];
        if (hop < 0) {
            continue;
        }
        if (gRouteSearchMarks[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge(obj, at, hop, id) == 0) {
            continue;
        }
        n++;
        d = total + pl[at].cost[k];
        if (to == hop) {
            best = d;
            got = hop;
            break;
        }
        r = search_neighbor_room_costs(obj, id, pl, hop, to, depth + 1, next, d);
        if (!(best <= r)) {
            best = r;
            got = hop;
        }
    }
    /* Unmark the place; with no way on, the answer is 10000 (none). */
    gRouteSearchMarks[at] = -1;
    if (n == 0) {
        best = 10000;
    }
    if (depth == 1) {
        *next = got;
    }
    return best;
}

/* Search 0: the way from place `from` to `to` in room id by the room's table of ranked ways (up to four per place
   and goal), skipping places the partner has passed on this walk (its seen bits). For each ranked first step it
   follows the best ways on (follow_first_ranked_room_route_recursive); the first that gets there is taken. Out: the
   next two places, their positions and the length. Answers the next place, or -1 (the two places are then `from`).
   Note: the length it starts with is the place's way number k, not the way c it walks.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 select_room_route_from_four_rankeds(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = gPartnerRooms[id].places;
    /* Already there: the way is that one place. */
    if (from == to) {
        r = from;
    } else {
        /* Each ranked first step, best first, that is open and not a place it passed. */
        for (k = 0; k < 4; k++) {
            c = gPartnerRooms[id].routes[from * 4 + k + to * gPartnerRooms[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & gPartnerRooms[id].seen[hop]) {
                continue;
            }
            if (admit_single_room_node_edge(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            /* Places it passed count as marked, so the walk on avoids them. */
            for (i = 0; i < 128; i++) {
                if ((1 << obj->kind) & gPartnerRooms[id].seen[i]) {
                    gRouteSearchMarks[i] = 1;
                } else {
                    gRouteSearchMarks[i] = -1;
                }
            }
            gRouteSearchMarks[from] = 1;
            if (follow_first_ranked_room_route_recursive(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    /* Out: the next two places (the second is `to` when the next one is already beside it) and their positions. */
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

/* The rest of search 1's walk. The same code as follow_first_ranked_room_route_recursive: it follows each place's
   best way until it reaches `to`. Answers 1 when it got there, -1 when not.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 follow_ranked_room_route(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got;
    s32 found;
    u8 c;

    /* Mark this place so the walk does not come back to it; the mark comes off on the way back out. */
    gRouteSearchMarks[at] = 1;
    got = -1;
    found = got;
    for (; k < 1; k++) {
        c = gPartnerRooms[id].routes[at * 4 + k + to * gPartnerRooms[id].nplaces * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (gRouteSearchMarks[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (follow_ranked_room_route(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    gRouteSearchMarks[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}

/* Search 1: as search 0 (select_room_route_from_four_rankeds), but it tries only the best first step.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 select_room_route_from_first_ranked(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = gPartnerRooms[id].places;
    /* Already there: the way is that one place. */
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 1; k++) {
            c = gPartnerRooms[id].routes[from * 4 + k + to * gPartnerRooms[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & gPartnerRooms[id].seen[hop]) {
                continue;
            }
            if (admit_single_room_node_edge(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            /* Places it passed count as marked, so the walk on avoids them. */
            for (i = 0; i < 128; i++) {
                if ((1 << obj->kind) & gPartnerRooms[id].seen[i]) {
                    gRouteSearchMarks[i] = 1;
                } else {
                    gRouteSearchMarks[i] = -1;
                }
            }
            gRouteSearchMarks[from] = 1;
            if (follow_ranked_room_route(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    /* Out: the next two places (the second is `to` when the next one is already beside it) and their positions. */
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

/* Whether bit b of w is set (not 0: set). It keeps the test a branch, as in the original.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 BitOf(u16 w, s32 b) {
    return w & (1 << b);
}

/* Whether switch n of room id concerns this partner. A switch that is off concerns no one. Kind 1 asks who it is for:
   0 or 1 everyone, 2 one character, 3 one player number, 4 any computer-controlled person, 5 or 6 a
   computer-controlled one of that character or player number, 7 or 8 no one. Every other kind concerns everyone.
   Answers n when it does, -1 when not.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 resolve_actor_applicable_room_condition(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw;
    SglRoom *rm;
    s32 r = -1;

    rm = &gPartnerRooms[id];
    sw = &rm->sw[n];

    if (sw->on != 0) {
        switch (sw->kind) {
        default:
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            r = n;
            break;
        /* Kind 1: by who it is for. */
        case 1:
            switch (sw->who) {
            default:
            case 0:
            case 1:
                r = n;
                break;
            case 2:
                if (sw->whoArg == obj->character) {
                    r = n;
                }
                break;
            case 3:
                if (sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 4:
                if (obj->isNpc != 0) {
                    r = n;
                }
                break;
            case 5:
                if (obj->isNpc != 0 && sw->whoArg == obj->character) {
                    r = n;
                }
                break;
            case 6:
                if (obj->isNpc != 0 && sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 7:
            case 8:
                break;
            }
            break;
        }
    }
    return r;
}

/* Whether switch n of room id lets the partner through. Kinds 0 and 2: only when it concerns the partner and bit `id`
   of the room's world flags is clear. Kinds 1, 6, 13, and kind 7 with id2 19 or 20: only when it concerns the partner.
   Every other switch lets it through. Answers 1 yes, 0 no.
   How the games differ: File 2's kind 7 lists four more id2 numbers (41 to 44); they let it through too.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 admit_single_room_condition_record(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw = gPartnerRooms[id].sw + n;

    switch (sw->kind) {
    /* Kinds 0 and 2: for the partner, and the room flag clear. */
    case 0:
    case 2:
        if (resolve_actor_applicable_room_condition(obj, n, id) == -1) {
            return 0;
        }
        if (BitOf(gWorldState.rooms[id][0], sw->id)) {
            return 0;
        }
        break;
    /* Kinds 1, 6, 13: for the partner. */
    case 1:
    case 6:
    case 13:
        if (resolve_actor_applicable_room_condition(obj, n, id) == -1) {
            return 0;
        }
        break;
    /* Kind 7: for the partner when id2 is 19 or 20; any other id2 lets everyone through. */
    case 7:
        switch (sw->id2) {
        case 19:
        case 20:
            if (resolve_actor_applicable_room_condition(obj, n, id) == -1) {
                return 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
#ifdef VERSION_F2   /* File 2 has four more switches */
        case 41:
        case 42:
        case 43:
        case 44:
#endif
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
    return 1;
}

/* Whether the partner may take the way from place `from` to `to` in room id (`to` -1: whether it may leave `from`
   at all). Ways of kinds 1 to 13 (doors and such) are closed while status bit 8 (not known yet) or PARTNER_NO_LINKS is
   set. Each way has four conditions on the room's ids (a byte each: 1 or 3 the id must be set, 2 it must be clear);
   kind 10 skips them. A door way (kinds 1 to 13), or leaving at all, also needs the place's switch to agree. Answers
   1 yes, 0 no.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 admit_single_room_node_edge(DrawObjFull *obj, s32 from, s32 to, s32 id) {
    s32 slot = -1;
    s32 sw = 0;
    SglPlace *pl;
    s32 i;
    u32 w;
    u8 c;

    if (from == to) {
        return 1;
    }
    pl = &gPartnerRooms[id].places[from];
    if (to == -1) {
        sw = 1;
    } else {
        /* Which of the place's four ways leads to `to`; none: no. */
        for (i = 0; i < 4; i++) {
            if (pl->next[i] == to) {
                slot = i;
                break;
            }
        }
        if (slot == -1) {
            return 0;
        }
        /* Door ways (kinds 1 to 13) are shut while status bit 8 or PARTNER_NO_LINKS is set; they also need the
           switch. */
        switch ((u8)pl->kind[slot]) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            if (obj->status & 8) {
                return 0;
            }
            if (obj->status & PARTNER_NO_LINKS) {
                return 0;
            }
            sw = 1;
            break;
        case 10:
            if (obj->status & 8) {
                return 0;
            }
            if (obj->status & PARTNER_NO_LINKS) {
                return 0;
            }
            sw = 1;
            goto check;
        case 0:
        default:
            break;
        }
        /* The way's four conditions on the room's ids: 1 or 3 the id must be set, 2 clear, 0 none. */
        w = pl->keys[slot];
            for (i = 0; i < 4; i++) {
            c = w >> (i * 8);
            switch (c) {
            case 0:
                break;
            case 1:
            case 3:
                if (gPartnerRooms[id].ids[i] == 0) {
                    return 0;
                }
                break;
            case 2:
                if (gPartnerRooms[id].ids[i] != 0) {
                    return 0;
                }
                break;
            }
        }
    }
/* The place's own switch (-1: none). */
check:
    if (sw != 0) {
        if (pl->sw != -1 && admit_single_room_condition_record(obj, pl->sw, id) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Player n's list of doors it has tried (one byte per door, in gPartnerBufs.buf).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 *get_single_actor_cross_room_visit_mask(s32 n) {
    return gPartnerBufs.buf + n * gPartnerBufs.size;
}

/* Forgets the way player n has walked: clears its list of tried doors and its seen bit on every place of every room
   (128 rooms, 128 places each). Called when the partner is given a new goal
   place (walking.c) and by places_and_zones.c.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_link_visits_and_occupancy(s32 n) {
    s32 i;
    u8 *p;
    s32 k;
    u8 mask;
    s32 room;

    p = get_single_actor_cross_room_visit_mask(n);
    for (i = 0; (u32)i < gPartnerBufs.size; i++) {
        *p++ = 0;
    }
    mask = ~(1 << n);
    for (i = 0; i < 128; i++) {
        for (k = 127; k >= 0; k--) {
            gPartnerRooms[i].seen[k] &= mask;
        }
    }
}

/* Whether the door table joins door i to a second door through other rooms (1 yes): a byte of gPartnerBufs.unk8, one
   per pair of doors. The second parameter is named player, but the callers pass a door number.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 Links_ReachableBy(s32 i, s32 player) {
    return gPartnerBufs.unk8[i + player * gPartnerBufs.size];
}

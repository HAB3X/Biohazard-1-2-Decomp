// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > walking.c */
/* SINGLE.BIN, the computer-controlled partners offline: walking. You see a partner set off for a place, walk from
   place to place, climb, go through doors, and turn and run as a player would. Every movement ends as the buttons
   and stick of the partner's pad for the frame (apply_actor_steering_flags).

   How it fits together: set_single_actor_navigation_destination gives the goal; advance_single_actor_navigation runs
   each frame and plans the next place (finding_the_way.c) on arrival; moving step 2 (dispatch_single_waypoint_action)
   runs the movement for the kind of way to the next place (0 walk, 1, 2, 8, 9 climb, 3, 4 a door, 5 and 10 to 12 a
   zone, 6, 7 and 13 ways of motion kinds 0x27 and 0x31).

   Distances are in game units. Headings: 0x10000 is a full turn (0x4000 a quarter, 0x1000 about 22 degrees).
   Words used below: flag 0x10000 is the character's "going through a door" mark (the door steps put it on); motion
   kind 0x1A is climbing (or dropping to another place), 0x21 to 0x24 going through a door and turning on the spot,
   0x27 and 0x31 two other way moves not named yet. unk1056 is the kind of way the partner takes next, moveWay the
   one it is on.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "enemy_ai.h"
#include "walking_decls.h"

extern void (*jtbl_00839490[])(DrawObjFull *obj); /* the moving steps' movements (by unk1054) */
s32 check_yaw_opposite_heading(DrawObjFull *obj, s32 a, f32 r);

/* One frame of the partner's walk to its goal. You see the partner walk on from place to place. Called every frame by
   following_and_waiting.c while the partner walks. When the partner comes within 50 game units of the place it heads
   for (100 while it goes through a door, flag 0x10000, or climbs, motion kind 0x1A), it plans the next one
   (refresh_single_actor_route_and_action); heights do not count while it goes through a door or turns (motion kinds
   0x21 to 0x24). Answers 1 when it has reached the goal, -1 when the way is shut (or, in the room on screen, while
   its "pushed back" mark pushedBack is on: push_walls.c puts it on when a wall pushes a character back), else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 advance_single_actor_navigation(DrawObjFull *obj) {
    s32 res;
    f32 r;
    F3 a;
    F3 b;

    res = 0;
    /* Already arrived or stuck: keep that answer. A replan was asked for (the new-room mark unk1064, put on when the
       partner changes room): plan now. */
    if (obj->navResult != 0) {
        return obj->navResult;
    }
    if (obj->unk1064 != 0) {
        obj->unk1064 = 0;
        return refresh_single_actor_route_and_action(obj);
    }
    /* How near counts as "there": 50 game units, 100 when climbing or with flag 0x10000. */
    if (obj->motionKind == 0x1A) {
        r = 100.0f;
    } else if (obj->flags & 0x10000) {
        r = 100.0f;
    } else {
        r = 50.0f;
    }
    /* The way it is on has shut: no way. */
    if (admit_single_room_node_edge(obj, obj->searchPlace, obj->nextPlace, obj->room) == 0) {
        return -1;
    }
    if (obj->room == gOptions.room && obj->pushedBack != 0) {
        return -1;
    }
    /* Another room: plan on once it stands at the next place. Same room: plan on when near the next place, or answer 1
       near the goal (heights ignored in motion kinds 0x21 to 0x24). */
    if (obj->room != obj->goalRoom) {
        if (obj->nextPlace != obj->prevNextPlace && obj->waitPlace == obj->nextPlace) {
            res = refresh_single_actor_route_and_action(obj);
        }
    } else if (obj->goalPlace != obj->nextPlace) {
        if (obj->nextPlace == obj->waitPlace) {
            a = *(F3 *)obj->pos;
            b = *(F3 *)obj->nextPos;
            switch (obj->motionKind) {
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
                a.v[1] = 0.0f;
                b.v[1] = 0.0f;
                break;
            }
            if (Dist_AtLeast(r, a.v, b.v) == 0) {
                res = refresh_single_actor_route_and_action(obj);
            }
        }
    } else if (obj->goalPlace == obj->waitPlace) {
        a = *(F3 *)obj->pos;
        b = *(F3 *)obj->goalPos;
        switch (obj->motionKind) {
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
            a.v[1] = 0.0f;
            b.v[1] = 0.0f;
            break;
        }
        if (Dist_AtLeast(r, a.v, b.v) == 0) {
            res = 1;
        }
    }
    /* The next place is the goal: head for the goal position itself. */
    if (obj->room == obj->goalRoom && obj->goalPlace == obj->nextPlace) {
        *(F3 *)obj->nextPos = *(F3 *)obj->goalPos;
        *(F3 *)obj->prevNextPos = *(F3 *)obj->goalPos;
        obj->nextPlace = obj->goalPlace;
        obj->prevNextPlace = obj->goalPlace;
    }
    return res;
}

/* Plans the partner's next two places toward its goal (select_actor_room_route) and how it takes the way to the next
   one (it writes the way's kind to unk1056, from the room data; at a door, the kind of the way back into it). Called
   when the partner sets off and each time it reaches a place. It marks the place
   it stands at as passed, so the ranked searches do not send it back. Answers 0, or -1 when there is no way.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 refresh_single_actor_route_and_action(DrawObjFull *obj) {
    u16 kind = 0;
    SglLink *l;
    s32 i;
    SglPlace *pl;
    s32 j;
    SglPlace *q;

    if (select_actor_room_route(obj, obj->goalPlace, obj->goalRoom) == -1) {
        return -1;
    }
    /* Mark this place passed, then find the kind of the way to the next place. */
    gPartnerRooms[obj->room].seen[obj->waitPlace] |= (u8)(1 << obj->kind);
    pl = &gPartnerRooms[obj->room].places[obj->waitPlace];
    for (i = 0; i < pl->n; i++) {
        if (pl->next[i] == obj->nextPlace) {
            kind = pl->kind[i];
            break;
        }
    }
    /* Standing at the door it will take: the kind of the way back into the door instead. */
    if (obj->unk10AA != -1) {
        l = &gPartnerBufs.links[obj->unk10AA];
        if (l->room == obj->room && l->place == obj->waitPlace) {
            for (i = 0; i < pl->n; i++) {
                q = &gPartnerRooms[obj->room].places[pl->next[i]];
                for (j = 0; j < q->n; j++) {
                    if (q->next[j] == obj->waitPlace) {
                        kind = q->kind[j];
                    }
                }
            }
        }
    }
    obj->unk1056 = kind;
    if (obj->room == obj->goalRoom && obj->goalPlace == obj->nextPlace) {
        *(F3 *)obj->nextPos = *(F3 *)obj->goalPos;
        *(F3 *)obj->prevNextPos = *(F3 *)obj->goalPos;
    }
    return 0;
}

/* Sends the partner off to a position in a room. You see the partner set off. Called by following_and_waiting.c when
   a goal gives it somewhere to go. It finds the goal's nearest place, forgets the way it walked before, and plans the
   first steps. A partner already climbing (motion kind 0x1A) or on a way of motion kind 0x27 or 0x31 keeps taking that
   kind of way. In the room on screen, away from a door, it may walk back to the place it stands at first: on most
   ways when that place is both within a quarter turn of the direction of the way on and 50 game units or more off
   (100 while it goes through a door or climbs); on a climbing way (kinds 1, 2, 8, 9) by heights instead, when that
   place and the next place are both above it or both below it. Answers 0, or -1 when there is no way (also while
   its "pushed back" mark pushedBack is on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 set_single_actor_navigation_destination(DrawObjFull *obj, f32 *pos, s32 room) {
    s32 r;
    s32 turn;
    u16 a;
    u16 b;
    f32 rr;
    f32 v[4];

    /* The new goal: its position, room and nearest place; forget the old walk and plan. */
    obj->navResult = 0;
    obj->unk1064 = 0;
    obj->unk10AA = -1;
    *(F3 *)obj->goalPos = *(F3 *)pos;
    obj->goalRoom = room;
#ifdef VERSION_F2   /* File 2's find_nearest_group_zero_room_node takes a third argument */
    obj->goalPlace = find_nearest_group_zero_room_node(pos, room, 0);
#else
    obj->goalPlace = find_nearest_group_zero_room_node(pos, room);
#endif
    clear_link_visits_and_occupancy(obj->kind);
    r = refresh_single_actor_route_and_action(obj);
    if (r != -1) {
        /* Already climbing, or in motion kind 0x27 or 0x31: keep a way of that kind. */
        switch (obj->motionKind) {
        case 0x1A:
            switch ((u8)obj->unk1056) {
            case 1:
            case 2:
            case 8:
            case 9:
                break;
            default:
                obj->unk1056 = 1;
                break;
            }
            break;
        case 0x27:
            switch ((u8)obj->unk1056) {
            case 6:
            case 7:
                break;
            default:
                obj->unk1056 = 6;
                break;
            }
            break;
        case 0x31:
            switch ((u8)obj->unk1056) {
            case 0xD:
                break;
            default:
                obj->unk1056 = 0xD;
                break;
            }
            break;
        }
        obj->moveWay = obj->unk1056;
        obj->navResult = 0;
        /* On screen, away from a door: go back to the place it stands at first when that lies ahead of it and far
           off, or (climbing) when it is not between that place and the next by height. */
        if (obj->room == gOptions.room) {
            if (find_single_cross_room_link_by_triplet(obj->room, gWorldState.roomVariant[obj->room],
                obj->waitPlace) == NULL) {
                copy_single_room_node_xyz(v, obj->room, obj->waitPlace);
                turn = 0;
                switch ((u8)obj->moveWay) {
                case 1:
                case 2:
                case 8:
                case 9:
                    if (obj->pos[1] < v[1]) {
                        if (obj->pos[1] < obj->nextPos[1]) {
                            turn = 1;
                        }
                    } else if (!(obj->pos[1] < obj->nextPos[1])) {
                        turn = 1;
                    }
                    break;
                default:
                    a = get_yaw_between_points(obj->pos, v);
                    b = get_yaw_between_points(obj->pos, obj->nextPos);
                    if ((u16)((u16)(a - b) + 0x4000) < 0x8000) {
                        if (obj->motionKind == 0x1A) {
                            rr = 100.0f;
                        } else if (obj->flags & 0x10000) {
                            rr = 100.0f;
                        } else {
                            rr = 50.0f;
                        }
                        if (Dist_AtLeast(rr, obj->pos, v) != 0) {
                            turn = 1;
                        }
                    }
                    break;
                }
                if (turn != 0) {
                    obj->prevNextPlace = obj->nextPlace;
                    *(F3 *)obj->prevNextPos = *(F3 *)obj->nextPos;
                    obj->nextPlace = obj->waitPlace;
                    *(F3 *)obj->nextPos = *(F3 *)v;
                }
            }
            if (obj->pushedBack != 0) {
                return -1;
            }
        }
    }
    if (obj->room == obj->goalRoom && obj->goalPlace == obj->nextPlace) {
        *(F3 *)obj->nextPos = *(F3 *)obj->goalPos;
        *(F3 *)obj->prevNextPos = *(F3 *)obj->goalPos;
        obj->nextPlace = obj->goalPlace;
        obj->prevNextPlace = obj->goalPlace;
    }
    return r;
}

/* Moving step 2: takes the way to the next place. You see the partner walk, climb or go through a door. Runs every
   frame while the partner walks. It switches to the next way's kind (unk1056) once the way it is on lets go (its
   "way busy" mark, wayBusy, is 0), then runs that kind's movement from the way-movement table (jtbl_00839490: 0
   walk, 1, 2, 8, 9 climb, 3, 4 a door, 5 a zone, 6, 7 and 13 a way of motion kind 0x27 or 0x31, 10 to 12 a zone).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void dispatch_single_waypoint_action(DrawObjFull *obj) {
    s32 i;

    /* Change to the next way only when the one it is on lets go; start its parts again. */
    if ((u8)obj->moveWay != (u8)obj->unk1056) {
        if (obj->wayBusy == 0) {
            obj->moveWay = obj->unk1056;
            for (i = 0; i < 4; i++) {
                obj->moveSubStep[i] = 0;
            }
        }
    } else {
        obj->moveWay = obj->unk1056;
    }
    /* Run that way kind's movement. */
    jtbl_00839490[(u8)obj->moveWay](obj);
}

/* Ways of kinds 3 and 4: through a door or the like (the zone the way names). You see the partner walk to the door,
   turn to it and press the action button. Runs every frame while the partner takes that way (moving step 2,
   dispatch_single_waypoint_action).
     part 1: walk to the door until Partner_PickHeading has it there;
     part 2: by the door's state (Switch_GetStatus, the door switch's state number; what each state is in the room
             is not named yet): 2 the step ends; 3 to 5 press the action button; 1 or 6 turn to face it. It waits
             until it is busy at the door (motion kind 10) or a zone's event marks it (flag 0x20000), kind 3 also for
             leaving the place;
     part 3: kind 3 ends at the goal; kind 4 goes back to part 2 once it is through the door (flag 0x10000 off).
   How the games differ: File 2 lets go of the way when a door zone (kind 2) is in state 6.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_waypoint_region_actions_3_4(DrawObjFull *obj) {
    s32 r = -1;
    u16 dir;
    s32 k;
    Zone *z;
    s32 id;

    /* The door's zone, its id and the heading to face it; no zone: do nothing. */
    z = Partner_FindChosenZone(obj, (obj->moveWay >> 8) & 0xFF);
    if (z == NULL) {
        return;
    }
    if (z->kind == 2) {
        id = z->u.id;
        dir = z->unk4C;
    } else {
        id = z->u.id;
        dir = *(s32 *)&z->unk56[2] - 0x8000;
    }
    k = Switch_GetStatus(id & 0xFFFF);
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->wayBusy = 1;
        /* fall through */
    /* part 1: walk to the door. */
    case 1:
#ifdef VERSION_F2
        if (z->kind == 2 && k == 6) {
            obj->wayBusy = 0;
        }
#endif
        r = Partner_PickHeading(obj, (obj->moveWay >> 8) & 0xFF);
        if (r == 0) {
            break;
        }
        obj->startPlace = obj->waitPlace;
        obj->moveSubStep[0]++;
        /* fall through */
    /* part 2: act on the door's state, wait for it to open. */
    case 2:
        r = Partner_PickHeading(obj, (obj->moveWay >> 8) & 0xFF);
        switch (k) {
        case 2:
            Partner_SetAction(obj, 0);
            return;
        case 3:
        case 4:
        case 5:
            obj->unkFF2[1] = 1;
            break;
        case 1:
        case 6:
            obj->wantHeading = dir;
            r = 0;
            break;
        }
        if ((u8)obj->moveWay == 3) {
            if (obj->startPlace == obj->waitPlace) {
                break;
            }
            if (obj->motionKind != 10 && !(obj->flags & 0x20000)) {
                break;
            }
        } else if (obj->motionKind != 10 && !(obj->flags & 0x20000)) {
            break;
        }
        obj->wayBusy = 0;
        obj->moveSubStep[0]++;
        /* fall through */
    /* part 3: through. */
    case 3:
        if ((u8)obj->moveWay == 3) {
            if (obj->navResult == 1) {
                Partner_SetAction(obj, 0);
                return;
            }
        } else if (!(obj->flags & 0x10000)) {
            obj->moveSubStep[0] = 2;
        }
        break;
    }
    apply_actor_steering_flags(obj, r);
}

/* Whether something the partner can open or push stands in its way to the next place: the room's collision grid
   (its map of walls and objects; Grid_ShortenSegment finds the first hit on the way) has a surface of kind 4, 8,
   0x10, 0x20, 0x40, 0x80 or 0x100 (the grid's numbers for surfaces that open or move, not named yet) less than 55
   game units ahead, and check_yaw_opposite_heading agrees (45 degrees, 50 game units). Answers 1 when it does;
   Partner_PickHeading then presses the action button.
   How the games differ: File 1 also counts kinds 0x200 and 0x800; File 2 only when the partner faces within 20
   degrees (0xE39) of its wanted heading.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_near_selected_waypoint_collision(DrawObjFull *obj) {
    s32 r = 0;
    s32 kind;
    f32 normal[3];
    f32 v[4];
    f32 hit[4];

    v[0] = obj->nextPos[0];
    v[2] = obj->nextPos[2];
    v[1] = 10.0f + obj->pos[1];
    if (Grid_ShortenSegment(obj->pos, v, hit,
            normal, -1, 0, &kind) != 0) {
        switch ((u16)kind) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
#ifdef VERSION_F2   /* File 2: and only when it faces within 0xE39 of the heading kept at 0x1038 */
            if (flvecCalcDistance(obj->pos, hit) < 55.0f &&
                flAbs((s16)(obj->rot[1] - obj->wantHeading)) <= 0xE39 && check_yaw_opposite_heading(obj, 0x2000,
                        50.0f) != 0) {
#else
        case 0x800:
        case 0x200:
            if (flvecCalcDistance(obj->pos, hit) < 55.0f && check_yaw_opposite_heading(obj, 0x2000, 50.0f) != 0) {
#endif
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Which way the partner should face (wantHeading) and how to steer. The answer is a steering order for
   apply_actor_steering_flags: 0 walk, 2 turn on the spot first, -1 "already facing the right way, nothing to do".
   What to face is chosen by sw:
     -1: toward the next place; answers 0 (walk);
     -2: keep the heading already set; answers -1 when it faces it (within 11 degrees, 0x800), else 2;
     any other number is a switch, and the code looks for its zone: inside the zone it faces the zone's own heading
     (zone kinds 0, 1, 2, 6) or the next place, pressing the action button, and answers 2 when more than 22 degrees
     (0x1000) off, else -1. Outside the zone (File 1) it walks to the next place when 30 game units or more from the
     zone's middle (kinds 1 and 6: its corner distance), else turns to the middle (2).
   It also presses the action button when test_near_selected_waypoint_collision finds something to open in the way.
   The way movements call it every frame.
   How the games differ: File 2 outside a zone always walks to the next place, and while it holds someone up
   (motion kind 0x16) it also presses run on that walk.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Partner_PickHeading(DrawObjFull *obj, s32 sw) {
    s32 r = -1;
    Zone *z;
    u16 a;
    u16 d;
    f32 rr;
    f32 c[3];
    f32 p[3];

    /* sw -1: face the next place. sw -2: is it facing wantHeading already? */
    if (sw == -1) {
        obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
        r = 0;
    } else if (sw == -2) {
        if ((u16)((u16)((u16)obj->rot[1] - obj->wantHeading) + 0x800) < 0x1000) {
            r = -1;
        } else {
            r = 2;
        }
    } else {
        /* A zone: the heading it asks for (the zone's own, or toward the next place). */
        z = Partner_FindChosenZone(obj, sw);
        switch (z->kind) {
        default:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            a = get_yaw_between_points(obj->pos, obj->nextPos);
            break;
        case 1:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 0:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 2:
            a = FIELD(z, u16, 0x4C);
            break;
        case 6:
            a = FIELD(z, u16, 0x48);
            break;
        }
        d = (u16)obj->rot[1] - a;
        /* Inside the zone: press the action button; turn first when more than 22 degrees off. */
        if (find_region_for_actor_condition(obj, D_0084E0A0, D_0023C264, sw) != 0) {
            r = -1;
            obj->unkFF2[1] = 1;
            if ((u16)(d + 0x1000) > 0x2000) {
                obj->wantHeading = a;
                r = 2;
            }
        } else {
            /* Outside: the zone's middle. */
            c[0] = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) >> 2;
            c[2] = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) >> 2;
            c[1] = z->top;
#ifdef VERSION_F2   /* File 2 always turns to the target; the distance it still takes is unused */
            switch (z->kind) {
            default:
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                break;
            case 1:
            case 6:
                p[0] = z->corner[0][0];
                p[2] = z->corner[0][1];
                p[1] = c[1];
                flvecCalcDistance(c, p);
                break;
            }
            obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
            r = 0;
#else
            switch (z->kind) {
            default:
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                rr = 30.0f;
                break;
            case 1:
            case 6:
                rr = 0.0f;
                p[0] = z->corner[0][0];
                p[2] = z->corner[0][1];
                p[1] = c[1];
                rr += flvecCalcDistance(c, p);
                break;
            }
            if (Dist_AtLeast(rr, obj->pos, c) != 0) {
                obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
                r = 0;
            } else {
                obj->wantHeading = get_yaw_between_points(obj->pos, c);
                r = 2;
                obj->unkFF2[1] = 1;
            }
#endif
        }
    }
    /* Something to open in the way: press the action button. */
    if (test_near_selected_waypoint_collision(obj) != 0) {
        obj->unkFF2[1] = 1;
#ifdef VERSION_F2
        if (obj->motionKind == 0x16) {
            obj->unkFF2[0] = 1;
        }
#endif
    }
    return r;
}

/* Turns the partner's wanted heading into its pad for this frame, as a player's thumbs would. Called every frame by
   the moving steps. how: -1 nothing; 0 walk: nearly behind it (within 11 degrees of a half turn) back and run (a quick
   turn); more than 67 degrees off (0x3000) turn left or right; else the stick, at full tilt, in the camera's terms.
   1 forward (wantHeading 1) or back (2); 2 turn on the spot until within 1.4 degrees (0x100); 3 turn left (0) or right;
   4 as 0 without the stick, forward only when within 11 degrees. (how is Partner_PickHeading's answer, or a number a
   way movement picks.) Then the run mark (unkFF2[0]) adds the run button and the "press action" mark (unkFF2[1]) the
   action button, as the step asked. Angles: 0x10000 is a full turn.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void apply_actor_steering_flags(DrawObjFull *obj, s32 how) {
    u16 d; u16 h;
    u16 cam;

    switch (how) {
    case -1:
        break;
    default:
    /* Walk: quick turn when nearly behind, turn when far off, else the stick. */
    case 0:
        h = obj->wantHeading;
        d = (u16)obj->rot[1] - h;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->motionKind != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else if ((u16)(d + 0x3000) > 0x6000) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (d > 0x8000) {
                obj->ctrl.cur |= 4;
            }
        } else {
            /* The stick works in the camera's terms, as for a player. */
            cam = Geom_HeadingTo(gCameraPos, gCameraTarget);
            obj->ctrl.rangle = obj->wantHeading - cam;
            obj->ctrl.rmag = 0x7F;
        }
        break;
    /* Forward or back (climbing). */
    case 1:
        if (obj->wantHeading == 1) {
            obj->ctrl.cur |= 1;
        } else if (obj->wantHeading == 2) {
            obj->ctrl.cur |= 2;
        }
        break;
    /* Turn on the spot. */
    case 2:
        h = obj->wantHeading;
        d = (u16)obj->rot[1] - h;
        if ((u16)(d + 0x100) > 0x200) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            } else {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    /* Turn left or right. */
    case 3:
        if (obj->wantHeading == 0) {
            obj->ctrl.cur |= 4;
        } else {
            obj->ctrl.cur |= 8;
        }
        break;
    /* Walk without the stick. */
    case 4:
        h = obj->wantHeading;
        d = (u16)obj->rot[1] - h;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->motionKind != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else {
            if ((u16)(d + 0x800) < 0x1000) {
                obj->ctrl.cur |= 1;
            }
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (d > 0x8000) {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    }
    /* The buttons the step asked for: run, then the action button. */
    if ((s8)obj->unkFF2[0] == 1) {
        obj->ctrl.cur |= 0x10;
        obj->ctrl.pressed |= 0x10;
    }
    if ((s8)obj->unkFF2[1] == 1) {
        obj->ctrl.cur |= 0x20;
        obj->ctrl.pressed |= 0x20;
    }
    obj->ctrl.released = 0;
}

/* Way kind 0: walk to the next place. Ends the step at the goal. Runs every frame while the partner takes that way
   (moving step 2, dispatch_single_waypoint_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void steer_single_waypoint_default_action(DrawObjFull *obj) {
    if (obj->navResult == 1) {
        Partner_SetAction(obj, 0);
    } else {
        apply_actor_steering_flags(obj, Partner_PickHeading(obj, -1));
    }
}

/* Ways of kinds 1, 2, 8 and 9: climbing (motion kind 0x1A). You see the partner walk to the steps or ladder, climb and
   step off. Runs every frame while the partner takes that way (moving step 2, dispatch_single_waypoint_action).
     part 1: walk to the way's zone until it climbs (after 1 second stuck, 30 frames, it plans again);
     part 2: while it climbs, push forward or back by whether the next place's height number is above or
             below its own; kinds 1 and 2 press the action button in a zone of kind 6 whose number at 0x4C is 0 to
             2 (a climb's end zone; the numbers are not named yet) when the way changes or it reached the goal;
     part 3: once off, end at the goal, else let go of the way.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_waypoint_actions_1_2_8_9(DrawObjFull *obj) {
    s32 r = -1;
    s32 i;
    u8 how;             /* unk1054's low byte */

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->wayBusy = 1;
        /* no break: the next piece runs at once, in the same frame */
    /* part 1: walk to the climb; replan after 1 second (30 frames) stuck. */
    case 1:
        if (obj->motionKind == 0x1A) {
            obj->moveSubStep[0]++;
        } else {
            r = Partner_PickHeading(obj, (u8)(obj->moveWay >> 8));
            if (r == -1) {
                obj->unkFF2[1] = 1;     /* 0xFF3 */
            } else if (obj->stuckTime >= 0x1E) {
                obj->unk1064 = 1;
            }
            break;
        }
        /* no break: the next piece runs at once, in the same frame */
    /* part 2: climb up or down. */
    case 2:
        if (obj->motionKind != 0x1A) {
            obj->moveSubStep[0]++;
        } else {
            how = obj->moveWay;
            switch (how) {
            case 1:
            case 2:
                if (how != (u8)obj->unk1056 || obj->navResult == 1) {
                    for (i = 0; i < D_0023C264; i++) {
                        if (D_0084E0A0[i]->kind == 6) {
                            switch (D_0084E0A0[i]->unk4C) {
                            case 0:
                            case 1:
                            case 2:
                                obj->unkFF2[1] = 1;
                                break;
                            }
                        }
                    }
                }
                /* no break: the next piece runs at once, in the same frame */
            case 8:
            case 9:
                obj->wantHeading = 0;
                break;
            default:
                obj->wantHeading = 0;
                break;
            }
            if (obj->pos[1] < obj->nextPos[1]) {
                obj->wantHeading = 1;
            } else {
                obj->wantHeading = 2;
            }
            r = 1;
            break;
        }
        /* no break: the next piece runs at once, in the same frame */
    /* part 3: off the climb. */
    case 3:
        if (obj->navResult == 1) {
            Partner_SetAction(obj, 0);
        } else {
            obj->wayBusy = 0;
            obj->moveSubStep[0]++;
        }
        break;
    case 4:
        Partner_SetAction(obj, 0);
        break;
    }
    apply_actor_steering_flags(obj, r);
}

/* Does nothing: an empty entry of the moving steps.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void single_actor_idle_action_noop(DrawObjFull *obj) {
}

/* Way kind 5: through a zone (the one the way names). Zones whose byte 0x31 is 0 have the partner face as the zone
   says, pressing the action button; any other walks to the next place. Ends the step when the zone is gone. Runs
   every frame while the partner takes that way (moving step 2, dispatch_single_waypoint_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_waypoint_condition_action_5(DrawObjFull *obj) {
    Zone *z = Partner_FindChosenZone(obj, (obj->moveWay >> 8) & 0xFF);
    s32 r;

    if (z == NULL) {
        Partner_SetAction(obj, 0);
        return;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: written as if/else,
       not as a list of cases, so the machine steps come out in the original's order. */
    switch (z->unk31) {
    default:
        r = Partner_PickHeading(obj, -1);
        break;
    case 0:
        r = Partner_PickHeading(obj, (obj->moveWay >> 8) & 0xFF);
        if (r == -1) {
            obj->unkFF2[1] = 1;
        }
        break;
    }
    apply_actor_steering_flags(obj, r);
}

/* Ways of kinds 6 and 7, taken in motion kind 0x27 (a way move the room data marks; not named yet). You see the
   partner walk into the way's zone, play that move, and walk on. Runs every frame while the partner takes that way
   (moving step 2, dispatch_single_waypoint_action).
     part 1: walk to the way's zone until the partner is in motion kind 0x27;
     part 2: while in it, turn left or right toward the next place; once out, end at the goal or let go of the way and
             walk to the next place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_single_waypoint_actions_six_seven(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->wayBusy = 1;
    case 1:
        if (obj->motionKind == 0x27) {
            obj->moveSubStep[0]++;
        } else {
            how = Partner_PickHeading(obj, (obj->moveWay >> 8) & 0xFF);
            if (how == -1) {
                obj->unkFF2[1] = 1;
            }
            break;
        }
    case 2:
        if (obj->motionKind == 0x27) {
            if ((u16)((u16)obj->rot[1] - get_yaw_between_points(obj->pos, obj->nextPos)) > 0x8000) {
                obj->wantHeading = 0;
            } else {
                obj->wantHeading = 1;
            }
            obj->unkFF2[0] = 0;
            how = 3;
        } else if (obj->navResult == 1) {
            Partner_SetAction(obj, 0);
        } else {
            obj->wayBusy = 0;
            obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
            how = 0;
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* Way kind 10: walk through the way's zone, pressing the action button once the partner faces the zone's heading
   (Partner_PickHeading answers -1);
   the step ends at the goal. Runs every frame while the partner takes that way (moving step 2,
   dispatch_single_waypoint_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_single_waypoint_action_ten(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
    case 1:
        how = Partner_PickHeading(obj, (obj->moveWay >> 8) & 0xFF);
        if (how == -1) {
            obj->unkFF2[1] = 1;
        }
        if (obj->navResult == 1) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* Ways of kinds 11 and 12: the same as kind 10 but it never ends the step itself. Runs every frame while the partner
   takes that way (moving step 2, dispatch_single_waypoint_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_waypoint_actions_11_12(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
    case 1:
        how = Partner_PickHeading(obj, (obj->moveWay >> 8) & 0xFF);
        if (how == -1) {
            obj->unkFF2[1] = 1;
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* Way kind 13: the same as kinds 6 and 7 (run_single_waypoint_actions_six_seven) with motion kind 0x31.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_single_waypoint_action_thirteen(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->wayBusy = 1;
    case 1:
        if (obj->motionKind == 0x31) {
            obj->moveSubStep[0]++;
        } else {
            how = Partner_PickHeading(obj, (obj->moveWay >> 8) & 0xFF);
            if (how == -1) {
                obj->unkFF2[1] = 1;
            }
            break;
        }
    case 2:
        if (obj->motionKind == 0x31) {
            if ((u16)((u16)obj->rot[1] - get_yaw_between_points(obj->pos, obj->nextPos)) > 0x8000) {
                obj->wantHeading = 0;
            } else {
                obj->wantHeading = 1;
            }
            obj->unkFF2[0] = 0;
            how = 3;
        } else if (obj->navResult == 1) {
            Partner_SetAction(obj, 0);
        } else {
            obj->wayBusy = 0;
            obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
            how = 0;
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* Stops the partner's way: clears the moving step's parts and lets go of the way, then puts the partner at its place
   (waitPlace), unless it is dead (status bit 0x20; File 2: 0x40). Called by going_to_other_rooms.c when a partner
   leaves the screen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_substates_and_snap_to_node(DrawObjFull *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->moveSubStep[i] = 0;
    }
    obj->wayBusy = 0;
#ifdef VERSION_F2
    if (!(obj->status & 0x40)) {
#else
    if (!(obj->status & 0x20)) {
#endif
        copy_single_room_node_xyz(obj->pos, obj->room, obj->waitPlace);
    }
}

/* Ends the moving step (back to step 0, standing). The entry of the moving steps for a partner in a room off screen
   that has nothing to do.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void reset_single_actor_action_to_zero(DrawObjFull *obj) {
    Partner_SetAction(obj, 0);
}

#pragma push
#pragma optimization_level 4
/* Moves the partner at once to the nearest other place it can reach that has no switch, and ends its goal and moving
   step. Nothing happens at a place without a switch whose mark byte (unk3C, not named yet) is 0, 1, 2 or 0x80.
   Called by
   going_to_other_rooms.c. The name is older than what the code shows: it does not walk, it is put there.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Partner_WalkToNearestPlace(DrawObjFull *obj) {
    SglPlace *pl;
    s32 i;
    s32 j;
    s32 count;
    s8 first;
    s8 second;
    s16 link;
    f32 d;
    F3 posA;
    F3 posB;
    s8 ids[128];
    f32 cost[128];

    /* Not from a place with no switch whose mark byte is 0, 1, 2 or 0x80. */
    pl = &gPartnerRooms[obj->room].places[obj->waitPlace];
    if (pl->sw == -1) {
        switch (*(s32 *)pl->unk3C) {
        case 3:
        case 4:
        case 0x81:
            break;
        default:
            switch (*(s32 *)pl->unk3C) {
            case 0:
            case 1:
            case 2:
            case 0x80:
                return;
            }
            break;
        }
    }
    /* Every other place with no switch it can reach, nearest first. */
    count = 0;
    for (i = 0; i < gPartnerRooms[obj->room].nplaces; i++) {
        if (i != obj->waitPlace && gPartnerRooms[obj->room].places[i].sw == -1) {
            if (dispatch_single_room_route_policy(obj, obj->room, obj->waitPlace, i, &first, &second, (f32 *)&posA,
                    (f32 *)&posB,
                              &d, &link, 1) != -1) {
                ids[count] = i;
                cost[count] = d;
                count++;
            }
        }
    }
    if (count == 0) {
        return;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (cost[i] > cost[j]) {
                first = ids[i];
                d = cost[i];
                ids[i] = ids[j];
                cost[i] = cost[j];
                ids[j] = first;
                cost[j] = d;
            }
        }
    }
    /* Put it on the nearest one; goal and moving step end. */
    obj->waitPlace = ids[0];
    copy_single_room_node_xyz(obj->pos, obj->room, obj->waitPlace);
    Partner_SetGoal(obj, 0);
    Partner_SetAction(obj, 0);
    obj->motionKind = 0; /* what others see it doing: nothing special */
}

#pragma pop

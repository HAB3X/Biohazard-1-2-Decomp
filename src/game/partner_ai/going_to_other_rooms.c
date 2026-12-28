// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > going_to_other_rooms.c */
/* SINGLE.BIN, the computer-controlled partners offline: going through doors into other rooms, and what a partner does
   in a room the game does not show. There its walk is only timed (advance_off_room_waypoint_timer): it waits the
   frames the walk would take and then stands at the next place. You see the result when you meet it again: it has
   used rounds, lost health and changed weapon.

   Ways that lead into another room have kinds 4, 5, 8, 9, 11 and 12 (the way kinds are listed in finding_the_way.c
   and walking.c). Times: 30 frames a second. Distances are in game units.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "giant_moth.h"
#include "game_partner_ai_decls.h"
#include "going_to_other_rooms_decls.h"

#ifdef VERSION_F2
#define STATUS_HELD 0x40    /* the status bit skipping Partner_WalkToNearestPlace (File 1: 0x20) */
#define STATUS_KEEP 0xD7FFE7FF
#else
#define STATUS_HELD 0x20
#define STATUS_KEEP 0xDBD7FFFF
#endif

s32 Partner_TakeWayToRoom(DrawObjFull *obj, s32 how);
void apply_room_transition_effects(void *p, s32 room, s32 here);

/* Goes through the way's door or passage; through stays set when there is none (the original has the
   code once per kind of way). */
#define GO_THROUGH() \
    do { \
        through = 1; \
        if ((at = Partner_TakeWayToRoom(obj, 0)) != -1) { \
            through = 0; \
            apply_room_transition_effects(obj, room, at); \
            if (obj->hp != 0) { \
                Partner_TakeWayToRoom(obj, 1); \
                if (obj->navResult == 0 && obj->room == obj->goalRoom) { \
                    obj->navResult = 1; \
                    obj->moveWay = 0; \
                } \
            } else { \
                Partner_WalkToNearestPlace(obj); \
                obj->navResult = 1; \
            } \
        } \
    } while (0)

s32 lookup_policy_value(s32 key, s32 a, s32 b, s32 col);

/* Per key (a room and variant): rows of (a, b) with four values, ending with a == 0xFF. */

void Actor_PlaceFromRoomData(DrawObjFull *obj, u16 room, u8 id, u8 kind);

/* Brings a partner on screen or takes it off when the room the game shows changes. A partner now in another room
   gets the off-screen mark (unk105B 1); on leaving the screen it is put on its nearest place, and for 15 seconds
   (the off-screen timer unk1060, 450 frames) coming back costs it nothing (apply_room_transition_effects). A partner
   back in the shown room loses the mark. Coming back with mode 0 (the room change itself), it is put on its nearest
   place and its current action starts again; with any other mode its moving step just starts over. Then mode 1 (a
   script or an item job moved it) restarts its script (Script_StartPartnerThread, the partner's own running copy of
   the room script). Every call clears the partner's passing states: the status marks outside STATUS_KEEP (the ones
   kept from frame to frame), its tilt and its motion. None of this moves a dead partner (STATUS_HELD: status bit
   0x20 in File 1, 0x40 in File 2, the bit the hurt code puts on at death; the name is older than that finding).
   Called when the room changes (mode 0) and by the scripts and the item jobs (mode 1) when a partner changes room.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 keeps other status bits, and calls func_00635950 (assembly, not yet in C) at the end.
   Games: Both games.
   Versions: Japanese. */
void Partner_EnterOrLeaveRoom(DrawObjFull *obj, s32 mode) {
#ifdef VERSION_F2   /* File 2 also calls func_00635950 at the end, and tests other status bits */
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the old mark is kept
       as a two-byte number and the room is read first, as the original does. */
    u16 old = obj->unk105B;
    u16 room = obj->room;

    if (room != gOptions.room) {
#else
    u8 old = obj->unk105B;

    if (obj->room != gOptions.room) {
#endif
        obj->unk105B = 1;
        if ((u8)old == 0) {
            obj->unk1060 = 0x1C2;
            if (!(obj->status & STATUS_HELD)) {
                Partner_WalkToNearestPlace(obj);
            }
            clear_substates_and_snap_to_node(obj);
        }
    } else {
        obj->unk105B = 0;
        if ((u8)old == 1) {
            if (mode == 0) {
                if (!(obj->status & STATUS_HELD)) {
                    Partner_WalkToNearestPlace(obj);
                }
                start_action_one_for_request(obj, obj->motionKind);
            } else {
                Partner_ClearSubSteps(obj, old);
            }
        }
    }
    if (mode == 1) {
        Script_StartPartnerThread(obj);
        if (obj->navResult == 1) {
            Partner_SetAction(obj, 0);
        }
    }
    obj->unk1064 = 1;
    obj->wayBusy = 0;
    obj->unkBD0 = 0;
    obj->status &= STATUS_KEEP;
    obj->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    obj->tilt = 0.0f;
    obj->motion = 0;
#ifdef VERSION_F2
    func_00635950(obj);
#endif
}

/* Moving step 2 off screen (walking, while the partner is in a room the game does not show). Runs every frame. It
   counts down the frames the walk to the next place would take (estimate_actor_travel_units; the count is kept at
   unk105C), then puts the partner on that place. On a way into another room it goes through the door: it asks
   whether it may (Partner_TakeWayToRoom), applies what happened on the way (apply_room_transition_effects), and
   then goes through; a partner with no health left is put on its nearest place instead (the GO_THROUGH steps above).
   It notes the kind of the way on, and stands (moving step 0) at the goal.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void advance_off_room_waypoint_timer(DrawObjFull *obj) {
    s32 room;
    s32 through = 0;
    s32 at;
    SglPlace *pl;
    s32 i;

    if (obj->moveSubStep[0] == 0) {
        *(s32 *)obj->unk105C = estimate_actor_travel_units(obj, obj->motionKind, obj->pos, obj->nextPos);
        obj->moveSubStep[0]++;
    }
    /* The walk's time is up: it stands at the next place. */
    if (*(s32 *)obj->unk105C <= 0) {
        obj->moveSubStep[0] = 0;
        *(F3 *)obj->pos = *(F3 *)obj->nextPos;
        obj->waitPlace = obj->nextPlace;
        if (obj->room == obj->goalRoom && obj->waitPlace == obj->goalPlace) {
            obj->navResult = 1;
        }
        room = obj->room;
        switch ((u8)obj->moveWay) {
        case 4:
        case 5:
        case 8:
        case 9:
            GO_THROUGH();
            break;
        case 11:
        case 12:
            GO_THROUGH();
            break;
        }
        /* The kind of the way on from here. */
        if (obj->navResult != 1) {
            pl = &gPartnerRooms[obj->room].places[obj->waitPlace];
            for (i = 0; i < pl->n; i++) {
                if (pl->next[i] == obj->prevNextPlace) {
                    obj->moveWay = pl->kind[i];
                    break;
                }
            }
        }
    } else {
        (*(s32 *)obj->unk105C)--;
    }
    if (obj->navResult == 1 && !through) {
        Partner_SetAction(obj, 0);
    }
}

/* Sets the motion kind (the number other code reads to know what a character is doing, as other players' machines
   and the enemies see it) for a partner off screen: while it walks (moving step 2), by the kind of way: 1 walking
   (3 running, when its run mark unkFF2[0] is on), 0x1A for kinds 1, 2, 8 and 9 (going through a door or lift, or
   dropping to another place), 0x27 for 6 and 7 and 0x31 for 13 (other moves, not named yet); at any other step 0
   (nothing special).
   Runs every frame before the off-screen moving step (dispatch_single_actor_off_room_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Partner_SetActionForMoveStep2(DrawObjFull *obj) {
    if (obj->aiStep != 2) {
        obj->motionKind = 0; /* what others see it doing: nothing special */
        return;
    }
    switch ((u8)obj->moveWay) {
    default:
        if ((s8)obj->unkFF2[0] == 0) {
            obj->motionKind = 1;
        } else {
            obj->motionKind = 3;
        }
        break;
    case 1:
    case 2:
    case 8:
    case 9:
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        obj->motionKind = 0x1A;
        break;
    case 6:
    case 7:
        obj->motionKind = 0x27; /* what others see it doing: number 0x27 (not named yet) */
        break;
    case 13:
        obj->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        break;
    }
}

/* A random number from 0 to n - 1 (0 when n is 0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 RandBelow(s32 n) {
    if (n != 0) {
        s32 r = random_number(1) & 0xFFFF;

        if (r != 0) {
            n = r % n;
        } else {
            n = 0;
        }
    }
    return n;
}

/* What a partner off screen went through in a room: run when it goes through a door from room into room here. You
   see the result when you meet it: fewer rounds, less health, another weapon. Nothing happens when here is the room
   the game shows and the partner left the screen less than 15 seconds ago (the off-screen timer unk1060).
     - n is twice the room's danger value plus 1 (lookup_policy_value: the room table D_008391A0, by scenario, then
       room and layout, then the difficulty's column; the same rows also hold each room's partner mode set, which
       Partner_SetModesForRoom reads in File 2);
     - it spends a random 0 to n - 2 rounds of its weapon (repeat_item_operation_bounded);
     - it loses a random 0 to n - 2 times 20, 40 or 60 health (the damage table D_0023B978, by the partner's damage
       level unk10A8, which room script op 0x1A8 sets);
     - it looks over its items, takes its best weapon in hand and loads it.
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the partner is taken
   from a plain address and declared second, which keeps the original's choice of where it holds the partner and
   the count.
   Games: Both games.
   Versions: Japanese. */
void apply_room_transition_effects(void *p, s32 room, s32 here) {
    s32 n;
    DrawObjFull *obj = p;
    s32 v;
    s32 step;

    if (gOptionsRoom[0] == here && obj->unk1060 != 0) {
        return;
    }
    n = lookup_policy_value(gOptionsScenario[0], room, gWorldState.roomVariant[room], gGameDifficulty[0]) * 2 + 1;
    if ((v = RandBelow(n)) > 1) {
        repeat_item_operation_bounded(obj, v - 1);
    }
    step = D_0023B978[(u8)obj->unk10A8];
    if ((n = RandBelow(n)) > 1) {
        Char_ChangeHealthIfOurs(obj, (n - 1) * step, 0);
    }
    service_inventory_auto_actions(obj);
    if ((s8)Partner_ChooseWeapon(obj, (u8 *)&obj->wantItem)) {
        change_single_actor_current_item(obj, (u8)obj->wantItem);
    }
    if ((s8)select_item_partner_action(obj, &obj->handItem, &obj->itemPlace)) {
        apply_item_partner_operation(obj, obj->itemPlace);
    }
}

/* Starts the partner walking (moving step 2) to the nearest door it can reach from its nearest place (the first in
   the list of reachable doors, nearest first, that Partner_ListReachableLinks8 makes). Answers 0 when it set off, 1
   when there is no door or no route. Used by fight action 12, which leaves the room (fighting_steps.c); you see the
   partner run for a doorway.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StartWalkToLink(DrawObjFull *obj, s32 unused) {
    F3 pos;
    u8 link[16];
#ifdef VERSION_F2
    s8 place = find_group_zero_node_with_segment_filter(obj->pos, obj->room, 0);
#else
    s8 place = find_group_zero_node_with_segment_filter(obj->pos, obj->room);
#endif
    u8 *buf = get_single_actor_cross_room_visit_mask(obj->kind);
    SglLink *l;

    if (!Partner_ListReachableLinks8(obj, obj->room, gWorldState.roomVariant[obj->room], place, link, 0, 0, 0, 0, buf,
        0, 1)) {
        return 1;
    }
    l = &gPartnerBufs.links[link[0]];
    copy_single_room_node_xyz(pos.v, l->room, l->place);
    if (set_single_actor_navigation_destination(obj, pos.v, l->room) == -1) {
        return 1;
    }
    Partner_SetAction(obj, 2);
    return 0;
}

/* Finds, in the rows starting at r, the first row for room a and layout b, and answers its value number col (the
   difficulty's column); 0 when there is none (the rows end at a room of 0xFF). Only lookup_policy_value uses it.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: kept as its own small
   function; written inside its caller, the end mark 0xFF is fetched in another place than the original's.
   Games: Both games.
   Versions: Japanese. */
static inline s32 WayValue(WayRow *r, s32 a, s32 b, s32 col) {
    while (r->a != 0xFF) {
        if (r->a == a && r->b == b) {
            return r->val[col];
        }
        r++;
    }
    return 0;
}

/* A room's danger value off screen: the room table's rows for scenario key (D_008391A0), then the row for room a
   and layout b, then value number col (the difficulty). Answers 0 when there is none. The same rows also carry the
   room's partner mode set (File 2's Partner_SetModesForRoom reads that byte). apply_room_transition_effects calls
   it when a partner off screen goes through a door.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 lookup_policy_value(s32 key, s32 a, s32 b, s32 col) {
    WayTable *t;
    WayRow *r = NULL;

    for (t = D_008391A0; t->key != -1; t++) {
        if (t->key == key) {
            r = t->rows;
            break;
        }
    }
    if (r == NULL) {
        return 0;
    }
    return WayValue(r, a, b, col);
}

/* match: (kept this way to rebuild the original exactly; the game plays the same) only the compiler's level-4
   setting prepares the loop's numbers before the loop as the original does. */
#pragma push
#pragma optimization_level 4
/* What kind of way leads into another room from `place` of `room`: the kind of a way back into `place` from the
   places it leads to (4, 5, 8 or 9 doors; 11 for kinds 11 and 12, the two-step doors), else by the place's switch
   (switch kind 0 gives 4, kind 1 gives 5, kind 6 with id 4 gives 8, with id 5 gives 9). Answers -1 when there is
   none. Partner_TakeWayToRoom calls it to know which door code to run.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 classify_single_node_reverse_edge_action(s32 room, s32 place) {
    s32 i;
    s32 j;
    s32 r = -1;
    SglPlace *p = &gPartnerRooms[room].places[place];
    SglPlace *q;
    SglSwitch *sw;
    s32 kind;

    if (p->n <= 0) {
        return -1;
    }
    for (i = 0; i < p->n; i++) {
        if (r != -1) {
            break;
        }
        q = &gPartnerRooms[room].places[p->next[i]];
        if (q->n > 0) {
            for (j = 0; j < q->n; j++) {
                if (q->next[j] == place) {
                    kind = q->kind[j];
                    switch ((u8)kind) {
                    case 4:
                    case 5:
                    case 8:
                    case 9:
                        r = kind;
                        break;
                    case 11:
                    case 12:
                        return 11;
                    /* the switch's list of cases (built as a table of where to go) covers kinds 0 to 13 */
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 6:
                    case 7:
                    case 10:
                    case 13:
                        break;
                    }
                }
            }
        }
    }
    if (r == -1 && p->sw != -1) {
        sw = &gPartnerRooms[room].sw[p->sw];
        switch (sw->kind) {
        case 0:
            return 4;
        case 1:
            return 5;
        case 6:
            switch (sw->id2) {
            case 4:
                return 8;
            case 5:
                r = 9;
                break;
            }
            break;
        }
    }
    return r;
}
#pragma pop

/* Takes the door at the partner's nearest place into the other room: how 0 only asks, how 1 goes through. Answers
   the room it leads to, or -1 when it cannot (the partner is dying, has the no-doors status bit PARTNER_NO_LINKS,
   there is no door it may take, or a door into the room on screen is shut: its switch's state is 2, 3 or 5).
   By the way's kind (classify_single_node_reverse_edge_action) it picks how the partner arrives (the arrival kind
   Actor_PlaceFromRoomData takes; what each looks like is not named yet): ways 8 and 9 are plain doors, arrival 4
   (for way 8 the door's number gets 0x80 added); way 4 is a door with a switch, arrival 1 or 5 by the switch's
   state; way 5 gives arrival 2; way 11 is a door to a place two steps on, arrival 6.
   Going through puts the partner in the new room (Actor_PlaceFromRoomData), on screen at its start
   (Player_RoomStartOwn) or off screen on its place, and restarts its script (its own running copy of the room
   script). Used off screen by the GO_THROUGH steps and by File 2's scripts.
   @bug: for a door with a switch into a room the game does not show, the arrival kind is never set, so whatever
   number was left over from earlier code is passed on.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 also turns down any other switch status.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_TakeWayToRoom(DrawObjFull *obj, s32 how) {
    s32 room;
    s32 id;
#ifdef NETFRONT_REGIONAL
    s32 type = 0;
#else
    s32 type;
#endif
    s32 at;
    SglLink *l;
    s32 dest;

    if (obj->status & 8) {
        return -1;
    }
    if (obj->status & PARTNER_NO_LINKS) {
        return -1;
    }
#ifdef VERSION_F2
    switch ((u8)classify_single_node_reverse_edge_action(obj->room, find_nearest_group_zero_room_node(obj->pos,
            obj->room, 0))) {
#else
    switch ((u8)classify_single_node_reverse_edge_action(obj->room, find_nearest_group_zero_room_node(obj->pos,
            obj->room))) {
#endif
    default:
        return -1;
    case 8:
        l = find_admitted_single_cross_room_link(obj, obj->room, gWorldState.roomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        type = 4;
        room = l->toRoom;
        id = l->unk8 | 0x80;
        at = l->toPlace;
        break;
    case 9:
        l = find_admitted_single_cross_room_link(obj, obj->room, gWorldState.roomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        type = 4;
        break;
    case 4:
        l = find_admitted_single_cross_room_link(obj, obj->room, gWorldState.roomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        if (room == gOptionsRoom[0]) {
            switch (Switch_GetStatus((u16)id)) {
#ifdef VERSION_F2
            default:        /* File 2 also turns down any other status */
#endif
            case 2:
            case 3:
            case 5:
                return -1;
            case 1:
            case 4:
                type = 1;
                break;
            case 6:
                type = 5;
                break;
            }
        }
        break;
    case 5:
        l = find_admitted_single_cross_room_link(obj, obj->room, gWorldState.roomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        type = 2;
        break;
    case 11:
        dest = get_actor_destination_node(obj);
        l = find_admitted_single_cross_room_link(obj, obj->room, gWorldState.roomVariant[obj->room], dest);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = find_chained_action_twelve_neighbor(obj, room, l->toPlace);
        type = 6;
        break;
    }
    switch (how) {
    case 0:
        break;
    case 1:
        obj->waitPlace = at;
        Actor_PlaceFromRoomData(obj, room, id, type);
        if (type == 6 && obj->room == obj->goalRoom) {
            obj->navResult = 1;
        }
        if (obj->room == gOptionsRoom[0]) {
            Player_RoomStartOwn(obj);
        } else {
            copy_single_room_node_xyz(obj->pos, obj->room, obj->waitPlace);
        }
        Script_StartPartnerThread(obj);
        obj->moveWay = 0;
        break;
    }
    return room;
}

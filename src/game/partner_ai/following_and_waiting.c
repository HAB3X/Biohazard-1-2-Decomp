// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > following_and_waiting.c */
/* SINGLE.BIN, the computer-controlled partners offline: the goals that keep a partner near the player, and its own
   trouble. You see a partner wander about a room and wait, walk to a spot, stay beside you, follow you into another
   room, come to you when you are dying, and call for help when it is dying or down itself.

   Goals (thinking steps, D_00839240; the list is at choosing_a_goal.c's top):
      1 run_single_actor_timed_local_wander_goal    2 func_00823FF0    3 run_reference_offset_follow_goal
      4 run_room_wander_follow_goal    10 (File 1) Partner_StepFollowFirstPlayer    13 run_flag8_reference_nav_goal
     14 Partner_StepWhileDown
   Moving steps: 1 turn_actor_toward_reference_actor, 7 maintain_reference_interaction; walking is moving step 2
   (walking.c).

   Every goal here stops on the events in its mask (test_single_actor_goal_interruption_mask, choosing_a_goal.c):
   0xFFF all of them; 0xFF9 all but a change in the player's or its own health; 0x9BE neither the player holding an
   item out nor the bring-an-item timer (unk108A).
   The "walk mark" (bit 1 of unk1034, which a script sets) makes the partner run all the way where it would walk.
   The player in trouble, as these goals test it: dying (status bit 8); caught and struggling (motion kind 0x30 with
   flag 0x1000000, step 0xC5's struggle); or in the held pose of action 1 step 215 (motion kind 0x25, not named yet).
   Motion kind 0x3B is a character held up by a helper (the pair walk of being helped up); 0x16 is the helper.
   Times: plain counters count at 30 frames a second (90 frames are 3 seconds). Distances are in game units; angles
   0x10000 to a full turn. The player is gPlayers[0].

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "actor_step.h"
#include "game_partner_ai_decls.h"
#include "enums/condition.h"
#include "ctrl_bits.h"

#ifdef VERSION_F2
#endif

/* A random wait for the wander goals: 1 to hi seconds (whole seconds, never under lo), answered in frames (30 a
   second).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 roll_random_counter_times_30(s32 lo, s32 hi) {
    s32 n = random_number(1) & 0xFFFF;

    if (n != 0) {
        n %= hi;
    }
    n++;
    if (n < lo) {
        n = lo;
    }
    return n * 30;
}

/* Goal 10's thinking step in File 1 (help the player): the partner goes to the player's side and stays there. You
   see it run to you and stay beside you. Runs every frame while goal 10 is on.
   Why it came (thinkStep[3], set by Partner_ChooseGoal): 0 the player is dying (status bit 8), 1 the player is
   caught and struggling (motion kind 0x30 with flag 0x1000000), 2 the player is in the held pose (motion kind
   0x25). The goal ends at once when that reason has gone or the player is in another room.
     part 0: within reach (80 game units, 100 for reason 2) start moving step 7 (maintain_reference_interaction, with
             the reason passed in moveSubStep[3], the moving step's fourth counter) and go to part 3; else walk
             (moving step 2) to the player, or for reasons 1 and 2 to the place nearest the player (part 1);
     part 1: follow the route; on arrival start moving step 7 (part 2); a route that ended short starts part 0 again;
     part 2: when the player moves out of reach, start part 0 again;
     part 3: nothing more: the partner stays with moving step 7 until the reason goes or an event stops the goal
             (it never goes back to part 0 from here).
   It also ends on an event in mask 0x9BE (file top).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 uses run_partner_beside_lead_step (following_and_waiting_f2.c) for goal 10.
   Games: File 1 only.
   Versions: Japanese. */
s32 Partner_StepFollowFirstPlayer(DrawObjFull *obj) {
    f32 dist = gCharRelations[obj->kind][gPlayers[0].kind].dist;
    f32 limit;
    DrawObjFull *p = gPlayers;
    s32 stop = 0;
    F3 pos;
    s8 place;

    /* Has the reason gone? (stop 1: end the goal) */
    switch (obj->thinkStep[3]) {
    case 0:
    default:
        if (!(p->status & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->motionKind == 0x30 && (p->flags & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->motionKind != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
    }
    if (obj->room != p->room) {
        stop = 1;
    }
    if (stop) {
        Partner_SetGoal(obj, 0);
        Partner_SetAction(obj, 0);
        return 0;
    }
    switch (obj->thinkStep[0]) {
    case 0:
        if (dist <= limit) {
            obj->thinkStep[0] = 3;
            Partner_SetAction(obj, 7);
            obj->moveSubStep[3] = obj->thinkStep[3];
        } else {
            obj->thinkStep[0]++;
            pos = *(F3 *)p->pos;
            if (obj->thinkStep[3] != 0) {
                place = select_position_node_query_mode(p, pos.v, 1);
                if (place == -1) {
                    Partner_SetGoal(obj, 0);
                    return 0;
                }
                copy_single_room_node_xyz(pos.v, p->room, place);
            }
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            Partner_SetAction(obj, 2);
        }
        break;
    case 1:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
        if (dist <= limit) {
            obj->thinkStep[0]++;
            Partner_SetAction(obj, 7);
            obj->moveSubStep[3] = obj->thinkStep[3];
        } else if (obj->navResult == 1 && obj->aiStep == 0) {
            obj->thinkStep[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= limit)) {
            obj->thinkStep[0] = 0;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0x9BE)) {
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Goal 13's thinking step: the partner itself is dying (status bit 8). You see it use what it carries on itself,
   come to you and call for help (situation 4) every 3 seconds. Runs every frame while goal 13 is on.
   It turns into goal 14 when a helper holds the partner up (motion kind 0x3B) and ends when it is no longer dying.
     part 0: look over its items (request 2: cures and heals itself); answers 1 when that started something;
     part 1: in the player's room, walk (moving step 2) to the place nearest the player, unless that place has a way
             of kind 12 (a kind of way the room data marks; not named yet), is a door to another room, or is where
             it stands already;
     part 2: follow the route; on arrival start part 1 again.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 run_flag8_reference_nav_goal(DrawObjFull *obj) {
    DrawObjFull *p = &gPlayers[0];
    F3 pos;
    s32 place;

    if (obj->motionKind == 0x3B) {
        Partner_SetGoal(obj, 0xE);
        Partner_SetAction(obj, 0);
        return 0;
    }
    if (!(obj->status & 8)) {
        Partner_SetGoal(obj, 0);
        Partner_SetAction(obj, 0);
        return 0;
    }
    /* Every 90 frames (3 seconds) call for help; not the first time round. */
    if (obj->thinkTimer[0] != 0) {
        obj->thinkTimer[0]--;
    } else {
        obj->thinkTimer[0] = 0x5A;
        if (obj->thinkStep[1] != 0) {
            Partner_QueueAdLib(obj, 4);
        } else {
            obj->thinkStep[1]++;
        }
    }
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkStep[0]++;
        obj->inventoryEvents = 2;
        if (Partner_ServiceInventoryEvents(obj)) {
            return 1;
        }
        /* no break: the next piece runs at once, in the same frame */
    case 1:
        if (obj->room != p->room) {
            break;
        }
        pos = *(F3 *)p->pos;
        place = select_position_node_query_mode(obj, pos.v, 1);
        if (room_node_has_action_twelve(obj, obj->room, gWorldState.roomVariant[obj->room], place)) {
            return 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->room, gWorldState.roomVariant[obj->room], place)) {
            return 0;
        }
        if (obj->waitPlace == place) {
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos.v, obj->room) == -1) {
            return 0;
        }
        Partner_SetAction(obj, 2);
        obj->thinkStep[0]++;
        /* no break: the next piece runs at once, in the same frame */
    case 2:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            return 0;
        }
        if (obj->navResult == 1 && obj->aiStep == 0) {
            obj->thinkStep[0] = 1;
        }
        break;
    }
    return 0;
}

/* Goal 2's thinking step: walk to a place in its room and wait there a moment. You see the partner walk to a spot
   and stand. Runs every frame while goal 2 is on.
     part 0: pick a place it can reach, by the places' weights (choose_weighted_admitted_room_node; not the one it
             stands at), and walk there (moving step 2); it may not change its mind for 2 seconds (holdTimer 60);
     part 1: follow the route; within 400 game units of the end, walk instead of run (unless the walk mark is
             on). A route that ends at a door into another room ends the goal once the partner is through. On
             arrival: look over its items (requests 1, 2, 4, 8: pick up, look over, change weapon, reload; answers 1
             when that started something), then wait 1 to 4 seconds (part 2);
     part 2: wait, then end the goal.
   It also ends on any event in mask 0xFFF (every stop event, file top).
   How the games differ: in File 2, while it holds the player up (motion kind 0x16), it walks while its helping wait
   (the number at 0x10D6, which maintain_reference_interaction sets) runs, and runs once that has run out.
   Games: Both games.
   Versions: Japanese. */
s32 func_00823FF0(DrawObjFull *obj) {
    s32 done = 0;
    s8 place;
    f32 pos[4];

    switch (obj->thinkStep[0]) {
    case 0:
        place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 0);
        if (place == -1) {
            Partner_SetGoal(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos, obj->room) == -1) {
            Partner_SetGoal(obj, 0);
            return 0;
        }
        Partner_SetAction(obj, 2);
        obj->holdTimer = 60;
        obj->thinkStep[0]++;
        break;
    case 1:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && Dist_AtLeast(400.0f, obj->pos, obj->goalPos) == 0) {
            obj->unkFF2[0] = 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->goalRoom, gWorldState.roomVariant[obj->goalRoom],
            obj->goalPlace) != 0) {
            if (obj->room != obj->goalRoom) {
                done = 1;
            }
        } else if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                obj->inventoryEvents = 15;
                if (Partner_ServiceInventoryEvents(obj) != 0) {
                    return 1;
                }
                obj->thinkStep[0]++;
                obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
            } else {
                done = 1;
            }
        }
        break;
    case 2:
        if (obj->thinkTimer[0] == 0) {
            done = 1;
        } else {
            obj->thinkTimer[0]--;
        }
        break;
    }
#ifdef VERSION_F2   /* File 2: holding 0x16, 0x100E follows the u16 at 0x10D6 */
    if (obj->motionKind == 0x16) {
        if (FIELD(obj, u16, 0x10D6) != 0) {
            obj->unkFF2[0] = 0;
        } else {
            obj->unkFF2[0] = 1;
        }
    }
#endif
    if (test_single_actor_goal_interruption_mask(obj, 0xFFF) != 0) {
        done = 1;
    }
    if (done != 0) {
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Goal 3's thinking step: stay beside the player. You see the partner walk to a spot just beside you. Runs every
   frame while goal 3 is on. The spot: 100 game units from the player along the room's depth (the z direction; one
   way for partners of odd number, the other way for even), or the player's own spot when something stands in the
   way; then the place nearest it.
     part 0, far (more than 300 game units away, or in another room; thinkStep[1] 0): walk there with a 10-second
             limit (0x12C frames, counted only while the partner is in the room the game shows); near (thinkStep[1]
             1): walk there, at a walk (unless the walk mark is on). Either way it may not change its mind for 2
             seconds.
             A place with a way of kind 12, a door to another room, the place it stands at, or (near) no place ends
             the goal; a place it cannot reach starts goal 2 instead;
     part 1: from afar, once within 300 units, its way clear and not busy: end the goal and answer 1. Else follow the
             route; on arrival look over its items (requests 1, 2, 4, 8; answers 1 when that started something), then
             end the goal.
   It also ends when the 10-second limit runs out, and on the events in mask 0xFF9 (from afar) or 0xFFF (near).
   @bug: the stop mask is not set when thinkTimer[0] has just run out, so test_single_actor_goal_interruption_mask
   gets whatever number was left over from earlier code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 run_reference_offset_follow_goal(DrawObjFull *obj) {
    s32 mask;
    DrawObjFull *p = &gPlayers[0];
    f32 dist = gCharRelations[obj->kind][gPlayers[0].kind].dist;
    F3 pos;
    s32 out;
    s8 place;

    switch (obj->thinkStep[0]) {
    case 0:
        if (!(dist <= 300.0f) || obj->room != p->room) {
            obj->thinkStep[1] = 0;
            pos = *(F3 *)p->pos;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_nav_segment_collision(p->pos, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->pos;
            }
            place = select_position_node_query_mode(p, pos.v, 2);
            if (room_node_has_action_twelve(obj, p->room, gWorldState.roomVariant[p->room], place)) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->room, gWorldState.roomVariant[p->room], place)) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            if (obj->room == p->room && obj->waitPlace == place) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->room, place);
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                Partner_SetGoal(obj, 2);
                return 0;
            }
            Partner_SetAction(obj, 2);
            obj->holdTimer = 0x3C;
            obj->thinkTimer[0] = 0x12C;
        } else {
            obj->thinkStep[1] = 1;
            pos = *(F3 *)p->pos;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_nav_segment_collision(p->pos, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->pos;
            }
            place = select_position_node_query_mode(p, pos.v, 2);
            if (place == -1) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            if (room_node_has_action_twelve(obj, p->room, gWorldState.roomVariant[p->room], place)) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->room, gWorldState.roomVariant[p->room], place)) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            if (obj->waitPlace == place) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->room, place);
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                Partner_SetGoal(obj, 2);
                return 0;
            }
            Partner_SetAction(obj, 2);
            if (!(obj->unk1034 & 1)) {
                obj->unkFF2[0] = 0;
            }
            obj->holdTimer = 0x3C;
        }
        obj->thinkStep[0]++;
        break;
    case 1:
        if (obj->thinkStep[1] == 0 && obj->wayBusy == 0 && dist <= 300.0f && !Partner_IsBusy(obj)) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 1;
        }
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
        if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                obj->inventoryEvents = 0xF;
                if (Partner_ServiceInventoryEvents(obj)) {
                    return 1;
                }
                Partner_SetGoal(obj, 0);
            } else {
                Partner_SetGoal(obj, 0);
            }
        }
        break;
    }
    if (obj->thinkStep[1] == 0) {
        if (obj->thinkTimer[0] == 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
        } else {
            if (obj->room == gOptionsRoom[0]) {
                obj->thinkTimer[0]--;
            }
            mask = 0xFF9;
        }
    } else {
        mask = 0xFFF;
    }
    if (test_single_actor_goal_interruption_mask(obj, mask)) {
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Goal 4's thinking step: go where the player is. You see the partner walk about your room, or come after you from
   another room. Runs every frame while goal 4 is on.
     part 0: in the player's room (thinkStep[1] 0): a place of the room by its weights (only ones that are not doors);
             in another room (thinkStep[1] 1): the place nearest the player, unless it has a way of kind 12 or is a
             door. Walk there (moving step 2); it may not change its mind for 2 seconds. A place it cannot reach starts
             goal 2 instead;
     part 1: when the partner comes into the player's room from afar, or the player leaves the room it walked about
             in, end the goal and answer 1. Within 400 game units of the end, walk instead of run (unless the walk
             mark is on). On arrival look over its items (requests 1, 2, 4, 8; answers 1 when that started
             something), then
             stand and wait 1 to 4 seconds (part 2);
     part 2: wait, then end the goal.
   It also ends on any event in mask 0xFFF (every stop event, file top).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 run_room_wander_follow_goal(DrawObjFull *obj) {
    DrawObjFull *p = &gPlayers[0];
    F3 pos;
    s8 place;
    s32 left;
    s32 room;

    switch (obj->thinkStep[0]) {
    case 0:
        if (obj->room == p->room) {
            obj->thinkStep[1] = 0;
            place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 1);
            if (place == -1) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, obj->room, place);
            room = obj->room;
        } else {
            obj->thinkStep[1] = 1;
            pos = *(F3 *)p->pos;
            place = select_position_node_query_mode(p, pos.v, 1);
            if (room_node_has_action_twelve(obj, p->room, gWorldState.roomVariant[p->room], place)) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->room, gWorldState.roomVariant[p->room], place)) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            room = p->room;
        }
        if (set_single_actor_navigation_destination(obj, pos.v, room) == -1) {
            Partner_SetGoal(obj, 2);
            return 0;
        }
        Partner_SetAction(obj, 2);
        obj->holdTimer = 0x3C;
        obj->thinkStep[0]++;
        break;
    case 1:
        left = 0;
        if (obj->room == p->room) {
            if (obj->thinkStep[1] == 1) {
                left = 1;
            }
        } else if (obj->thinkStep[1] == 0) {
            left = 1;
        }
        if (left) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 1;
        }
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && !Dist_AtLeast(400.0f, obj->pos, obj->goalPos)) {
            obj->unkFF2[0] = 0;     /* 0xFF2 */
        }
        if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                obj->inventoryEvents = 0xF;
                if (Partner_ServiceInventoryEvents(obj)) {
                    return 1;
                }
                obj->thinkStep[0]++;
                obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
                Partner_SetAction(obj, 1);
            } else {
                Partner_SetGoal(obj, 0);
            }
        }
        break;
    case 2:
        if (obj->thinkTimer[0] == 0) {
            Partner_SetGoal(obj, 0);
        } else {
            obj->thinkTimer[0]--;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0xFFF)) {
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Moving step 7: the partner, beside the player in trouble, turns to face the player and acts. You see it turn to
   you and help. Runs every frame while the step is on (goal 10 starts it, with its reason in moveSubStep[3]: 0 the
   player is dying, 1 caught and struggling, 2 in the held pose; File 2 also 3, the player in danger).
   It stands (moving step 0) when the reason has gone, the player is in another room or more than 80 game units away
   (100 for reason 2). Facing the player (within a quarter turn): reason 0 starts its action with the player
   (Char_StartRequestWithNearbyActor: the helping-up), the others press the action button (through unkFF2[1], the
   partner's "press action" mark), which frees a caught player.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: in File 2, after pressing the button (reasons 1 and 2) it stands once its helping wait
   (the number at 0x10D6) has run out; for reasons 0 and 3, while it already holds the player up (motion kind 0x16),
   it sets that wait to 10 to 20 seconds instead of acting, then stands when it runs out.
   Games: Both games.
   Versions: Japanese. */
void maintain_reference_interaction(DrawObjFull *obj) {
    f32 dist = gCharRelations[obj->kind][gPlayers[0].kind].dist;
    f32 limit;
    s32 r;
    DrawObjFull *p = gPlayers;
    s32 stop = 0;

    switch (obj->moveSubStep[3]) {
    case 0:
    default:
        if (!(p->status & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->motionKind == 0x30 && (p->flags & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->motionKind != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
#ifdef VERSION_F2   /* File 2: unk1008[3] 3, while the player isn't in danger */
    case 3:
        if (p->condition != CONDITION_DANGER) {
            stop = 1;
        }
        limit = 80.0f;
        break;
#endif
    }
    if (obj->room != p->room) {
        stop = 1;
    }
    if (!(dist <= limit)) {
        stop = 1;
    }
    if (stop) {
        Partner_SetAction(obj, 0);
        return;
    }
    /* Turn toward the player. */
    obj->wantHeading = get_yaw_between_points(obj->pos, p->pos);
    r = Partner_PickHeading(obj, -2);
#ifdef VERSION_F2   /* File 2: then waits out the u16 at 0x10D6 before stopping; holding 0x16, it starts that
                       wait (600-1199 frames, half at 30 a second) instead of calling
                       Char_StartRequestWithNearbyActor */
    switch (obj->moveSubStep[0]) {
    case 0:
        if ((u16)((u16)((u16)gCharRelations[obj->kind][p->kind].angle - obj->wantHeading) + 0x4000) < 0x8000) {
            switch (obj->moveSubStep[3]) {
            case 0:
            case 3:
                if (obj->motionKind == 0x16) {
                    obj->moveSubStep[0]++;
                    FIELD(obj, u16, 0x10D6) = gOptionsHalfRate[0] != 0 ? ((random_number(1) & 0xFFFF) % 600 + 600) / 2
                                                                 : (random_number(1) & 0xFFFF) % 600 + 600;
                } else {
                    Char_StartRequestWithNearbyActor(obj);
                }
                break;
            case 1:
            case 2:
            default:
                obj->moveSubStep[0]++;
                obj->unkFF2[1] = 1;
                break;
            }
        }
        break;
    default:
        if (FIELD(obj, u16, 0x10D6) == 0) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
#else
    if ((u16)((u16)((u16)gCharRelations[obj->kind][p->kind].angle - obj->wantHeading) + 0x4000) < 0x8000) {
        switch (obj->moveSubStep[3]) {
        case 0:
            Char_StartRequestWithNearbyActor(obj);
            break;
        case 1:
        case 2:
        default:
            obj->unkFF2[1] = 1;
            break;
        }
    }
#endif
    apply_actor_steering_flags(obj, r);
}

/* Goal 1's thinking step: wander about the room. You see the partner stand a while, walk to another spot, stand
   again. Runs every frame while goal 1 is on. The goal lasts its character's time (the wander-time table
   D_00838D80, kept in thinkTimer[1]: from
   30 seconds for Jim to 10 minutes for Yoko in File 1; 1 to 7 minutes in File 2).
     part 0: stand (moving step 1) for 15 seconds (450 frames); it may not change its mind for 5 seconds;
     part 1: wait out the stand (File 2: the goal ends here when its wish for goal 1, weights[4], is 250 or more);
     part 2: walk (moving step 2) to a place of the room by the places' weights (only ones that are not doors); it
             may not change its mind for 3 seconds;
     part 3: follow the route; on arrival stand 1 to 4 seconds and start part 1 again, or end the goal when its time
             is up; a route that ended short also stands 1 to 4 seconds.
   It walks, not runs (unless the walk mark is on), and ends on any event in mask 0xFFF (every stop event, file top).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 run_single_actor_timed_local_wander_goal(DrawObjFull *obj) {
    F3 pos;
    s8 place;

    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkStep[0]++;
        obj->thinkTimer[0] = 450;
        obj->thinkTimer[1] = D_00838D80[obj->character];
        obj->holdTimer = 150;
        Partner_SetAction(obj, 1);
        break;
    case 1:
        if (obj->thinkTimer[0] != 0) {
            obj->thinkTimer[0]--;
            break;
        }
        obj->thinkStep[0]++;
#ifdef VERSION_F2
        if (obj->weights[4] >= 0xFA) {   /* the wish for this goal (Partner_ChooseGoal' case 4) */
            Partner_SetGoal(obj, 0);
            return 0;
        }
#endif
        /* no break: part 2 runs at once, in the same frame */
    case 2:
        place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 1);
        if (place == -1) {
            Partner_SetGoal(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos.v, obj->room) == -1) {
            Partner_SetGoal(obj, 0);
            return 0;
        }
        Partner_SetAction(obj, 2);
        obj->holdTimer = 90;
        obj->thinkStep[0]++;
        break;
    case 3:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
        if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                if (obj->thinkTimer[1] != 0) {
                    obj->thinkStep[0] = 1;
                    obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
                    Partner_SetAction(obj, 1);
                } else {
                    Partner_SetGoal(obj, 0);
                }
            } else {
                obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
                Partner_SetAction(obj, 1);
            }
        }
        break;
    }
    if (obj->thinkTimer[1] != 0) {
        obj->thinkTimer[1]--;
    }
    if (!(obj->unk1034 & 1)) {
        obj->unkFF2[0] = 0;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0xFFF)) {
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Moving step 1: the partner turns to face the player. You see it turn on the spot toward you. Runs every frame
   while the step is on, only in the player's room and not while a helper holds it up (motion kind 0x3B). Facing more
   than a quarter turn away, it turns until within about 4 degrees (0x300); else it stands at once (moving step 0).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void turn_actor_toward_reference_actor(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];
    u16 a;

    if (obj->room == gPlayers[0].room && obj->motionKind != 0x3B) {
        switch (obj->moveSubStep[0]) {
        case 0:
            a = get_yaw_between_points(obj->pos, me->pos);
            if ((u16)((u16)((u16)obj->rot[1] - a) + 0x4000) > 0x8000) {
                obj->moveSubStep[0]++;
                obj->wantHeading = a;
            } else {
                Partner_SetAction(obj, 0);
            }
            break;
        case 1:
            if ((u16)((u16)((u16)obj->rot[1] - obj->wantHeading) + 0x300) < 0x600) {
                Partner_SetAction(obj, 0);
            } else {
                apply_actor_steering_flags(obj, 2);
            }
            break;
        }
    }
}

/* Goal 14's thinking step: the partner is down and a helper holds it up (motion kind 0x3B). You hear it call out:
   situation 2 after a third of a second (10 frames), then situation 3 every 6 seconds (180 frames). The goal ends
   when the helper lets it go.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 holds the run button (CTRL_RUN) every frame while its File 2 mark 0x400 (in the
   marks at 0x10BA) is on; what puts that mark on is not known yet.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepWhileDown(DrawObjFull *obj) {
    if (obj->motionKind != 0x3B) {
        Partner_SetGoal(obj, 0);
        Partner_SetAction(obj, 0);
        return 0;
    } else {
#ifdef VERSION_F2
        if (obj->f2_unk10BA & 0x400) {
            obj->ctrl.pressed = CTRL_RUN;
            obj->ctrl.cur = CTRL_RUN;
        }
#endif
        if (obj->thinkStep[0] == 0) {
            obj->thinkStep[0]++;
            obj->thinkTimer[0] = 10;
            obj->thinkTimer[1] = 180;
        }
        if (obj->thinkTimer[0] != 0) {
            obj->thinkTimer[0]--;
        } else {
            obj->thinkTimer[0] = obj->thinkTimer[1];
            if (obj->thinkStep[1] == 0) {
                obj->thinkStep[1]++;
                Partner_QueueAdLib(obj, 2);
                return 0;
            } else {
                Partner_QueueAdLib(obj, 3);
            }
        }
    }
    return 0;
}

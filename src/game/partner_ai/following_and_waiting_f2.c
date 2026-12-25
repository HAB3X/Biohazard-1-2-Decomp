/* FILE 2 ONLY | game > partner ai > following_and_waiting_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partners offline: two thinking steps File 2 added. One walks the
   partner to a place in the room and has it stand there (fight action 23); the other takes it to the player's side
   when the player is in trouble (goal 10, help the player). The lead player is gPlayers[0].

   Times: the game runs at 30 frames a second; a count written gOptions.halfRate ? A : B uses A. Distances are in
   game units.

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"
#include "game_partner_ai_decls.h"
#include "following_and_waiting_f2_decls.h"
#include "enums/condition.h"

/* Fight action 23: the partner leaves the fight, walks to the nearest place it may stand at (find_nearest_kind7_zone)
   and stands there. You see it run to a spot and wait. Runs every frame while fight step 4 of Partner_RunFightThink
   is on (after func_007E3A20, the 50% roll to leave the fight, said yes). Answers 1 when the action is over.
     part 0: set the aiming time limit (the wait at unk1046, counted down by Partner_StepAimAndUse) to 5 seconds;
             within 80 game units of the place: start the standing action (func_006370E0, assembly not yet in C,
             whose motion shows others motion kind 0x2B) and go to part 2; else walk there (moving step 2) and go to
             part 1;
     part 1: follow the route; within 80 units start the standing action (part 2); a route that ended short starts
             part 0 again; a failed route ends the goal;
     part 2: wait until the standing motion ends.
   It also ends when no place is left, and in parts 0 and 1 when Partner_ShouldEndFightStep says so (stop mask
   0xEF01004: the usual stops, the player's trouble and a new ad-lib, fighting_steps.c top; two of its events, the
   goal's events 0x20 and 0x40, never stop anything).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 run_partner_go_to_place_step(DrawObjFull *o) {
    Vec3 to;
    Vec3 pos;
    f32 dist;

    /* The place, and how far it is. No place: the action is over. Already standing there: wait. */
    pos = *(Vec3 *)o->pos;
    if (find_nearest_kind7_zone(&pos.x) == NULL) {
        o->thinkStep[3] = 0xFF;
    } else {
        if (o->motionKind == 0x2B) {
            return 0;
        }
        dist = flvecCalcDistance(o->pos, &pos.x);
    }
    switch (o->thinkStep[3]) {
    case 0:
        *(u16 *)o->unk1046 = gOptions.halfRate ? 0x96 : 0x12C;
        if (dist <= 80.0f) {
            o->thinkStep[3] = 2;
            func_006370E0(o, 1, 0);
        } else {
            o->thinkStep[3]++;
            to = pos;
            if (set_single_actor_navigation_destination(o, &to.x, o->room) == -1) {
                Partner_SetGoal(o, 0);
                return 0;
            }
            Partner_SetAction(o, 2);
        }
        break;
    case 1:
        o->navResult = advance_single_actor_navigation(o);
        if (o->navResult < 0) {
            Partner_SetAction(o, 0);
            Partner_SetGoal(o, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            o->thinkStep[3]++;
            func_006370E0(o, 1, 0);
        } else if (o->navResult == 1 && o->aiStep == 0) {
            o->thinkStep[3] = 0;
        }
        break;
    case 2:
        if (o->motionKind != 0x2B) {
            o->thinkStep[3] = 0xFF;
        }
        break;
    }
    /* Over: start again at part 0 next time. */
    if (o->thinkStep[3] == 0xFF) {
        o->thinkStep[3] = 0;
        return 1;
    }
    /* Standing at the place: nothing stops it. */
    if (o->thinkStep[3] >= 2) {
        return 0;
    }
    if (Partner_ShouldEndFightStep(o, 0x0EF01004) != 0) {
        o->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Goal 10's thinking step in File 2 (help the player): the partner goes to the player's side and stays there. You
   see it run to you, call an ad-lib (situation 13) and stay beside you. Runs every frame while goal 10 is on.
   Why it came (thinkStep[3], set by Partner_ChooseGoal): 0 the player is dying (status bit 8), 1 the player is
   caught and struggling (motion kind 0x30 with flag 0x1000000), 2 the player is in the held pose of action 1 step
   215 (motion kind 0x25, not named yet), 3 the player is in danger. The goal ends at once when that reason has gone
   or the player is in another room; for reason 3 a partner that is already holding someone up (its own motion kind
   0x16) walks to a place in its room instead (goal 2).
     part 0: a 10-second limit; within reach (80 game units, 100 for reason 2) call the ad-lib, start moving step 7
             (maintain_reference_interaction, with the reason in moveSubStep[3]) and go to part 2; else walk to the
             player (part 1);
     part 1: follow the route; on arrival the same as part 0; a route that ended short starts part 0 again;
     part 2: when the player moves out of reach, start part 0 again.
   It also ends on the 10-second limit, on an event in stop mask 0xFBE (test_single_actor_goal_interruption_mask: the
   urgent stops, a change in the player's or its own health or virus, an enemy coming into view, a change of danger
   band) and when the player leaves the room. Every frame it also stops the partner rolling to help again for 60 to
   90 seconds (f2_unk10D4).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 run_partner_beside_lead_step(DrawObjFull *o) {
    s32 wait;
    DrawObjFull *lead = gPlayers;
    f32 dist = gCharRelations[o->kind][lead->kind].dist;
    f32 near;
    Vec3 to;
    Vec3 pos;

    /* No new roll to help for 60 to 90 seconds. */
    FIELD(o, u16, 0x10D4) = WAIT_FRAMES(0x708, 0xE10);
    /* Has the reason gone? (wait 1: end the goal) */
    wait = 0;
    switch (o->thinkStep[3]) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the reasons are
       listed one by one, so the original's separate test of each is kept. */
    case 0:
    default:
        if (!(lead->status & 8)) {
            wait = 1;
        }
        near = 80.0f;
        break;
    case 1:
        if (lead->motionKind != 0x30 || !(lead->flags & 0x1000000)) {
            wait = 1;
        }
        near = 80.0f;
        break;
    case 2:
        if (lead->motionKind != 0x25) {
            wait = 1;
        }
        near = 100.0f;
        break;
    case 3:
        if (lead->condition != CONDITION_DANGER) {
            wait = 1;
        }
        if (o->motionKind == 0x16) {
            Partner_SetGoal(o, 2);
            return 0;
        }
        near = 80.0f;
        break;
    }
    /* The player is in another room. */
    if (o->room != lead->room) {
        wait = 1;
    }
    if (wait) {
        Partner_SetGoal(o, 0);
        Partner_SetAction(o, 0);
        return 0;
    }
    switch (o->thinkStep[0]) {
    case 0:
        o->thinkTimer[0] = 300;
        if (dist <= near) {
            o->thinkStep[0] = 2;
            Partner_QueueAdLib(o, 0xD);
            Partner_SetAction(o, 7);
            o->moveSubStep[3] = o->thinkStep[3];
        } else {
            o->thinkStep[0]++;
            pos = *(Vec3 *)lead->pos;
            to = pos;
            if (set_single_actor_navigation_destination(o, &to.x, lead->room) == -1) {
                Partner_SetGoal(o, 0);
                return 0;
            }
            Partner_SetAction(o, 2);
        }
        break;
    case 1:
        o->navResult = advance_single_actor_navigation(o);
        if (o->navResult < 0) {
            Partner_SetAction(o, 0);
            Partner_SetGoal(o, 0);
            return 0;
        }
        if (dist <= near) {
            o->thinkStep[0]++;
            Partner_QueueAdLib(o, 0xD);
            Partner_SetAction(o, 7);
            o->moveSubStep[3] = o->thinkStep[3];
        } else if (o->navResult == 1 && o->aiStep == 0) {
            o->thinkStep[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= near)) {
            o->thinkStep[0] = 0;
        }
        break;
    }
    /* The stops (opening above). */
    if (test_single_actor_goal_interruption_mask(o, 0xFBE)) {
        wait = 1;
    }
    if (o->thinkTimer[0] == 0) {
        wait = 1;
    } else {
        o->thinkTimer[0]--;
    }
    if (lead->room != o->room) {
        wait = 1;
    }
    if (wait) {
        Partner_SetAction(o, 0);
        Partner_SetGoal(o, 0);
    }
    return 0;
}

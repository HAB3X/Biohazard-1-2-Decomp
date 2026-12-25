// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > fighting_steps.c */
/* SINGLE.BIN, the computer-controlled partners offline: the tasks a fight plan (fighting_plans.c) is made of, and
   the smaller fight actions those tasks run. You see the partner fire at an enemy, walk up to it, back off to a
   distance, walk to the player or to a doorway, or walk on to a spot while the enemies do not notice it.

   Three levels, each a number that picks a function, all run every frame:
     - the task (thinkStep[1] of the plan: 50, 60, 100, 150, 160, 200, 210, 51 to 53): one run_nested_ function;
       its stage is thinkStep[2]. Stage 0 sets it up: a minimum time before it may stop (holdTimer), a time limit
       (stepLimit) and how long the fight lasts if the partner leaves the player's room (stepFrames).
     - the fight action (a row of jtbl_00839C10, at the bottom; its part is thinkStep[3]):
        0, 4, 5, 7 nothing       1 aim and fire once       2 fire 1 to 3 times        3 fire 3 times
        6 keep firing until the task stops it               8, 11 walk to the enemy's far distance
        9 walk to its near distance   10 walk to its middle distance   12 walk to a doorway into another room
       13 walk up to the enemy nearest the player and fire once   14 fire once   15 walk up and fire once
       16 walk to the player     17, 18 the middle distance on the far side of the enemy   19 the far distance there
       20 walk up and fire 1 to 3 times   21 walk up until in reach   22 aim, wait for reach, fire 1 to 3 times
       23 (File 2 only) run_partner_go_to_place_step
       A weapon with flag 8 (one Partner_StepFireWeapon keeps the button held for) fires five times as many shots.
       The near, middle and far distances are the enemy class's three danger distances (D_00838D60, in hundreds of
       game units).
     - the moving step those actions start (moving step 3, Partner_RunMoveReason, on a row of jtbl_00839CA0 in
       aiming_and_keeping_distance.c): 3 stand still, 4 aim, fire, stand, 5 walk up until in reach, 6 walk up, then
       aim, fire, stand, 7 aim and wait for reach (3 seconds at most), then fire, stand.
   Moving about uses its own rows (jtbl_00839C70): rows 1 to 3 walk on to the spot already set.

   When a task stops: Partner_ShouldEndFightStep, with the mask named in the task's opening, once Partner_IsReadyToAct
   lets it. "The usual ones" are in every mask: the partner is down, the player offers it an item, its status bit
   0x200 (File 2 0x400), timer unk108A running, and the time limit. Every mask but task 100's also has "the player's
   trouble" (the player goes into danger, bleeds, is dying or gets status bit 0x200) and a new ad-lib from the player.
   Each opening lists the extra stops.

   Times: the code halves each time at gOptions.halfRate, and the game runs that way, at 30 frames a second, so
   0x12C frames (0x258 at 60 a second) is 10 seconds. Distances are in game units.

   Words used below:
     - the player "held by an enemy": the player's action 5, the grabs and bites (held_by_... files);
     - a task's stop mask: the hex number in its name, made of yes-or-no bits, one per stop event
       (Partner_ShouldEndFightStep in fighting_plans.c lists every bit); each opening lists its events in words;
     - the enemy "hurt" or "knocked down": its set's marks 0x10 (its hurt action puts it on) and 2 (a hit put it
       on when the enemy's knock-down count reached its limit); "dies": its mark 1;
     - a "rapid-fire weapon": weapon flag 8, a weapon that fires while the button is held, so each shot counts
       five times; a "gun that takes rounds": weapon flag 0x10, whose item count is the rounds left;
     - a "moving row": the row of the fight's moving step (moving step 3) the action starts: 3 stand still, 4 aim,
       fire, stand, 5 walk up until in reach, 6 walk up, aim, fire, stand, 7 aim and wait for reach, fire, stand.
       A moving step that has ended sets the partner's moving step back to 0 (none).

   File 1's Partner_FightStepKind2 is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
   itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/game/em/em07_ai.c.
   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "game_partner_ai_decls.h"

s32 single_policy_optional_gate_always_false(DrawObjFull *obj, s32 k);
s32 dispatch_alt_task_with_status(DrawObjFull *obj, s32 k);

#ifdef VERSION_F2   /* File 2 keeps a thing's def 0x18 higher (thing.h gives File 1's layout) */
#define ACTOR_DEF(t) (*(u16 *)((u8 *)(t) + 0xBD2))
#else
#define ACTOR_DEF(t) ((t)->def)
#endif

/* Fight task 100, the one every plan runs while the player is held by an enemy. You see the partner turn on the
   enemy nearest the player, walk up to it and fire. Runs every frame while a plan is on task 100; answers 1 when the
   task is over. Set-up: no minimum time, a 10-second limit. Stage 1 runs fight action 13 (fire once at the enemy
   nearest the player, five times with a rapid-fire weapon). When a stop event comes, stage 2 lets the action stop
   aiming and stand before the task ends.
   Stops (mask 0xFEEE004): the usual ones (file top) but not the player's trouble or a new ad-lib; also when the item
   in hand changes, is used up or is gone, when the enemy dies, is hurt or is knocked down, and when the player is
   no longer held.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond13_0feee004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = 0; /* may stop at once */
        obj->stepLimit = gOptions.halfRate ? 0x12C : 0x258; /* gives up after 10 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 13, fire at the enemy nearest the player */
        if (dispatch_single_policy_condition_by_id(obj, 0xD)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && Partner_ShouldEndFightStep(obj, 0xFEEE004)) {
            obj->thinkStep[2]++;
            obj->thinkStep[3] = 100; /* stage 2: the action stops aiming first */
        }
        break;
    case 2: /* stage 2: the same action, now stopping to stand */
        if (dispatch_single_policy_condition_by_id(obj, 0xD)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight task 60: aim and wait for the enemy to come into reach, then fire. Every plan may pick it by chance
   (select_policy_task_random, weapons.c) when the item in hand is not a used-up one: the hands are empty or the
   item still has a count, such as a loaded gun. Runs every frame while a plan is on task 60; answers 1 when the
   task is over. Set-up: at least 2 seconds, at most 15. It runs fight action 22: aim, press the use button until the
   enemy is in reach (3 seconds at most), then fire 1 to 3 times.
   Stops (mask 0xEFBD004): the usual ones and the player's trouble (file top); also when the item in hand is used up
   or gone, when the partner bleeds, and when the enemy dies or is knocked down.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond22_0efbd004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x3C : 0x78; /* may not stop for 2 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x1C2 : 0x384; /* gives up after 15 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 22, aim, wait for reach, fire 1 to 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 0x16)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && !single_policy_optional_gate_always_false(obj, 2)
                && Partner_ShouldEndFightStep(obj, 0xEFBD004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight tasks 150, 160, 200 and 210 of the class 0 plans: move about. You see the partner walk on to the spot it
   was heading for. Runs every frame while one of those tasks is on; answers 1 when it is over. Set-up: at least 3
   seconds, at most 10; with a 70% chance it puts on the "unnoticed" mark (0x10 in aiFlags, the partner's fight
   marks), so enemies do not notice it on the way (see dispatch_alt_task_with_status). Then it runs move-about row 2
   (the move-about table's rows 1 to 3 all walk on to the spot already chosen).
   Stops (mask 0xEF01004): the usual ones and the player's trouble (file top).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_alt_task2_random(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x12C : 0x258; /* gives up after 10 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* 70%: enemies do not notice it while it moves about */
        obj->aiFlags |= (random_number(1) & 0xFFFF) % 100 < 70 ? 0x10 : 0;
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: move about (row 2) */
        if (dispatch_alt_task_with_status(obj, 2)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && Partner_ShouldEndFightStep(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight tasks 200 and 210 of every plan but class 0's: move about. The same as run_nested_alt_task2_random,
   but it names move-about row 1 (the move-about table's rows 1 to 3 all walk on to the spot already chosen, so the
   partner does the same). Stops (mask 0xEF01004): the usual ones and the player's trouble (file top). Runs every
   frame while one of those tasks is on; answers 1 when it is over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_alt_task1_random(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x12C : 0x258; /* gives up after 10 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* 70%: enemies do not notice it while it moves about */
        obj->aiFlags |= (random_number(1) & 0xFFFF) % 100 < 70 ? 0x10 : 0;
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: move about (row 1) */
        if (dispatch_alt_task_with_status(obj, 1)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && Partner_ShouldEndFightStep(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Always answers 0, so the tasks' "and not this" test before stopping never holds them back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_policy_optional_gate_always_false(DrawObjFull *obj, s32 k) {
    return 0;
}

/* Runs fight action k (row k of the fight-action table jtbl_00839C10 at the bottom; the actions are listed at the
   file top) for one frame. Answers 1 when the action has finished. Called by every task here, every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 dispatch_single_policy_condition_by_id(DrawObjFull *obj, s32 k) {
    return jtbl_00839C10[k](obj, k);
}

/* Runs move-about row k (the move-about table jtbl_00839C70: rows 1 to 3 walk on to the spot already chosen; the
   others finish at once) for one frame. Answers 1 when the row has finished. When the task put on the "unnoticed"
   mark (0x10 in aiFlags) it first puts the "unnoticed" status mark on the partner (status bit 0x2000000; File 1's
   Npc_MayInteractWith lets no enemy notice a character with it). Called every frame by the move-about tasks.
   Name: worked out from what it does.
   How the games differ: File 2 sets status bit 0x8000 instead.
   Games: Both games.
   Versions: Japanese. */
s32 dispatch_alt_task_with_status(DrawObjFull *obj, s32 k) {
    if (obj->aiFlags & 0x10) {
#ifdef VERSION_F2
        obj->status |= 0x8000;
#else
        obj->status |= 0x2000000;
#endif
    }
    return jtbl_00839C70[k](obj, k);
}

/* Starts the fight's moving step (moving step 3, Partner_RunMoveReason) on its row v (file top). It first takes
   off the "moving step ended" mark (4 in aiFlags), because that step puts it on again when it ends and the
   actions wait for it. Always answers 0 (nothing to report). The fight actions call it when they start a move.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 start_single_actor_action_three_behavior(DrawObjFull *obj, s32 v) {
    obj->aiFlags &= ~4;
    obj->moveEntry = v;
    Partner_SetAction(obj, 3);
    return 0;
}

/* Fight task 50 of the class 0 plans: fire once. Runs every frame while a class 0 plan is on task 50; answers 1
   when the task is over. Set-up: when the enemy is out of the weapon's reach, the plan switches to task 200 (move
   about, moving reason 2) instead. Otherwise at least 2 seconds, at most 10, and stage 1 runs fight action 1 (aim
   and fire once, five times with a rapid-fire weapon).
   Stops (mask 0xEF01004): the usual ones and the player's trouble (file top).
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond1_0ef01004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        /* the enemy is out of the weapon's reach: switch the plan to task 200 (move about) */
        if (!single_target_within_descriptor_reach(obj)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            break;
        }
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x3C : 0x78; /* may not stop for 2 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x12C : 0x258; /* gives up after 10 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 1, aim and fire once */
        if (dispatch_single_policy_condition_by_id(obj, 1)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && !single_policy_optional_gate_always_false(obj, 2)
                && Partner_ShouldEndFightStep(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight task 160 of the class 1, 2 and 3 plans: fire a few times. Runs every frame while one of those plans is on
   task 160; answers 1 when the task is over. Set-up: out of reach, the plan switches to task 200 (move about,
   moving reason 2); otherwise at least 3 seconds, at most 30. Stage 1 runs fight action 2 (aim and fire 1 to 3 times).
   Stops (mask 0xEF3D004): the usual ones and the player's trouble (file top); also when the item in hand is used up
   or gone, when the partner bleeds, and when the enemy dies.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond2_0ef3d004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        /* the enemy is out of the weapon's reach: switch the plan to task 200 (move about) */
        if (!single_target_within_descriptor_reach(obj)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            break;
        }
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 2, aim and fire 1 to 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 2)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && !single_policy_optional_gate_always_false(obj, 2)
                && Partner_ShouldEndFightStep(obj, 0xEF3D004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight task 50 of plan run_policy_cat1_bucket0: keep firing. Runs every frame while that plan is on task 50;
   answers 1 when the task is over. Set-up: out of reach, the plan switches to task 200 (move about, moving reason
   2); otherwise at least 3 seconds, at most 30. Stage 1 runs fight action 6, which keeps firing at the enemy until a
   stop event comes; stage 2 then lets the action stop aiming and stand before the task ends.
   Stops (mask 0xEFBD004): the usual ones and the player's trouble (file top); also when the item in hand is used up
   or gone, when the partner bleeds, and when the enemy dies or is knocked down.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond6_0efbd004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        /* the enemy is out of the weapon's reach: switch the plan to task 200 (move about) */
        if (!single_target_within_descriptor_reach(obj)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            break;
        }
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 6, keep firing at the enemy */
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && Partner_ShouldEndFightStep(obj, 0xEFBD004)) {
            obj->thinkStep[2]++;
            obj->thinkStep[3] = 100; /* stage 2: the action stops aiming first */
        }
        break;
    case 2: /* stage 2: the same action, now stopping to stand */
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight task 150 of the class 1, 2 and 3 plans. The same as run_nested_cond6_0efbd004 (keep firing until a stop
   event, then stop aiming and stand) with stop mask 0xEF3D004: the usual ones and the player's trouble (file top); also
   when the item in hand is used up or gone, when the partner bleeds, and when the enemy dies.
   Runs every frame while one of those plans is on task 150; answers 1 when the task is over.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond6_0ef3d004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        /* the enemy is out of the weapon's reach: switch the plan to task 200 (move about) */
        if (!single_target_within_descriptor_reach(obj)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            break;
        }
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 6, keep firing at the enemy */
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && Partner_ShouldEndFightStep(obj, 0xEF3D004)) {
            obj->thinkStep[2]++;
            obj->thinkStep[3] = 100; /* stage 2: the action stops aiming first */
        }
        break;
    case 2: /* stage 2: the same action, now stopping to stand */
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight task 50 or 51 of plans run_policy_cat1_bucket1, _cat1_random and _cat2_bucket1. The same as
   run_nested_cond6_0efbd004 (keep firing until a stop event, then stop aiming and stand) with stop mask 0xEFFF004: the
   usual ones and the player's trouble (file top); also when the item in hand changes, is used up or is gone, when the
   partner bleeds, and when the enemy dies, is hurt or is knocked down.
   Runs every frame while one of those plans is on that task; answers 1 when the task is over.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond6_0efff004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        /* the enemy is out of the weapon's reach: switch the plan to task 200 (move about) */
        if (!single_target_within_descriptor_reach(obj)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            break;
        }
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 6, keep firing at the enemy */
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && Partner_ShouldEndFightStep(obj, 0xEFFF004)) {
            obj->thinkStep[2]++;
            obj->thinkStep[3] = 100; /* stage 2: the action stops aiming first */
        }
        break;
    case 2: /* stage 2: the same action, now stopping to stand */
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight task 52 of plan run_policy_cat1_random: back off to the middle distance. You see the partner walk to a
   spot at the enemy's middle danger distance, on its own side. Runs every frame while that plan is on task 52;
   answers 1 when the task is over. Set-up: at least 3 seconds, at most 30. Stage 1 runs fight action 10.
   Stops (mask 0xEF31004): the usual ones and the player's trouble (file top); also when the partner bleeds and when
   the enemy dies.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond10_0ef31004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* no break: runs on into the next case in the same frame */
    case 1: /* stage 1: action 10, walk to the middle distance */
        if (dispatch_single_policy_condition_by_id(obj, 0xa)) {
            return 1;
        }
        /* stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened */
        if (Partner_IsReadyToAct(obj, 0) && !single_policy_optional_gate_always_false(obj, 2)
                && Partner_ShouldEndFightStep(obj, 0xEF31004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Fight task 51 of plan run_policy_cat5_bucket2. The same as run_nested_cond10_0ef31004 (walk to the
   middle-distance spot, the same stop mask), written another way: the set-up takes a frame of its own, and the stop
   test runs after the stage. Runs every frame while that plan is on task 51; answers 1 when the task is over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond10_0ef31004_alt(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        break;
    case 1: /* stage 1: action 10, walk to the middle distance */
        if (dispatch_single_policy_condition_by_id(obj, 0xa)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight task 52 of plan run_policy_cat5_bucket2: walk up to the enemy until it is in the weapon's reach (fight
   action 21). Runs every frame while that plan is on task 52; answers 1 when the task is over. Set-up (a frame of its
   own): at least 3 seconds, at most 30.
   Stops (mask 0xEF0D004): the usual ones and the player's trouble (file top); also when the item in hand is used up
   or gone.
   Name: worked out from what it does (the hex number is its stop mask).
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond21_0ef0d004(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        break;
    case 1: /* stage 1: action 21, walk up until in reach */
        if (dispatch_single_policy_condition_by_id(obj, 0x15)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEF0D004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight task 53 of plan run_policy_cat5_bucket2. The very same code as run_nested_cond10_0ef31004_alt (walk to
   the middle-distance spot). Runs every frame while that plan is on task 53; answers 1 when the task is over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_cond10_0ef31004_alt2(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        break;
    case 1: /* stage 1: action 10, walk to the middle distance */
        if (dispatch_single_policy_condition_by_id(obj, 0xa)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight tasks 50, 150 and 160 of plan run_policy_cat5_bucket2: fire. Runs every frame while that plan is on one
   of them; answers 1 when the task is over. Set-up (a frame of its own): at least 3 seconds, at most 30; with a
   gun that takes rounds (weapon flag 0x10) stage 1 fires 3 times (fight action 3), with any other stage 2 fires
   once (action 1).
   Stops (mask 0xEF0D004): the usual ones and the player's trouble (file top); also when the item in hand is used up
   or gone.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_desc_cond3_1(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        if (gWeapons[(u16)obj->weaponKind].flags & 0x10) {
            obj->thinkStep[2] = 1;
        } else {
            obj->thinkStep[2] = 2;
        }
        break;
    case 1: /* stage 1: action 3, aim and fire 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 3)) {
            return 1;
        }
        break;
    case 2: /* stage 2: action 1, aim and fire once */
        if (dispatch_single_policy_condition_by_id(obj, 1)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEF0D004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight task 50 of plan run_policy_cat3_bucket0. Runs every frame while that plan is on task 50; answers 1 when
   the task is over. Set-up (a frame of its own): at least 3 seconds, at most 30. Then, when the partner's goal before
   the fight was 3 or 4 (stay beside the player, go to the player's place): 50% stage 1, walk to the player (fight
   action 16); 40% stage 2, move about (move-about row 2); 10% the plan switches to task 160. After any other goal:
   stage 3, walk to a doorway (action 12), and the fight carries on for 3 seconds if the partner leaves the player's
   room.
   Stops (mask 0xEF31004): the usual ones and the player's trouble (file top); also when the partner bleeds and when
   the enemy dies.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_random_cond12_16(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* Its goal before the fight picks the stage. */
        switch (obj->prevGoal) {
        case 3: /* it stayed beside the player */
        case 4: /* it went to the player's place */
            if ((random_number(1) & 0xFFFF) % 100 < 50) {
                obj->thinkStep[2] = 1;
            } else if ((random_number(1) & 0xFFFF) % 100 < 80) {
                obj->thinkStep[2] = 2;
            } else {
                /* the last 10%: the plan switches to task 160 (moving reason 4) */
                obj->moveReason = 4;
                obj->thinkStep[1] = 0xA0;
                obj->thinkStep[2] = 0;
            }
            break;
        default: /* any other goal: walk to a doorway */
            obj->thinkStep[2] = 3;
            obj->stepFrames = gOptions.halfRate ? 0x5A : 0xB4; /* the fight lasts 3 s more outside the player's room */
            break;
        }
        break;
    case 1: /* stage 1: action 16, walk to the player */
        if (dispatch_single_policy_condition_by_id(obj, 0x10)) {
            return 1;
        }
        break;
    case 2: /* stage 2: move about (row 2) */
        if (dispatch_alt_task_with_status(obj, 2)) {
            return 1;
        }
        break;
    case 3: /* stage 3: action 12, walk to a doorway */
        if (dispatch_single_policy_condition_by_id(obj, 0xC)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight tasks 50, 150 and 160 of plans run_policy_cat5_bucket0 and _bucket1: fire, or keep a distance. Runs
   every frame while one of those plans is on such a task; answers 1 when the task is over. Set-up (a frame of its
   own): at least 3 seconds, at most 15; then it picks by where the enemy is and whether it faces the partner:
     in reach, and the enemy faces away or was far off (danger band 2 or more): stage 1, fire 1 to 3 times (action 2);
     in reach otherwise: stage 2, walk to the enemy's middle distance (action 10);
     out of reach, and the enemy faces away or was far off: stage 3, walk up and fire 1 to 3 times (action 20);
     out of reach otherwise: stage 4, walk to the enemy's far distance (action 11).
   Stops (mask 0xEF3D06C): the usual ones and the player's trouble (file top); also when the partner goes into
   danger, is dying or bleeds, when the item in hand is used up or gone, and when the enemy dies.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_target_relation_conds(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x1C2 : 0x384; /* gives up after 15 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* Pick the stage: is the enemy in the weapon's reach, does it face the partner, and was it far off when
           the fight began (danger band unk104C[4]: 0 near, 1 middle, 2 far)? */
        if (single_target_within_descriptor_reach(obj)) {
            if (!Char_IsInFrontOf(obj->watched, obj, 1)) {
                obj->thinkStep[2] = 1;
            } else if (obj->unk104C[4] >= 2) {
                obj->thinkStep[2] = 1;
            } else {
                obj->thinkStep[2] = 2;
            }
        } else if (!Char_IsInFrontOf(obj->watched, obj, 1)) {
            obj->thinkStep[2] = 3;
        } else if (obj->unk104C[4] >= 2) {
            obj->thinkStep[2] = 3;
        } else {
            obj->thinkStep[2] = 4;
        }
        break;
    case 1: /* stage 1: action 2, aim and fire 1 to 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 2)) {
            return 1;
        }
        break;
    case 2: /* stage 2: action 10, walk to the middle distance */
        if (dispatch_single_policy_condition_by_id(obj, 10)) {
            return 1;
        }
        break;
    case 3: /* stage 3: action 20, walk up and fire 1 to 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 0x14)) {
            return 1;
        }
        break;
    case 4: /* stage 4: action 11, walk to the far distance */
        if (dispatch_single_policy_condition_by_id(obj, 11)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEF3D06C)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight tasks 50, 150 and 160 of plans run_policy_cat6_bucket0 and _bucket2. Runs every frame while one of those
   plans is on such a task; answers 1 when the task is over. Set-up (a frame of its own): at least 3 seconds, at most
   30; then it picks by the weapon and the danger band the fight started with (kept in unk104C[4]: 0 near, 1 middle, 2
   far):
     a gun that takes rounds (weapon flag 0x10): near, stage 1, walk to the near distance (action 9); otherwise 90%
     stage 2, walk up and fire
     1 to 3 times (action 20), 10% stage 3, walk to the middle distance (action 10);
     any other weapon: stage 4 (walk up and fire 1 to 3 times, action 20, then on to stage 3), except: middle, 30%
     stage 3; far, 30% stage 5, stand for 3 seconds and end.
   Stops (mask 0xEFFDF04): the usual ones and the player's trouble (file top); also when the item in hand is used up
   or gone, when the partner bleeds, and when the enemy dies, is hurt or is knocked down.
   Name: worked out from what it does.
   How it differs from run_nested_desc_random_tasks_alt: other chances, and stage 4 fires 1 to 3 times, not once.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_desc_random_tasks(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* Pick the stage by the weapon (flag 0x10) and the danger band the fight began with (kept in unk104C[4]: 0
           near,
           1 middle, 2 far). */
        if (gWeapons[(u16)obj->weaponKind].flags & 0x10) {
            if (obj->unk104C[4] == 0) {
                obj->thinkStep[2] = 1;
            } else if ((random_number(1) & 0xFFFF) % 100 < 90) {
                obj->thinkStep[2] = 2;
            } else {
                obj->thinkStep[2] = 3;
            }
        } else {
            switch (obj->unk104C[4]) {
            case 0: /* near */
                obj->thinkStep[2] = 4;
                break;
            case 1: /* middle */
                if ((random_number(1) & 0xFFFF) % 100 < 30) {
                    obj->thinkStep[2] = 3;
                } else {
                    obj->thinkStep[2] = 4;
                }
                break;
            case 2: /* far */
            default:
                if ((random_number(1) & 0xFFFF) % 100 < 30) {
                    obj->thinkStep[2] = 5;
                    obj->countdown = gOptions.halfRate ? 0x5A : 0xB4; /* 3 seconds */
                } else {
                    obj->thinkStep[2] = 4;
                }
                break;
            }
        }
        break;
    case 1: /* stage 1: action 9, walk to the near distance */
        if (dispatch_single_policy_condition_by_id(obj, 9)) {
            return 1;
        }
        break;
    case 2: /* stage 2: action 20, walk up and fire 1 to 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 0x14)) {
            return 1;
        }
        break;
    case 3: /* stage 3: action 10, walk to the middle distance */
        if (dispatch_single_policy_condition_by_id(obj, 10)) {
            return 1;
        }
        break;
    case 4: /* stage 4: action 20, walk up and fire 1 to 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 20)) {
            obj->thinkStep[2] = 3; /* then on to stage 3 */
        }
        break;
    case 5: /* stage 5: stand for 3 seconds, then the task is over */
        if (obj->countdown != 0) {
            obj->countdown--;
            break;
        }
        return 1;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEFFDF04)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight tasks 50, 150 and 160 of plan run_policy_cat6_bucket1. The same as run_nested_desc_random_tasks with
   other chances (70% and 30% with a gun that takes rounds; 50% at middle and far with any other), and its stage 4 walks
   up and fires once (fight action 15) before stage 3. Runs every frame while that plan is on such a task; answers 1
   when the task is over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_nested_desc_random_tasks_alt(DrawObjFull *obj) {
    switch (obj->thinkStep[2]) {
    case 0: /* first frame: set the task up */
        obj->thinkStep[2]++;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4; /* may not stop for 3 seconds */
        obj->stepLimit = gOptions.halfRate ? 0x384 : 0x708; /* gives up after 30 seconds */
        obj->stepFrames = 0; /* the fight ends if it leaves the player's room */
        /* Pick the stage by the weapon (flag 0x10) and the danger band the fight began with (kept in unk104C[4]: 0
           near,
           1 middle, 2 far). */
        if (gWeapons[(u16)obj->weaponKind].flags & 0x10) {
            if (obj->unk104C[4] == 0) {
                obj->thinkStep[2] = 1;
            } else if ((random_number(1) & 0xFFFF) % 100 < 70) {
                obj->thinkStep[2] = 2;
            } else {
                obj->thinkStep[2] = 3;
            }
        } else {
            switch (obj->unk104C[4]) {
            case 0: /* near */
                obj->thinkStep[2] = 4;
                break;
            case 1: /* middle */
                if ((random_number(1) & 0xFFFF) % 100 < 50) {
                    obj->thinkStep[2] = 3;
                } else {
                    obj->thinkStep[2] = 4;
                }
                break;
            case 2: /* far */
            default:
                if ((random_number(1) & 0xFFFF) % 100 < 50) {
                    obj->thinkStep[2] = 5;
                    obj->countdown = gOptions.halfRate ? 0x5A : 0xB4; /* 3 seconds */
                } else {
                    obj->thinkStep[2] = 4;
                }
                break;
            }
        }
        break;
    case 1: /* stage 1: action 9, walk to the near distance */
        if (dispatch_single_policy_condition_by_id(obj, 9)) {
            return 1;
        }
        break;
    case 2: /* stage 2: action 20, walk up and fire 1 to 3 times */
        if (dispatch_single_policy_condition_by_id(obj, 0x14)) {
            return 1;
        }
        break;
    case 3: /* stage 3: action 10, walk to the middle distance */
        if (dispatch_single_policy_condition_by_id(obj, 10)) {
            return 1;
        }
        break;
    case 4: /* stage 4: action 15, walk up and fire once */
        if (dispatch_single_policy_condition_by_id(obj, 15)) {
            obj->thinkStep[2] = 3; /* then on to stage 3 */
        }
        break;
    case 5: /* stage 5: stand for 3 seconds, then the task is over */
        if (obj->countdown != 0) {
            obj->countdown--;
            break;
        }
        return 1;
    default:
        return 1;
    }
    /* Once set up: stop when the partner may (Partner_IsReadyToAct) and a stop event in the mask happened. */
    if (obj->thinkStep[2] > 0) {
        if (Partner_IsReadyToAct(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (Partner_ShouldEndFightStep(obj, 0xEFFDF04)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Fight actions 0, 4, 5 and 7: nothing to do; answers 1 (finished) at once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_task_step_immediate_complete(void) {
    return 1;
}

/* Fight action 1: aim and fire once, five times with a rapid-fire weapon (weapon flag 8: Partner_StepFireWeapon
   holds the button down for it). It starts moving row 4 (aim, fire, stand) and answers 1 when that moving step has
   ended (the moving step back
   to 0, none). Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_action4_1_or_5_units(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = (gWeapons[(u16)obj->weaponKind].flags & 8) ? 5 : 1; /* shots: 5 with flag 8, else 1 */
        start_single_actor_action_three_behavior(obj, 4); /* moving row 4: aim, fire, stand */
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 2: aim and fire 1 to 3 times (five times as many with a rapid-fire weapon), through moving row 4
   (aim, fire, stand). Answers 1 when that move has ended. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_action4_random_units(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = (random_number(1) & 0xFFFF) % 3 + 1; /* 1 to 3 shots */
        if (gWeapons[(u16)obj->weaponKind].flags & 8) {
            obj->countdown *= 5; /* five times as many */
        }
        start_single_actor_action_three_behavior(obj, 4); /* moving row 4: aim, fire, stand */
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 3: aim and fire 3 times (15 with a rapid-fire weapon), through moving row 4 (aim, fire, stand).
   Answers 1 when that move has ended. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_action4_3_or_15_units(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = 3;
        if (gWeapons[(u16)obj->weaponKind].flags & 8) {
            obj->countdown *= 5; /* five times as many */
        }
        start_single_actor_action_three_behavior(obj, 4); /* moving row 4: aim, fire, stand */
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 6: keep firing at the watched enemy (moving row 4 with 256 shots; 20 at a Thanatos, enemy kind
   0x2B, whose definition number, def, is 0), so in practice until the task stops it. When the task's stage 2 sends
   it to its stopping part (part 100), it stands still (moving row 3), then finishes when that move ends. Answers 1
   when finished.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_action4_target_units(DrawObjFull *obj) {
    Thing *t = (Thing *)obj->watched;

    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        /* 20 shots at a Thanatos (kind 0x2B) whose definition number is 0, else 256 (in practice: until the task
           stops it) */
        if (t->kind == 0x2B && ACTOR_DEF(t) == 0) {
            obj->countdown = 0x14;
        } else {
            obj->countdown = 0x100;
        }
        start_single_actor_action_three_behavior(obj, 4); /* moving row 4: aim, fire, stand */
        break;
    case 2: /* firing: wait */
        break;
    case 100: /* part 100 (the task's stage 2): stand still */
        obj->thinkStep[3]++;
        start_single_actor_action_three_behavior(obj, 3); /* moving row 3: stand still */
        break;
    case 101: /* then wait for that to end */
        if (obj->aiFlags & 4) { /* the moving step has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 8: walk to a spot at the enemy's far danger distance, on the partner's side (the spot finder
   send_partner_near_enemy picks it). The same as eft01_set with kind 2. When no spot is found, the plan switches to
   task 200 (move about, moving reason 2). Answers 1 when the walk has ended. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_task_step_route_request_kind_two(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        obj->moveReason = 3;
        /* no spot found: switch the plan to task 200 (move about) */
        if (send_partner_near_enemy(obj, 2)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            obj->thinkStep[2] = 0;
            obj->thinkStep[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (Partner_StepWalk(obj, 0)) { /* the walk has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[3] = 0xFF;
        break;
    }
    /* finished: answer 1 */
    if (obj->thinkStep[3] == 0xFF) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* eft01_set: eft stands for effect.
   Walks the partner to the spot the spot finder (send_partner_near_enemy) picks for `kind`: kinds 0 to 2 at the enemy's
   near,
   middle or far danger distance on the partner's side, 4 to 6 the same on the far side of the enemy, 3 to the player.
   Used by the fight actions 9, 10, 11, 17, 18 and 19. When no spot is found, the plan switches to task 200 (move
   about) and it answers 0; otherwise it answers 1 once Partner_StepWalk says the walk has ended (it arrived, there is
   no way on, or the way leads through a doorway).
   Name: from Monster Hunter's decomp (mh1-xbox, its function at 0x00102B00), where code with the very same bytes
   has this name; in this game the code walks the partner, so the name does not describe what it does here.
   Games: Both games.
   Versions: Japanese. */
s32 eft01_set(DrawObjFull *obj, s32 kind) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        obj->moveReason = 3;
        /* no spot found: switch the plan to task 200 (move about) */
        if (send_partner_near_enemy(obj, kind)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            obj->thinkStep[2] = 0;
            obj->thinkStep[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (Partner_StepWalk(obj, 0)) { /* the walk has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[3] = 0xFF;
        break;
    }
    /* finished: answer 1 */
    if (obj->thinkStep[3] == 0xFF) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 9: walk to the enemy's near danger distance (eft01_set kind 0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_task_step_route_kind_zero_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 0);
}

/* Fight action 10: walk to the enemy's middle danger distance (eft01_set kind 1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_task_step_route_kind_one_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 1);
}

/* Fight action 11: walk to the enemy's far danger distance (eft01_set kind 2; action 8 does the same).
   Name: worked out from what it does; File 1's copy is from Monster Hunter's decomp (credit at the file top), which
   calls it em07_local_init.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0058F500 (the borrowed function's place in Monster Hunter's program)
s32 Partner_FightStepKind2(DrawObjFull *obj) {
    return eft01_set(obj, 2);
}

/* Fight action 12: walk to a doorway into another room (Partner_StartWalkToLink). Answers 1 when there is no
   way there, or when Partner_StepWalk says the walk has ended. Name: worked out from what it does (the number 823040 is
   left over from an earlier label: no function in either game sits at that address).
   Games: Both games.
   Versions: Japanese. */
s32 single_task_step_request_823040_and_wait(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        obj->moveReason = 3;
        if (Partner_StartWalkToLink(obj, 1)) {
            obj->thinkStep[3] = 0xFF;
        }
        break;
    case 1:
        if (Partner_StepWalk(obj, 1)) { /* the walk has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[3] = 0xFF;
        break;
    }
    /* finished: answer 1 */
    if (obj->thinkStep[3] == 0xFF) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 13: turn on the enemy nearest the player, walk up to it, aim and fire once (five times with a
   rapid-fire weapon), through moving row 6. With no enemy near the player it finishes at once. When the task's
   stage 2 sends it to its stopping part (part 100), it stands still (moving row 3), then finishes when that ends.
   Answers 1 when finished.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_reference_target_action6(DrawObjFull *obj) {
    u8 n;

    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        /* the enemy nearest the player (0xFF: none, finished) becomes the one it watches */
        n = gEnemiesNearPlayer[gPlayers[0].kind][0];
        if (n == 0xFF) {
            obj->thinkStep[3] = 0xFF;
            break;
        }
#ifdef VERSION_F2   /* File 2's things are 0xDB0 bytes (thing.h gives File 1's) */
        obj->watched = (DrawObjFull *)((u8 *)gEnemyPool + n * 0xDB0);
#else
        obj->watched = (DrawObjFull *)&gEnemyPool[n];
#endif
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = (gWeapons[(u16)obj->weaponKind].flags & 8) ? 5 : 1; /* shots: 5 with flag 8, else 1 */
        start_single_actor_action_three_behavior(obj, 6); /* moving row 6: walk up, aim, fire, stand */
        break;
    case 2: /* firing: wait */
        break;
    case 100: /* part 100 (the task's stage 2): stand still */
        obj->thinkStep[3]++;
        start_single_actor_action_three_behavior(obj, 3); /* moving row 3: stand still */
        break;
    case 101: /* then wait for that to end */
        if (obj->aiFlags & 4) { /* the moving step has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 14: aim and fire once, five times with a rapid-fire weapon, through moving row 4 (aim, fire,
   stand); the partner does the same as in action 1. Answers 1 when that move has ended.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_action4_1_or_5_units_alt(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = 1;
        if (gWeapons[(u16)obj->weaponKind].flags & 8) {
            obj->countdown *= 5; /* five times as many */
        }
        start_single_actor_action_three_behavior(obj, 4); /* moving row 4: aim, fire, stand */
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 15: walk up to the enemy already watched, aim and fire once (five times with a rapid-fire weapon),
   through moving row 6; it finishes at once when that enemy is gone. When the task's stage 2 sends it to its
   stopping part (part 100), it stands still, then finishes. Answers 1 when finished.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_active_target_action6(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;

    switch (obj->thinkStep[3]) {
    case 0:
        if (!t->active) { /* the enemy is gone: finished */
            obj->thinkStep[3] = 0xFF;
            break;
        }
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = (gWeapons[(u16)obj->weaponKind].flags & 8) ? 5 : 1; /* shots: 5 with flag 8, else 1 */
        start_single_actor_action_three_behavior(obj, 6); /* moving row 6: walk up, aim, fire, stand */
        break;
    case 2: /* firing: wait */
        break;
    case 100: /* part 100 (the task's stage 2): stand still */
        obj->thinkStep[3]++;
        start_single_actor_action_three_behavior(obj, 3); /* moving row 3: stand still */
        break;
    case 101: /* then wait for that to end */
        if (obj->aiFlags & 4) { /* the moving step has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 16: walk to the player (the spot finder send_partner_near_enemy, kind 3). When the partner is not in the
   player's
   room, or no way is found, the plan switches to task 200 (move about). Answers 1 when the walk has ended.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_route_request_kind3(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        obj->moveReason = 3;
        /* no spot found: switch the plan to task 200 (move about) */
        if (send_partner_near_enemy(obj, 3)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 200;
            obj->thinkStep[2] = 0;
            obj->thinkStep[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (Partner_StepWalk(obj, 0)) { /* the walk has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[3] = 0xFF;
        break;
    }
    /* finished: answer 1 */
    if (obj->thinkStep[3] == 0xFF) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 17: walk to the enemy's middle danger distance, on the far side of the enemy (eft01_set kind 5).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_route_kind5_thunk_a(DrawObjFull *obj) {
    return eft01_set(obj, 5);
}

/* Fight action 18: the same as action 17 (eft01_set kind 5). Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_route_kind5_thunk_b(DrawObjFull *obj) {
    return eft01_set(obj, 5);
}

/* Fight action 19: walk to the enemy's far danger distance, on the far side of the enemy (eft01_set kind 6).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_task_step_route_kind_six_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 6);
}

/* Fight action 20: walk up to the watched enemy, aim and fire 1 to 3 times (five times as many with a rapid-fire
   weapon), through moving row 6 (walk up, aim, fire, stand). Finishes at once when the enemy is gone. Answers 1
   when finished.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_active_random_action6(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;

    switch (obj->thinkStep[3]) {
    case 0:
        if (!t->active) { /* the enemy is gone: finished */
            obj->thinkStep[3] = 0xFF;
            break;
        }
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = (random_number(1) & 0xFFFF) % 3 + 1; /* 1 to 3 shots */
        if (gWeapons[(u16)obj->weaponKind].flags & 8) {
            obj->countdown *= 5; /* five times as many */
        }
        start_single_actor_action_three_behavior(obj, 6); /* moving row 6: walk up, aim, fire, stand */
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 21: walk up to the watched enemy until it is in the weapon's reach (moving row 5, walk up until in
   reach). Finishes at
   once when the enemy is no longer active. Answers 1 when finished. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_active_target_action5(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;

    switch (obj->thinkStep[3]) {
    case 0:
        if (!t->active) { /* the enemy is gone: finished */
            obj->thinkStep[3] = 0xFF;
            break;
        }
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        start_single_actor_action_three_behavior(obj, 5); /* moving row 5: walk up until in reach */
        break;
    case 2:
        if (obj->aiFlags & 4) { /* the moving step has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Fight action 22: aim and press the use button until the enemy is in reach, waiting 3 seconds at most (the
   aiming wait at unk1046, which the moving step counts down), then fire 1 to 3 times (five times as many with a
   rapid-fire weapon), through moving row 7 (aim and wait for reach, fire, stand). Answers 1 when finished.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 task_step_action7_random_repeat(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->thinkStep[3]++;
        obj->countdown = (random_number(1) & 0xFFFF) % 3 + 1; /* 1 to 3 shots */
        if (gWeapons[(u16)obj->weaponKind].flags & 8) {
            obj->countdown *= 5; /* five times as many */
        }
        *(u16 *)obj->unk1046 = gOptions.halfRate ? 0x5A : 0xB4; /* waits for reach 3 seconds at most */
        start_single_actor_action_three_behavior(obj, 7); /* moving row 7: aim and wait for reach, fire, stand */
        break;
    case 2:
        if (obj->aiFlags & 4) { /* the moving step has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    }
    /* finished (0xFF), or the moving step has ended (aiStep 0): answer 1 */
    if (obj->thinkStep[3] == 0xFF || obj->aiStep == 0) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Move-about rows 0 and 4 to 9: nothing to do; answers 1 (finished) at once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_alternate_task_immediate_complete(void) {
    return 1;
}

/* Move-about row 1: walk on toward the spot already set (moving step 2) until Partner_StepWalk says the walk has
   ended; then answers 1. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 alt_task_resume_waypoint_a(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        Partner_SetAction(obj, 2);
        break;
    case 1:
        if (Partner_StepWalk(obj, 0)) { /* the walk has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[3] = 0xFF;
        break;
    }
    /* finished: answer 1 */
    if (obj->thinkStep[3] == 0xFF) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Move-about row 2: the same code as row 1 (alt_task_resume_waypoint_a).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 alt_task_resume_waypoint_b(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        Partner_SetAction(obj, 2);
        break;
    case 1:
        if (Partner_StepWalk(obj, 0)) { /* the walk has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[3] = 0xFF;
        break;
    }
    /* finished: answer 1 */
    if (obj->thinkStep[3] == 0xFF) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* Move-about row 3: the same code as row 1 (alt_task_resume_waypoint_a).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 alt_task_resume_waypoint_c(DrawObjFull *obj) {
    switch (obj->thinkStep[3]) {
    case 0:
        obj->thinkStep[3]++;
        Partner_SetAction(obj, 2);
        break;
    case 1:
        if (Partner_StepWalk(obj, 0)) { /* the walk has ended */
            obj->thinkStep[3] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[3] = 0xFF;
        break;
    }
    /* finished: answer 1 */
    if (obj->thinkStep[3] == 0xFF) {
        obj->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* The fight actions, by number (list at the file top); dispatch_single_policy_condition_by_id runs them, passing the
   number as well as the partner. File 2 adds row 23. */
PartnerStep jtbl_00839C10[] = {
    (PartnerStep)single_task_step_immediate_complete,
    (PartnerStep)task_step_action4_1_or_5_units,
    (PartnerStep)task_step_action4_random_units,
    (PartnerStep)task_step_action4_3_or_15_units,
    (PartnerStep)single_task_step_immediate_complete,
    (PartnerStep)single_task_step_immediate_complete,
    (PartnerStep)task_step_action4_target_units,
    (PartnerStep)single_task_step_immediate_complete,
    (PartnerStep)single_task_step_route_request_kind_two,
    (PartnerStep)single_task_step_route_kind_zero_thunk,
    (PartnerStep)single_task_step_route_kind_one_thunk,
    (PartnerStep)Partner_FightStepKind2,
    (PartnerStep)single_task_step_request_823040_and_wait,
    (PartnerStep)task_step_reference_target_action6,
    (PartnerStep)task_step_action4_1_or_5_units_alt,
    (PartnerStep)task_step_active_target_action6,
    (PartnerStep)task_step_route_request_kind3,
    (PartnerStep)task_step_route_kind5_thunk_a,
    (PartnerStep)task_step_route_kind5_thunk_b,
    (PartnerStep)single_task_step_route_kind_six_thunk,
    (PartnerStep)task_step_active_random_action6,
    (PartnerStep)task_step_active_target_action5,
    (PartnerStep)task_step_action7_random_repeat,
#ifdef VERSION_F2
    (PartnerStep)run_partner_go_to_place_step,
#endif
};

/* The move-about rows; dispatch_alt_task_with_status runs them. Rows 1 to 3 walk on, the others do nothing. */
PartnerStep jtbl_00839C70[] = {
    (PartnerStep)single_alternate_task_immediate_complete,
    (PartnerStep)alt_task_resume_waypoint_a,
    (PartnerStep)alt_task_resume_waypoint_b,
    (PartnerStep)alt_task_resume_waypoint_c,
    (PartnerStep)single_alternate_task_immediate_complete,
    (PartnerStep)single_alternate_task_immediate_complete,
    (PartnerStep)single_alternate_task_immediate_complete,
    (PartnerStep)single_alternate_task_immediate_complete,
    (PartnerStep)single_alternate_task_immediate_complete,
    (PartnerStep)single_alternate_task_immediate_complete,
};

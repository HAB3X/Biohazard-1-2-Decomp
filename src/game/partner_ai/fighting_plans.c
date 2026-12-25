// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > fighting_plans.c */
/* SINGLE.BIN, the computer-controlled partners offline: how a partner fights. Goal 5 (fight, choosing_a_goal.c)
   runs Partner_RunFightThink every frame. You see the partner walk to a spot facing the enemy, draw its weapon, then
   shoot, swing, keep its distance or back off.

   How it picks a plan: the plan table D_00839BA0 has 4 plans for each of the 7 enemy classes (D_00839AB0 gives each
   enemy kind its class). The column is the partner's risk class: Partner_ScoreRisk adds up its health, virus, bleeding,
   poison and the item in hand; Partner_RiskClass compares that with its character's three thresholds: 0 strong,
   1 middle, 2 weak, 3 (a score of 200 or more, or below 0) the fallback plan, which only keeps its distance.
     class 0: run_policy_cat0_bucket0, _bucket1, _bucket2      class 1: run_policy_cat1_bucket0, _bucket1, _random
     class 2: cat1_bucket0, run_policy_cat2_bucket1, cat1_random   class 3: run_policy_cat3_bucket0 three times
     class 4: cat1_bucket0, cat2_bucket1, cat1_random           class 5: run_policy_cat5_bucket0, _bucket1, _bucket2
     class 6: run_policy_cat6_bucket0, _bucket1, _bucket2       column 3 of every class: run_policy_fallback_bucket3

   A plan has pieces (thinkStep[1]). Piece 1 chooses a task and its moving reason (moveReason: which table the fight's
   moving step, Partner_RunMoveReason, runs); the task's number is the piece the plan goes to next:
     50 (reason 1) attack (class 0 plans: only with the enemy in its weapon's reach, else task 200)
     60 (reason 6) with nothing usable in hand            100 (reason 5) while the player is in action 5
     150, 160 (reason 4) and 210 (reason 2): when the enemy's set has bit 2 (select_flag_policy_task's chances)
     200 (reason 2) move about: the usual task when nothing else is chosen
   Some plans use 51 to 53 for other attacks. A task ends when its step function returns 1; the plan, and with it the
   goal, then ends and the partner chooses again.

   Times are in frames at 60 a second; at half rate (gOptions.halfRate, 30 a second) the code halves them, so for
   example 600 or 300 frames is 10 seconds.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "game_partner_ai_decls.h"
#include "fighting_plans_decls.h"
#include "enums/condition.h"

#ifdef VERSION_F2   /* File 2 tests status 0x400 where File 1 tests 0x200 */
#define PARTNER_STATUS_200 0x400
#else
#define PARTNER_STATUS_200 0x200
#endif

/* Partner_ScoreRisk's points by health level (0 to 3) and by virus level (0 to 3). */
s32 D_00839AF0[4] = { 50, 30, 0, -30 };
s32 D_00839B00[4] = { 10, 0, -10, -20 };
extern void (*D_00839BA0[])(DrawObjFull *obj);
void snapshot_single_actor_policy_item_status(DrawObjFull *obj);
s32 Partner_ScoreRisk(DrawObjFull *obj);
s32 Partner_RiskClass(DrawObjFull *obj, u32 n);

#ifdef VERSION_F2

/* A fight plan's task chooser: while the player is in action 5, picks task 100 (moving reason 5) by a 30% chance,
   when D_007F1EB9's byte for the partner's inDanger level is set or the player's ad-lib 5 is still in force. Returns
   1 when it picked. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 select_single_reference_state_five_task(DrawObjFull *obj) {
    f32 chance;
    s32 held;

    if (gPlayers[0].act[0] != 5) {
        return 0;
    }
    held = gPlayers[0].unk1075 == 5 && obj->unk1084 != 0;
    if ((f32)D_007F1EB9[obj->inDanger] + (f32)held) {
        chance = 30.0f;
    } else {
        chance = 0.0f;
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < chance) {
        obj->moveReason = 5;
        obj->thinkStep[1] = 100;
        return 1;
    }
    return 0;
}
#else
/* A fight plan's task chooser: while the player is in action 5, picks task 100 (moving reason 5) by the plan's
   percent chance (D_0083952C, by plan). Returns 1 when it picked. Name: worked out from what it does.
   How the games differ: File 2 uses a fixed 30% (above).
   Games: File 1 only.
   Versions: Japanese. */
s32 select_single_reference_state_five_task(DrawObjFull *obj) {
    if (gPlayers[0].act[0] != 5) {
        return 0;
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < D_0083952C[obj->unk103E].chance) {
        obj->moveReason = 5;
        obj->thinkStep[1] = 100;
        return 1;
    }
    return 0;
}
#endif

/* Whether a fight task may stop now. 0 (not yet) in motion kinds 0x1A, 0xA (at a door), 0x27, 6 or 0x31, or with
   flag 0x10000. 1 (stop) when the partner is dying (status bit 8), down (0x3B), offered an item (unk1080), when
   timer unk108A runs or with status bit 0x200 (File 2 0x400, and its request at 0x10B4). Otherwise 0 while holdTimer
   runs, then 1 when `busy` is 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_IsReadyToAct(DrawObjFull *obj, s32 busy) {
    u8 a = obj->motionKind;

    if (a == 0x1A) {
        return 0;
    }
    if (a == 0x0A) {
        return 0;
    }
    if (a == 0x27) {
        return 0;
    }
    if (a == 0x06) {
        return 0;
    }
    if (a == 0x31) {
        return 0;
    }
    if (obj->flags & 0x10000) {
        return 0;
    }
    if (obj->status & 8) {
        return 1;
    }
    if (a == 0x3B) {
        return 1;
    }
    if (obj->unk1080 == 1) {
        return 1;
    }
    if (obj->unk108A != 0) {
        return 1;
    }
#ifdef VERSION_F2   /* File 2 also tests its unk10B4, and status 0x400 */
    if (obj->f2_unk10B4 != 0) {
        return 1;
    }
    if (obj->status & 0x400) {
        return 1;
    }
#else
    if (obj->status & 0x200) {
        return 1;
    }
#endif
    if (obj->holdTimer != 0) {
        return 0;
    }
    return busy == 0;
}

/* Whether a fight task should stop: 1 when any event the mask asks about has happened, or when the partner watches
   no enemy. Each task passes its own mask (the hex number in its name). Mask bits:
     4 its status bit 0x200 (File 2 0x400); 8 it went into danger; 0x10 it came out of danger; 0x20 it is dying;
     0x40 and 0x10000 it is bleeding; 0x80 its poison timer reached 1;
     0x100, 0x200, 0x400, 0x800 the player: status bit 0x200, went into danger, bleeding, dying; 0x1000 any of those;
     0x2000 the item in hand changed rank; 0x4000 the item in hand is empty; 0x8000 it had an item and now has none;
     0x20000, 0x40000, 0x80000 the enemy's set has bit 1 (dead), 0x10 or 2 (0x80000 not in moving reason 4);
     0x100000, 0x400000, 0x800000 goal stops 1, 0x20, 0x40 (test_single_actor_goal_interruption_mask);
     0x200000 counts stepLimit down one frame and stops when it reaches 0;
     0x1000000 the player left action 5; 0x2000000 offered an item; 0x4000000 timer unk108A (File 2: or 0x10B4);
     0x8000000 it is down (motion kind 0x3B).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_ShouldEndFightStep(DrawObjFull *obj, u32 mask) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: item (mask
       0x4000) read into an s32, then masked again, as the original does. */
    s32 r = 0;
    DrawObjFull *p = obj->watched;
    s32 item;

    if (p == NULL) {
        return 1;
    }
    if (mask == 0) {
        return 0;
    }
    if ((mask & 4) && (obj->status & PARTNER_STATUS_200)) {
        r = 1;
    }
    if ((mask & 8) && obj->prevCondition < CONDITION_DANGER && obj->condition == CONDITION_DANGER) {
        r = 1;
    }
    if ((mask & 0x10) && obj->prevCondition == CONDITION_DANGER && obj->condition < CONDITION_DANGER) {
        r = 1;
    }
    if ((mask & 0x20) && (obj->status & 8)) {
        r = 1;
    }
    if ((mask & 0x40) && (obj->status & 2)) {
        r = 1;
    }
    if ((mask & 0x80) && obj->poisonTime == 1) {
        r = 1;
    }
    if ((mask & 0x100) && (gPlayers[0].status & PARTNER_STATUS_200)) {
        r = 1;
    }
    if ((mask & 0x200) && gPlayers[0].prevCondition < 2 && gPlayers[0].condition == 2) {
        r = 1;
    }
    if ((mask & 0x400) && (gPlayers[0].status & 2)) {
        r = 1;
    }
    if ((mask & 0x800) && (gPlayers[0].status & 8)) {
        r = 1;
    }
    if (mask & 0x1000) {
        if (gPlayers[0].status & PARTNER_STATUS_200) {
            r = 1;
        }
        if (gPlayers[0].prevCondition < 2 && gPlayers[0].condition == 2) {
            r = 1;
        }
        if (gPlayers[0].status & 2) {
            r = 1;
        }
        if (gPlayers[0].status & 8) {
            r = 1;
        }
    }
    if ((mask & 0x2000) && obj->unk104C[5] != get_item_priority_no_actor(obj->handItem)) {
        r = 1;
    }
    if ((mask & 0x4000) && (item = obj->handItem) != 0 && gRoomItems[(u8)item].count == 0) {
        r = 1;
    }
    if ((mask & 0x8000) && (obj->aiFlags & 1) && obj->handItem == 0) {
        r = 1;
    }
    if ((mask & 0x10000) && (obj->status & 2)) {
        r = 1;
    }
    if ((mask & 0x20000) && (gEnemySets[p->character].dead & 1)) {
        r = 1;
    }
    if ((mask & 0x40000) && (gEnemySets[p->character].dead & 0x10)) {
        r = 1;
    }
    if ((mask & 0x80000) && obj->moveReason != 4 && (gEnemySets[p->character].dead & 2)) {
        r = 1;
    }
    if ((mask & 0x100000) && test_single_actor_goal_interruption_mask(obj, 1)) {
        r = 1;
    }
    if (mask & 0x200000) {
        if (obj->stepLimit != 0) {
            obj->stepLimit--;
        } else {
            r = 1;
        }
    }
    if ((mask & 0x400000) && test_single_actor_goal_interruption_mask(obj, 0x20)) {
        r = 1;
    }
    if ((mask & 0x800000) && test_single_actor_goal_interruption_mask(obj, 0x40)) {
        r = 1;
    }
    if ((mask & 0x1000000) && gPlayers[0].act[0] != 5) {
        r = 1;
    }
    if ((mask & 0x2000000) && obj->unk1080 == 1) {
        r = 1;
    }
#ifdef VERSION_F2
    if (mask & 0x4000000) {
        if (obj->unk108A != 0) {
            r = 1;
        }
        if (obj->f2_unk10B4 != 0) {
            r = 1;
        }
    }
#else
    if ((mask & 0x4000000) && obj->unk108A != 0) {
        r = 1;
    }
#endif
    if ((mask & 0x8000000) && obj->motionKind == 0x3B) {
        r = 1;
    }
    return r;
}

/* A fight plan's task chooser, only while the watched enemy's set has bit 2: by the plan's percent chances
   (D_00839500), task 210 (reason 2), else task 150 or 160 (reason 4), else 210. Returns 1 when it picked.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 select_flag_policy_task(DrawObjFull *obj) {
    PartnerPlan *p = &D_00839500[obj->unk103E];
    f32 r;

    if (!(gEnemySets[obj->watched->character].dead & 2)) {
        return 0;
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < p->lead) {
        obj->moveReason = 2;
        obj->thinkStep[1] = 0xD2;
    } else {
        r = (f32)((random_number(1) & 0xFFFF) % 100);
        if (r < p->near) {
            obj->moveReason = 4;
            obj->thinkStep[1] = 0x96;
        } else if (r < p->near + p->nearer) {
            obj->moveReason = 4;
            obj->thinkStep[1] = 0xA0;
        } else {
            obj->moveReason = 2;
            obj->thinkStep[1] = 0xD2;
        }
    }
    return 1;
}

/* A fight plan's last task chooser (class 6 plans): when the partner stands more than 50 game units above the
   enemy, task 200 (reason 2, move about). Not while it holds a weapon with ammunition left (weapon flag 0x10) and
   the enemy is in its reach. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void select_vertical_fallback_task(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;
    s32 item = obj->handItem;

    if (item != 0 && (gWeapons[(u16)obj->weaponKind].flags & 0x10) && gRoomItems[(u8)item].count != 0 &&
        single_target_within_descriptor_reach(obj)) {
        return;
    }
    if (obj->pos[1] > 50.0f + t->pos[1]) {
        obj->moveReason = 2;
        obj->thinkStep[1] = 0xC8;
    }
}

/* Goal 5's thinking step: the fight. Runs every frame while the partner fights.
   Step map (thinkStep[0]):
     0 start: pick a place in the room to walk to and the most dangerous enemy to watch; give up with neither
     1 sort its items first (inventory events 0xE); stop here if that started something
     2 choose the plan: the enemy's class and its own risk class (see the file top)
     3 run the plan every frame until it ends
     4 (File 2) after func_007E3A20 found something: wait for condition 0x17, set timer 0x106E to a random 180 to
       599 frames and end
   In a room off screen it waits out stepFrames, then ends the goal. Returns 1 when its items took over this frame.
   Name: worked out from what it does.
   How the games differ: File 2 adds step 4.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_RunFightThink(DrawObjFull *obj) {
    f32 pos[4];
    DrawObjFull *p;
    s32 place;
    s32 n;

    /* Off screen: wait, then end the goal. */
    if (obj->room != gOptionsRoom[0]) {
        if (obj->stepFrames != 0) {
            obj->stepFrames--;
            obj->thinkStep[0] = 0xFF;
            return 0;
        }
        obj->thinkStep[0] = 0;
        obj->moveReason = 0;
        Partner_SetGoal(obj, 0);
        return 0;
    }
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkStep[0]++;
        obj->thinkStep[1] = 0;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->unk103E = 0;
        obj->moveEntry = 0;
        Partner_SetAction(obj, 0);
        obj->aiFlags = 0;
        *(u32 *)obj->unk104C = 0;
        place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 0);
        if (place == -1) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        if (obj->waitPlace == place) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        copy_single_room_node_xyz(pos, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos, obj->room) == -1) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        /* No dangerous enemy in view: nothing to fight. */
        if ((u8)obj->dangerEnemy == 0xFF) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
#ifdef VERSION_F2   /* File 2's things are 0xDB0 bytes (thing.h gives File 1's) */
        obj->watched = (DrawObjFull *)((u8 *)gEnemyPool + (u8)obj->dangerEnemy * 0xDB0);
#else
        obj->watched = (DrawObjFull *)&gEnemyPool[(u8)obj->dangerEnemy];
#endif
        obj->unk104C[4] = obj->dangerNear;
        /* no break: the next piece runs at once, in the same frame */
    case 1: /* step 1: sort its items */
        obj->thinkStep[0]++;
        obj->inventoryEvents = 0xE;
        if (Partner_ServiceInventoryEvents(obj)) {
            obj->aiFlags |= 8;
            break;
        }
        /* no break: the next piece runs at once, in the same frame */
    case 2:
        obj->thinkStep[0]++;
        p = obj->watched;
        snapshot_single_actor_policy_item_status(obj);
#ifdef VERSION_F2
        if (func_007E3A20(obj)) {
            obj->thinkStep[0] = 4;
            break;
        }
#endif
        /* The plan's row is the enemy's class, its column the risk class. */
        n = Partner_ScoreRisk(obj);
        obj->unk103C[0] = D_00839AB0[p->kind];
        obj->unk103C[1] = Partner_RiskClass(obj, n);
        obj->unk103E = obj->unk103C[0] * 4 + obj->unk103C[1];
        break;
    case 3:
#ifdef VERSION_F2
        mark_partner_watching_other(obj);
#else
        mark_policy_target_changed(obj);
#endif
        if (obj->watched == NULL) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        D_00839BA0[obj->unk103E](obj);
        break;
#ifdef VERSION_F2   /* File 2: after finding something by func_007E3A20, wait a random time and quit */
    case 4:
        mark_partner_watching_other(obj);
        if (dispatch_single_policy_condition_by_id(obj, 0x17)) {
            FIELD(obj, u16, 0x106E) = gOptions.halfRate ? (s32)((random_number(1) & 0xFFFF) % 420 + 180) / 2
                                                      : (random_number(1) & 0xFFFF) % 420 + 180;
            obj->thinkStep[0] = 0xFF;
            obj->thinkStep[1] = obj->thinkStep[2] = obj->thinkStep[3] = 0;
        }
        break;
#endif
    default:
        obj->thinkStep[0] = 0xFF;
        break;
    }
    if (obj->aiFlags & 8) {
        obj->aiFlags &= ~8;
        obj->moveReason = 0;
        return 1;
    }
    /* 0xFF: the fight is over; stop moving and choose again. */
    if (obj->thinkStep[0] == 0xFF) {
        obj->thinkStep[0] = 0;
        obj->moveReason = 0;
        Partner_SetGoal(obj, 0);
        Partner_SetAction(obj, 0);
#ifdef VERSION_F2   /* File 2's source returns here too */
        return 0;
#endif
    }
    return 0;
}

/* A fight plan (D_00839BA0: enemy class 0, strong). Piece 1 chooses the task with, in order: the held-item test
   (task 200 when Partner_ClassifyHeldItem gives 2), task 100 (player in action 5), select_flag_policy_task,
   select_policy_task_random, else task 200 unless it holds a weapon with flag 0x10 whose item count is not 0. The
   task's piece then runs every frame until the task ends, and the plan ends with it. Task 50 attacks in reach; 60
   and 100 run the same steps in every plan; 150, 160, 200, 210 move about (run_nested_alt_task2_random).
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat0_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0)) {
            if (!(gWeapons[(u16)obj->weaponKind].flags & 0x10)) {
                obj->moveReason = 2;
                obj->thinkStep[1] = 0xC8;
            } else if (gRoomItems[obj->handItem].count == 0) {
                obj->moveReason = 2;
                obj->thinkStep[1] = 0xC8;
            }
        }
        break;
    case 0x32: /* task 50 */
        if (run_nested_cond1_0ef01004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_alt_task2_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 0, middle). Piece 1 chooses the task with, in order: the held-item test
   (task 200 when Partner_ClassifyHeldItem gives 2), task 100 (player in action 5), select_flag_policy_task,
   select_policy_task_random, else task 200 with nothing in hand. The task's piece then runs every frame until the
   task ends, and the plan ends with it. Task 50 attacks in reach; 60 and 100 run the same steps in every plan; 150,
   160, 200, 210 move about (run_nested_alt_task2_random).
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat0_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0) &&
            obj->handItem == 0) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32: /* task 50 */
        if (run_nested_cond1_0ef01004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_alt_task2_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 0, weak). Piece 1 chooses the task with, in order: as
   run_policy_cat0_bucket1. The task's piece then runs every frame until the task ends, and the plan ends with it.
   Task 50 attacks in reach; 60 and 100 run the same steps in every plan; 150, 160, 200, 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat0_bucket2(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0) &&
            obj->handItem == 0) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32: /* task 50 */
        if (run_nested_cond1_0ef01004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_alt_task2_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy classes 1, 2 and 4, strong). Piece 1 chooses the task with, in order: the
   held-item test, task 100, select_flag_policy_task, else select_policy_task_random (by the enemy's facing). The
   task's piece then runs every frame until the task ends, and the plan ends with it. Task 50 by
   run_nested_cond6_0efbd004; 60 and 100 run the same steps in every plan; 150 and 160 their own steps, 200 and 210
   move about (run_nested_alt_task1_random).
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat1_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 1);
        }
        break;
    case 0x32: /* task 50 */
        if (run_nested_cond6_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96: /* task 150 */
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0: /* task 160 */
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 1, middle). Piece 1 chooses the task with, in order: as
   run_policy_cat1_bucket0. The task's piece then runs every frame until the task ends, and the plan ends with it.
   Task 50 by run_nested_cond6_0efff004; 60 and 100 run the same steps in every plan; 150 and 160 their own steps,
   200 and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat1_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 1);
        }
        break;
    case 0x32: /* task 50 */
        if (run_nested_cond6_0efff004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96: /* task 150 */
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0: /* task 160 */
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy classes 1, 2 and 4, weak). Piece 1 chooses the task with, in order: the held-item
   test, task 100, else select_policy_task_random (by the enemy's facing); it holds 180 frames first. The task's
   piece then runs every frame until the task ends, and the plan ends with it. Task 50 becomes 51 or 52 at random
   (also from 150 and 160); 60 and 100 run the same steps in every plan; 200 and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat1_random(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)) {
            select_policy_task_random(obj, 1);
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if ((random_number(1) & 0xFFFF) % 3 == 0) {
            obj->thinkStep[1] = 0x33;
        } else {
            obj->thinkStep[1] = 0x34;
        }
        break;
    case 0x33: /* task 51 */
        if (run_nested_cond6_0efff004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x34: /* task 52 */
        if (run_nested_cond10_0ef31004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* The fallback fight plan, column 3 of every enemy class (risk score 200 or more, or below 0). Piece 1: task 100
   when the player is in action 5, else task 200 (move about); it holds 180 frames first and has no time limit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_policy_fallback_bucket3(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1: /* piece 1: choose the task */
        if (!select_single_reference_state_five_task(obj)) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy classes 2 and 4, middle). Piece 1 chooses the task with, in order: the held-item
   test (task 200 when Partner_ClassifyHeldItem gives 2), task 100 (player in action 5), select_flag_policy_task,
   select_policy_task_random, else task 200 when Enemy_IsInterestedInPlayerTarget says the enemy is after the
   partner and the enemy is in the near danger band. The task's piece then runs every frame until the task ends, and
   the plan ends with it. Task 50 by run_nested_cond6_0efff004; 60 and 100 run the same steps in every plan; 150 and
   160 their own steps, 200 and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat2_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 1) &&
            Enemy_IsInterestedInPlayerTarget(obj,
                    obj->watched) && obj->unk104C[4] == 0) {
            obj->moveReason = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32: /* task 50 */
        if (run_nested_cond6_0efff004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96: /* task 150 */
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0: /* task 160 */
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 3, strong, middle and weak). Piece 1 chooses the task with, in order: the
   held-item test (task 200 when Partner_ClassifyHeldItem gives 2), task 100 (player in action 5),
   select_flag_policy_task, select_policy_task_random. The task's piece then runs every frame until the task ends,
   and the plan ends with it. Task 50 by run_nested_random_cond12_16; 60 and 100 run the same steps in every plan;
   150 and 160 their own steps, 200 and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat3_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 0);
        }
        break;
    case 0x32: /* task 50 */
        if (run_nested_random_cond12_16(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96: /* task 150 */
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0: /* task 160 */
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 5, strong). Piece 1 chooses the task with, in order: the held-item test
   (task 200 when Partner_ClassifyHeldItem gives 2), task 100 (player in action 5), select_flag_policy_task,
   select_policy_task_random. The task's piece then runs every frame until the task ends, and the plan ends with it.
   Task 50 by run_nested_target_relation_conds (150 and 160 too); 60 and 100 run the same steps in every plan; 200
   and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat5_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 0);
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_target_relation_conds(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 5, middle). Piece 1 chooses the task with, in order: as
   run_policy_cat5_bucket0. The task's piece then runs every frame until the task ends, and the plan ends with it.
   Task 50 by run_nested_target_relation_conds (150 and 160 too); 60 and 100 run the same steps in every plan; 200
   and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat5_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 0);
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_target_relation_conds(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 5, weak). Piece 1 chooses the task with, in order: the held-item test, task
   100, select_policy_task_random, else by the danger band, reach and a coin toss task 50 or 51 to 53; it holds 180
   frames first. The task's piece then runs every frame until the task ends, and the plan ends with it. Task 50 by
   run_nested_desc_cond3_1 (150 and 160 too); 60 and 100 run the same steps in every plan; 200 and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat5_bucket2(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_policy_task_random(obj, 0)) {
            if (obj->unk104C[4] < 2) {
                if (single_target_within_descriptor_reach(obj)) {
                    if ((random_number(1) & 0xFFFF) % 2 == 0) {
                        obj->thinkStep[1] = 0x32;
                    } else {
                        obj->thinkStep[1] = 0x33;
                    }
                } else if ((random_number(1) & 0xFFFF) % 4 == 0) {
                    obj->thinkStep[1] = 0x34;
                } else {
                    obj->thinkStep[1] = 0x33;
                }
            } else if (single_target_within_descriptor_reach(obj)) {
                obj->thinkStep[1] = 0x34;
            } else {
                obj->thinkStep[1] = 0x35;
            }
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_desc_cond3_1(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x33: /* task 51 */
        if (run_nested_cond10_0ef31004_alt(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x34: /* task 52 */
        if (run_nested_cond21_0ef0d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x35: /* task 53 */
        if (run_nested_cond10_0ef31004_alt2(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 6, strong). Piece 1 chooses the task with, in order: the held-item test
   (task 200 when Partner_ClassifyHeldItem gives 2), task 100 (player in action 5), select_flag_policy_task,
   select_policy_task_random, else select_vertical_fallback_task. The task's piece then runs every frame until the
   task ends, and the plan ends with it. Task 50 by run_nested_desc_random_tasks (150 and 160 too); 60 and 100 run
   the same steps in every plan; 200 and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat6_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0)) {
            select_vertical_fallback_task(obj);
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_desc_random_tasks(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 6, middle). Piece 1 chooses the task with, in order: as
   run_policy_cat6_bucket0. The task's piece then runs every frame until the task ends, and the plan ends with it.
   Task 50 by run_nested_desc_random_tasks_alt (150 and 160 too); 60 and 100 run the same steps in every plan; 200
   and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat6_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0)) {
            select_vertical_fallback_task(obj);
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_desc_random_tasks_alt(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* A fight plan (D_00839BA0: enemy class 6, weak). Piece 1 chooses the task with, in order: the held-item test, task
   100, select_policy_task_random, else select_vertical_fallback_task; it holds 180 frames first. The task's piece
   then runs every frame until the task ends, and the plan ends with it. Task 50 by run_nested_desc_random_tasks (150
   and 160 too); 60 and 100 run the same steps in every plan; 200 and 210 move about.
   Name: worked out from what it does (the plan's class and column).
   Games: Both games.
   Versions: Japanese. */
void run_policy_cat6_bucket2(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1: /* piece 1: choose the task */
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)
                && !select_policy_task_random(obj, 0)) {
            select_vertical_fallback_task(obj);
        }
        break;
    case 0x32: /* task 50 */
    case 0x96: /* task 150 */
    case 0xA0: /* task 160 */
        if (run_nested_desc_random_tasks(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C: /* task 60 */
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64: /* task 100 */
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8: /* task 200 */
    case 0xD2: /* task 210 */
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Before a fight plan starts: clears the fight's flags, sets flag 1 when the partner holds an item, and keeps the
   item's rank (get_item_priority_no_actor) so a task can stop when the item changes (mask 0x2000).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void snapshot_single_actor_policy_item_status(DrawObjFull *obj) {
    obj->aiFlags = 0;
    *(u32 *)obj->unk104C = 0;
    if (obj->handItem != 0) {
        obj->aiFlags |= 1;
    }
    obj->unk104C[5] = get_item_priority_no_actor(obj->handItem);
}

/* Every frame of a fight plan: sets flag 2 when the most dangerous enemy is no longer the one the partner watches,
   or there is none. Name: worked out from what it does.
   How the games differ: File 2 calls mark_partner_watching_other in its place.
   Games: File 1 only.
   Versions: Japanese. */
void mark_policy_target_changed(DrawObjFull *obj) {
    if ((u8)obj->dangerEnemy == 0xFF) {
        obj->aiFlags |= 2;
    }
    if (&gEnemyPool[(u8)obj->dangerEnemy] != (Thing *)obj->watched) {
        obj->aiFlags |= 2;
    }
}

/* The partner's risk score for choosing a fight plan: health level 50, 30, 0 or -30 points (levels 0 to 3),
   virus level 10, 0, -10 or -20, bleeding (status bit 2) -50, poisoned (status bit 1) -10, plus the item in hand's
   points (get_single_item_signed_policy_score). Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_ScoreRisk(DrawObjFull *obj) {
    s32 v = 0;

    v += D_00839AF0[Player_GetHealthLevel(obj->kind)];
    v += D_00839B00[Player_GetVirusLevel(obj->kind)];
    if (obj->status & 2) {
        v += D_00839B10[0];
    }
    if (obj->status & 1) {
        v += D_00839B14[0];
    }
    if (obj->handItem != 0) {
        v += get_single_item_signed_policy_score(obj->handItem);
    }
    return v;
}

/* The partner's risk class from its score n, by its character's three thresholds (D_00839B20, D_00839B24,
   D_00839B28; character 0: 200, 61, 31): 3 at the first or over, 0 at the second, 1 at the third, else 2. n is
   unsigned, so a score below 0 counts as huge and gives 3. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_RiskClass(DrawObjFull *obj, u32 n) {
    s32 r;

    if (n >= D_00839B20[obj->character][0]) {
        r = 3;
    } else if (n >= D_00839B24[obj->character][0]) {
        r = 0;
    } else if (n >= D_00839B28[obj->character][0]) {
        r = 1;
    } else {
        r = 2;
    }
    return r;
}

/* Goal 5 (fight) in the goal table: runs Partner_RunFightThink. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void goal5_target_policy_adapter(DrawObjFull *obj) {
    Partner_RunFightThink(obj);
}

/* Fight plan for enemy class 2, strong: the same as run_policy_cat1_bucket0. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void policy_cat2_bucket0_thunk(DrawObjFull *obj) {
    run_policy_cat1_bucket0(obj);
}

/* Fight plan for enemy class 2, weak: the same as run_policy_cat1_random. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void policy_cat2_bucket2_thunk(DrawObjFull *obj) {
    run_policy_cat1_random(obj);
}

/* Fight plan for enemy class 3, middle: the same as run_policy_cat3_bucket0. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void policy_cat3_bucket1_thunk(DrawObjFull *obj) {
    run_policy_cat3_bucket0(obj);
}

/* Fight plan for enemy class 3, weak: the same as run_policy_cat3_bucket0. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void policy_cat3_bucket2_thunk(DrawObjFull *obj) {
    run_policy_cat3_bucket0(obj);
}

/* Fight plan for enemy class 4, strong: the same as run_policy_cat1_bucket0. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void policy_cat4_bucket0_thunk(DrawObjFull *obj) {
    run_policy_cat1_bucket0(obj);
}

/* Fight plan for enemy class 4, middle: the same as run_policy_cat2_bucket1. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void policy_cat4_bucket1_thunk(DrawObjFull *obj) {
    run_policy_cat2_bucket1(obj);
}

/* Fight plan for enemy class 4, weak: the same as run_policy_cat1_random. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void policy_cat4_bucket2_thunk(DrawObjFull *obj) {
    policy_cat2_bucket2_thunk(obj);
}

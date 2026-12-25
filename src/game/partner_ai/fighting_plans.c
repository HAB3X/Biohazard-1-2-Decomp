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
     50 (reason 1) attack: fire at the enemy (class 0 plans: only with the enemy in its weapon's reach, else 200)
     60 (reason 6) aim, wait until the enemy is in reach (3 seconds at most), then fire 1 to 3 times; picked by
        chance when the item in hand is not a used-up one (nothing in hand, or a gun with rounds left)
     100 (reason 5) help: while the player is held by an enemy (the player's action 5, the grabs), walk up to the
        enemy nearest the player and fire
     150, 160 (reason 4) and 210 (reason 2): picked when the watched enemy is knocked down (its set's mark 2, which a
        hit puts on when the enemy's knock-down count reaches its limit), by select_flag_policy_task's chances
     200 (reason 2) move about: walk on to the spot already chosen; the usual task when nothing else is chosen
   Some plans use 51 to 53 for other attacks. A task ends when its step function answers 1; the plan, and with it the
   goal, then ends and the partner chooses again.
   The enemy's set marks the stop tests read: 1 dead, 0x10 being hurt (its hurt action puts it on), 2 knocked down.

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

/* Partner_ScoreRisk's points (a score with no unit: higher is safer) by health level (0 to 3) and by virus level
   (0 to 3). */
s32 D_00839AF0[4] = { 50, 30, 0, -30 };
s32 D_00839B00[4] = { 10, 0, -10, -20 };
extern void (*D_00839BA0[])(DrawObjFull *obj);
void snapshot_single_actor_policy_item_status(DrawObjFull *obj);
s32 Partner_ScoreRisk(DrawObjFull *obj);
s32 Partner_RiskClass(DrawObjFull *obj, u32 n);

#ifdef VERSION_F2

/* A fight plan's task chooser: while the player is held by an enemy (the player's action 5, the grabs), picks task
   100, help (moving reason 5), by a 30% chance, when the help-chance table's byte for the partner's inDanger level
   (D_007F1EB9, the table's second row) is set or the player's ad-lib 5 is still in force. Answers 1 when it picked,
   0 when not. Every plan calls it when it chooses a task; you see the partner run to free you.
   Name: worked out from what it does.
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
/* A fight plan's task chooser: while the player is held by an enemy (the player's action 5, the grabs), picks task
   100, help (moving reason 5), by the plan's percent chance (the plan-chance table D_0083952C, by plan). Answers 1
   when it picked, 0 when not. Every plan calls it when it chooses a task; you see the partner run to free you.
   Name: worked out from what it does.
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

/* Whether a fight task may stop yet; the task then asks Partner_ShouldEndFightStep whether it should. Answers 0
   (not yet) while the partner is in the middle of a move it must finish: motion kinds 0x1A (climbing), 0xA (busy at
   a door), 0x27, 6 or 0x31, or while it goes through a door (flag 0x10000). Answers 1 (may stop) at once when the
   partner is dying (status bit 8), carried while helped up (motion kind 0x3B), offered an item by the player (the
   "offered" mark unk1080), asked to bring an item (the timer unk108A runs) or being hurt or held (status bit 0x200;
   File 2: 0x400, or asked to sort its items, 0x10B4). Otherwise 0 while its hold timer (holdTimer, the task's
   minimum time) runs, then 1 when `busy` is 0. Every fight task calls it each frame.
   Name: worked out from what it does (it says whether the partner is free to act on a stop).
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

/* Whether a fight task should stop: 1 when any event the task asks about has happened, or when the partner watches
   no enemy; else 0. Each task passes its own list of events as a mask (a number whose yes-or-no bits each stand for
   one event; the hex number in the task's name). The events, by bit:
     the partner: 4 being hurt or held (status bit 0x200, File 2 0x400); 8 it went into danger; 0x10 it came out of
       danger; 0x20 it is dying; 0x40 and 0x10000 it is bleeding; 0x80 its poison is about to run out (poison timer
       at 1);
     the player: 0x100 being hurt or held; 0x200 went into danger; 0x400 bleeding; 0x800 dying; 0x1000 any of
       those four;
     the item in hand: 0x2000 its rank changed (another item); 0x4000 it is used up; 0x8000 it had one and now none;
     the watched enemy: 0x20000 dead, 0x40000 being hurt, 0x80000 knocked down (not in moving reason 4);
     the goal's own stops (test_single_actor_goal_interruption_mask): 0x100000 a new obeyed ad-lib, 0x400000 and
       0x800000 its events 0x20 and 0x40;
     time: 0x200000 counts the task's time limit (stepLimit, in frames) down one and stops when it reaches 0;
     others: 0x1000000 the player is no longer held by an enemy (left action 5); 0x2000000 the player offers it an
       item; 0x4000000 it is asked to bring an item (timer unk108A; File 2 also: to sort its items, 0x10B4);
       0x8000000 it is carried while helped up (motion kind 0x3B).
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

/* A fight plan's task chooser, only while the watched enemy is knocked down (its set's mark 2): by the plan's
   percent chances (the plan-chance table D_00839500), task 210 (moving reason 2, move about), else task 150 or 160
   (reason 4), else 210. Answers 1 when it picked, 0 when the enemy is not knocked down. The plans call it when they
   choose a task; you see the partner move about or close in on the fallen enemy.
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
   enemy, task 200 (reason 2, move about). Not while it holds a gun with rounds left (weapon flag 0x10: a weapon that
   takes rounds; its item's count is the rounds left) and the enemy is in its reach. Name: worked out from what it
   does.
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

/* Goal 5's thinking step: the fight. Runs every frame while the partner fights; you see it walk to a spot, then
   fire, close in or back off.
   Step map (thinkStep[0]):
     0 start: pick a place in the room to walk to and the most dangerous enemy to watch. It gives up (ends the
       goal) when there is no place, when the place is the one it stands at, when no route there is found, or when
       no dangerous enemy is in view
     1 sort its items first (inventory events 0xE: pick the best weapon, load it); stop here if that started something
     2 choose the plan: the enemy's class and its own risk class (see the file top)
     3 run the plan every frame until it ends
     4 (File 2) when func_007E3A20 said to go and stand at a spot: run fight action 23 (walk to the spot) until it
       ends, then set the place timer at 0x106E to a random 180 to 599 sixtieths of a second (3 to 10 seconds) and end
   In a room off screen it waits out stepFrames (the frames the fight lasts there), then ends the goal. Answers 1
   (think again this frame) when its items took over, else 0.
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

/* A fight plan for enemy class 0 when the partner is strong (risk class 0; the plan table D_00839BA0 picks it).
   Runs every frame while the partner fights such an enemy (from Partner_RunFightThink). You see it fire when the
   enemy is in reach, help you out of a grab, or move about.
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; then by chance
   move about (200), or fire (50) or aim and wait (60). When that last picked 50 or 60, the plan still moves about
   (200) unless the hand holds a gun with rounds left (weapon flag 0x10).
   The tasks: 50 fire once when in reach; 60 aim, wait for reach, fire 1 to 3 times; 100 walk up to the enemy
   nearest the player and fire; 150, 160, 200, 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 0 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it).
   Runs every frame while the partner fights such an enemy (from Partner_RunFightThink). You see it fire when the
   enemy is in reach, help you out of a grab, or move about.
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; then by chance
   move about (200), or fire (50) or aim and wait (60). When that last picked 50 or 60 and the partner holds nothing,
   the plan moves about (200) instead.
   The tasks: 50 fire once when in reach; 60 aim, wait for reach, fire 1 to 3 times; 100 walk up to the enemy
   nearest the player and fire; 150, 160, 200, 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 0 when the partner is weak (risk class 2; the plan table D_00839BA0 picks it). The
   same choices and tasks as the middling plan for class 0, run_policy_cat0_bucket1, with this column's chances in
   the plan-chance table. Runs every frame while the partner fights such an enemy (from Partner_RunFightThink).
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; then by chance
   move about (200), or fire (50) or aim and wait (60). When that last picked 50 or 60 and the partner holds nothing,
   the plan moves about (200) instead.
   The tasks: 50 fire once when in reach; 60 aim, wait for reach, fire 1 to 3 times; 100 walk up to the enemy
   nearest the player and fire; 150, 160, 200, 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy classes 1, 2 and 4 when the partner is strong (risk class 0; the plan table D_00839BA0
   picks it). Runs every frame while the partner fights such an enemy (from Partner_RunFightThink). You see it keep
   firing, help you out of a grab, or move about.
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; else by chance,
   with other odds when the enemy faces the partner: move about (200), fire (50) or aim and wait (60).
   The tasks: 50 and 150 keep firing until a stop event (50 also stops when the enemy is knocked down); 160 fire 1
   to 3 times; 60 aim, wait for reach, fire 1 to 3 times; 100 walk up to the enemy nearest the player and fire; 200
   and 210 move about. Out of reach, 50, 150 and 160 switch to moving about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 1 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it).
   Runs every frame while the partner fights such an enemy (from Partner_RunFightThink). The same choices as the
   strong plan (run_policy_cat1_bucket0): a used-up item in hand: move about (task 200); the player held by an
   enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; else by chance, with
   other odds when the enemy faces the partner: move about (200), fire (50) or aim and wait (60).
   The tasks: 50 keeps firing and also stops when the item in hand changes or the enemy is hurt or knocked down;
   150 keeps firing; 160 fires 1 to 3 times; 60 aims, waits for reach and fires 1 to 3 times; 100 walks up to the
   enemy nearest the player and fires; 200 and 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy classes 1, 2 and 4 when the partner is weak (risk class 2; the plan table D_00839BA0
   picks it). Runs every frame while the partner fights such an enemy (from Partner_RunFightThink). You see it fire
   a little, then back off to a middle distance. It first sets a minimum time of 180 sixtieths of a second (3
   seconds) and no time limit.
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); else by chance, with other odds when the enemy faces the partner: move
   about (200), fire (50) or aim and wait (60).
   The tasks: 50, 150 and 160 become 51 (a one-in-three chance: keep firing) or 52 (back off to the enemy's middle
   distance); 60 aims, waits for reach and fires 1 to 3 times; 100 walks up to the enemy nearest the player and
   fires; 200 and 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* The fallback fight plan, column 3 of every enemy class (risk score 200 or more, or below 0). Runs every frame
   while the partner fights (from Partner_RunFightThink). Piece 1: task 100 (help) when the player is held by an
   enemy (the player's action 5), else task 200 (move about). It first sets a minimum time of 180 sixtieths of a
   second (3 seconds) and no time limit. You see the partner keep away from the enemy.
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

/* A fight plan for enemy classes 2 and 4 when the partner is middling (risk class 1; the plan table D_00839BA0
   picks it). Runs every frame while the partner fights such an enemy (from Partner_RunFightThink).
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; else by chance,
   with other odds when the enemy faces the partner: move about (200), fire (50) or aim and wait (60). When that last
   picked 50 or 60, the plan still moves about (200) when the enemy is after the partner (it has the partner as its
   target) and was in the near danger band when the fight began. You see the partner back away from an enemy coming
   for it.
   The tasks: 50 keeps firing and also stops when the item in hand changes or the enemy is hurt or knocked down;
   150 keeps firing; 160 fires 1 to 3 times; 60 aims, waits for reach and fires 1 to 3 times; 100 walks up to the
   enemy nearest the player and fires; 200 and 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* The fight plan for enemy class 3, at every risk class but the fallback (the plan table D_00839BA0 uses it three
   times). Runs every frame while the partner fights such an enemy (from Partner_RunFightThink).
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; else by chance:
   move about (200), fire (50) or aim and wait (60).
   The tasks: 50 keeps near the player: when the partner was beside the player or going to the player before the
   fight, it walks to the player (50%), moves about (40%) or switches to task 160 (10%); after any other goal it walks
   to a doorway into another room; 150 keeps firing; 160 fires 1 to 3 times;
   60 aims, waits for reach and fires 1 to 3 times; 100 walks up to the enemy nearest the player and fires; 200 and
   210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 5 when the partner is strong (risk class 0; the plan table D_00839BA0 picks it).
   Runs every frame while the partner fights such an enemy (from Partner_RunFightThink).
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; else by chance:
   move about (200), fire (50) or aim and wait (60).
   The tasks: 50, 150 and 160 fire or keep a distance by where the enemy is and whether it faces the partner: in
   reach with the enemy looking away or far off, fire 1 to 3 times; in reach otherwise, back off to the middle
   distance; out of reach with the enemy looking away or far off, walk up and fire; else back off to the far
   distance; 60 aims, waits for reach and fires 1 to 3
   times; 100 walks up to the enemy nearest the player and fires; 200 and 210 move about. The plan ends when its
   task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 5 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it).
   The same choices and tasks as the strong plan for class 5 (run_policy_cat5_bucket0), with this column's chances
   in the plan-chance table. Runs every frame while the partner fights such an enemy (from Partner_RunFightThink).
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; else by chance:
   move about (200), fire (50) or aim and wait (60).
   The tasks: 50, 150 and 160 fire or keep a distance by where the enemy is and whether it faces the partner; 60
   aims, waits for reach and fires 1 to 3 times; 100 walks up to the enemy nearest the player and fires; 200 and 210
   move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 5 when the partner is weak (risk class 2; the plan table D_00839BA0 picks it). Runs
   every frame while the partner fights such an enemy (from Partner_RunFightThink). It first sets a minimum time of
   180 sixtieths of a second (3 seconds) and no time limit.
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); by chance, move about (200). Otherwise it picks by the danger band the
   fight began with (near or middle, or far) and whether the enemy is in the weapon's reach:
     near or middle, in reach: task 50 (fire) or 51 (back off to the middle distance), half each;
     near or middle, out of reach: task 52 (walk up until in reach) one time in four, else 51;
     far, in reach: task 52;   far, out of reach: task 53 (back off to the middle distance).
   The tasks: 50, 150 and 160 fire (3 times with a gun that takes rounds, else once); 51 and 53 back off to the
   middle distance; 52 walks up until in reach; 60 aims, waits for reach and fires 1 to 3 times; 100 walks up to the
   enemy nearest the player and fires; 200 and 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 6 when the partner is strong (risk class 0; the plan table D_00839BA0 picks it).
   Runs every frame while the partner fights such an enemy (from Partner_RunFightThink).
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; then by chance
   move about (200), or fire (50) or aim and wait (60). When that last picked 50 or 60, the plan still moves about
   (200) when the partner stands more than 50 game units above the enemy, unless it holds a gun with rounds left and
   the enemy is in reach (select_vertical_fallback_task).
   The tasks: 50, 150 and 160 pick by the weapon and the danger band the fight began with: with a gun that takes
   rounds, walk to the near distance when the enemy was near, else mostly walk up and fire 1 to 3 times; with any
   other weapon, walk up and fire, or back off to the middle distance, or stand still for 3 seconds; 60 aims, waits for
   reach and fires 1 to 3 times; 100 walks up to the enemy nearest the player and fires; 200 and 210 move about.
   The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 6 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it).
   The same choices as the strong plan for class 6 (run_policy_cat6_bucket0). Runs every frame while the partner
   fights such an enemy (from Partner_RunFightThink).
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); the enemy knocked down: task 210, 150 or 160 by chance; then by chance
   move about (200), or fire (50) or aim and wait (60); when that picked 50 or 60, the plan still moves about while
   the partner stands more than 50 game units above the enemy (select_vertical_fallback_task).
   The tasks: 50, 150 and 160 pick by the weapon and the danger band, with other chances than the strong plan's,
   and may walk up and fire once first; 60 aims, waits for reach and fires 1 to 3 times; 100 walks up to the enemy
   nearest the player and fires; 200 and 210 move about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* A fight plan for enemy class 6 when the partner is weak (risk class 2; the plan table D_00839BA0 picks it). Runs
   every frame while the partner fights such an enemy (from Partner_RunFightThink). It first sets a minimum time of
   180 sixtieths of a second (3 seconds) and no time limit.
   Piece 1 chooses the task, the first that applies: a used-up item in hand: move about (task 200); the player held
   by an enemy: help (task 100, by chance); then by chance move about (200), or fire (50) or aim and wait (60); when
   that picked 50 or 60, the plan still moves about while the partner stands more than 50 game units above the enemy
   (select_vertical_fallback_task).
   The tasks: 50, 150 and 160 pick by the weapon and the danger band, as in the strong plan for class 6; 60 aims,
   waits for reach and fires 1 to 3 times; 100 walks up to the enemy nearest the player and fires; 200 and 210 move
   about. The plan ends when its task ends.
   Name: worked out from what it does (the plan's enemy class and column).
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

/* Before a fight plan starts: clears the fight's marks (aiFlags, and the four bytes from unk104C kept for the
   fight), puts on mark 1 ("had an item") when the partner holds one, and keeps the item's rank
   (get_item_priority_no_actor) in unk104C[5], so a task can stop when the item changes (event 0x2000) or is gone
   (event 0x8000). Partner_RunFightThink calls it once a fight's plan is chosen.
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

/* Every frame of a fight plan: puts on the "target changed" mark (the 2 in aiFlags) when the most dangerous enemy
   is no longer the one the partner watches, or there is none. The plan's tasks then stop and a new plan is chosen:
   you see the partner turn to the new threat. Partner_RunFightThink calls it each frame of step 3.
   Name: worked out from what it does.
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

/* The partner's risk score for choosing a fight plan (a count of points with no unit; higher is safer): health
   level 50, 30, 0 or -30 points (levels 0 to 3), virus level 10, 0, -10 or -20, bleeding (status bit 2) -50,
   poisoned (status bit 1) -10, plus the item in hand's points (get_single_item_signed_policy_score).
   Partner_RunFightThink calls it when it chooses a plan. Name: worked out from what it does.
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

/* The partner's risk class from its score n, by its character's three limits (the limit tables D_00839B20,
   D_00839B24 and D_00839B28; for character 0: 200, 61, 31). For character 0: 0 to 30 points is weak (2); 31 to 60
   middling (1); 61 to 199 strong (0); 200 or more gives the fallback plan (3). A score below 0 also gives the
   fallback: the comparison reads the score as a whole number with no sign, so a negative one looks huge.
   Partner_RunFightThink calls it when it chooses a plan. Name: worked out from what it does.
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

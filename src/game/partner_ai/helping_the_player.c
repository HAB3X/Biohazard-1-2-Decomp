// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > helping_the_player.c */
/* SINGLE.BIN, the computer-controlled partners offline: items between a partner and the player. You see a partner
   take an item you hold out to it, hold an item out to you, and Cindy heal you with a herb.

   Goals (thinking steps, choosing_a_goal.c's list): 11 Partner_TakeOfferedItem, 12 (File 1)
   run_owned_item_reference_goal, 15 run_char_reference_item_goal. Moving steps: 8 request_reference_facing_669340
   (take the item), 9 request_reference_facing_669270 (hold an item out), 10 run_single_reference_request_6694c0
   (use an item on the player). The player is gPlayers[0]; within reach is 80 game units. Times at 30 frames a second.
   The goal masks are test_single_actor_goal_interruption_mask's (choosing_a_goal.c): numbers whose yes-or-no bits
   each stand for one event that stops the goal.
   The numbers in three moving steps' names (669340, 669270, 6694c0) are left over from an earlier label list; no
   function in either game sits at those addresses. Motion kinds named here: 0x15 holding an item out to someone, 9
   taking an item, 0x12 using an item on someone.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "game_partner_ai_decls.h"
#include "enums/condition.h"
#include "enums/character.h"

void Char_UseItemOnCharacter(DrawObjFull *obj, DrawObjFull *other, u8 item);

/* Goal 11's thinking step: take the item the player holds out (the player in motion kind 0x15, item wantItem). You
   see the partner come to you and take it. Runs every frame while goal 11 is on.
     part 0: a 10-second limit; mark the offer as being answered (the "offered" mark unk1080 goes to 2); walk to the
             player (moving step 2), or
             within reach go on at once;
     part 1: within reach (or at the route's end): when it has room (admit_single_inventory_item), take it (moving
             step 8) once not busy; with no room, stand and give up after half a second (part 4);
     part 2: wait for the taking motion (kind 9) to start, then run on into part 3;
     part 3: when it has ended: look over its items (requests 1, 2, 4, 8; answers 1 when that started something),
             then end the goal.
   It ends when the player stops holding the item out, on the 10-second limit, on stop mask 0x99E (the urgent stops
   and changes in health, virus, enemies seen or danger band), or when the player leaves the room.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_TakeOfferedItem(DrawObjFull *obj) {
    s32 quit = 0;
    DrawObjFull *p = &gPlayers[0];
    f32 dist = gCharRelations[obj->kind][gPlayers[0].kind].dist;
    F3 pos;

    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkTimer[0] = 300;
        obj->unk1080 = 2;
        if (dist <= 80.0f) {
            obj->thinkStep[0]++;
            goto near;
        }
        obj->thinkStep[0]++;
        pos = *(F3 *)p->pos;
        if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
            Partner_SetGoal(obj, 0);
            return 0;
        }
        Partner_SetAction(obj, 2);
        break;
    case 1:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
        if (dist <= 80.0f || (obj->navResult == 1 && obj->aiStep == 0)) {
        near:
            if (p->motionKind == 0x15) {
                obj->itemFound = admit_single_inventory_item(obj, (u8)obj->wantItem, &obj->itemPlace);
                if (obj->itemFound != 0) {
                    if (!Partner_IsBusy(obj)) {
                        obj->thinkStep[0]++;
                        Partner_SetAction(obj, 8);
                    }
                } else {
                    obj->thinkStep[0] = 4;
                    obj->thinkTimer[0] = 0xF;
                    Partner_SetAction(obj, 0);
                }
            }
        }
        if (p->motionKind != 0x15) {
            quit = 1;
        }
        break;
    case 2:
        if (obj->motionKind != 9) {
            break;
        }
        obj->thinkStep[0]++;
        /* no break: the next piece runs at once, in the same frame */
    case 3:
        if (obj->motionKind != 9 && obj->aiStep == 0) {
            obj->inventoryEvents = 0xF;
            if (Partner_ServiceInventoryEvents(obj)) {
                return 1;
            }
            quit = 1;
        }
        break;
    case 4:
        break;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0x99E)) {
        quit = 1;
    }
    if (obj->thinkTimer[0] == 0) {
        quit = 1;
    } else {
        obj->thinkTimer[0]--;
    }
    if (p->room != obj->room) {
        quit = 1;
    }
    if (quit) {
        if (obj->unk1080 != 2) {
            obj->unk1080 = 2;
        }
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Goal 12's thinking step in File 1: bring the player an item (the one kept at unk108C[0]) and hold it out. You see
   the partner come
   to you and offer the item. Runs every frame while goal 12 is on.
     part 0: a 5-second offer (150 frames); within reach hold the item out (moving step 9, part 2); else walk (part 1);
     part 1: within reach and not busy, hold it out (part 2); a route that ended short ends the goal;
     part 2: wait for the holding-out motion (kind 0x15), then run on into part 3;
     part 3: count the 5 seconds, then stop holding out (moving step 9's part 2) and run on into part 4;
     part 4: once it stands again, look over its items (requests 1, 2, 4, 8; answers 1 when that started
             something), then end the goal.
   It stops (putting the item away first when it holds it out) on stop mask 0x986 (the urgent stops and changes in
   health or virus), when the player is busy, in another room, or when the item is no longer the partner's.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 uses run_partner_bring_item_step (helping_the_player_f2.c) for goal 12.
   Games: File 1 only.
   Versions: Japanese. */
s32 run_owned_item_reference_goal(DrawObjFull *obj) {
    s32 stop = 0;
    DrawObjFull *p = gPlayers;
    f32 dist = gCharRelations[obj->kind][gPlayers[0].kind].dist;
    F3 pos;

    /* The timer that started this goal is spent. Then the reasons to stop. */
    obj->unk108A = 0;
    if (test_single_actor_goal_interruption_mask(obj, 0x986)) {
        stop = 1;
    }
    if (Partner_OtherIsBusy((s32)obj, p)) {
        stop = 1;
    }
    if (p->room != obj->room) {
        stop = 1;
    }
    if ((u8)Char_GetItemPlace(obj, obj->unk108C[0]) == 0xFF) {
        stop = 1;
    }
    if (stop) {
        if (obj->motionKind == 0x15) {
            obj->thinkStep[0] = 4;
            if (obj->aiStep == 9) {
                obj->moveSubStep[0] = 2;
            }
        } else {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
    }
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkTimer[0] = 0x96;
        if (dist <= 80.0f) {
            obj->thinkStep[0] = 2;
            Partner_SetAction(obj, 9);
        } else {
            obj->thinkStep[0]++;
            pos = *(F3 *)p->pos;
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
        if (dist <= 80.0f) {
            if (!Partner_IsBusy(obj)) {
                obj->thinkStep[0]++;
                Partner_SetAction(obj, 9);
            }
        } else if (obj->navResult == 1 && obj->aiStep == 0) {
            Partner_SetGoal(obj, 0);
        }
        break;
    case 2:
        if (obj->motionKind != 0x15) {
            break;
        }
        obj->thinkStep[0]++;
        /* no break: the next piece runs at once, in the same frame */
    case 3:
        if (obj->thinkTimer[0] == 0) {
            obj->thinkStep[0]++;
            obj->moveSubStep[0] = 2;
        } else {
            obj->thinkTimer[0]--;
        }
        /* no break: the next piece runs at once, in the same frame */
    case 4:
        if (obj->motionKind != 0x15 && obj->aiStep == 0) {
            obj->inventoryEvents = 0xF;
            if (Partner_ServiceInventoryEvents(obj)) {
                return 1;
            }
            Partner_SetGoal(obj, 0);
        }
        break;
    }
    return 0;
}

/* Moving step 8: the partner takes the item the player holds out (wantItem). You see it turn to you and take it.
   Runs every frame while the step is on.
     part 0: turn to the player; facing (within a quarter turn), start taking it (Char_StartPickUp answers 0);
     part 1: once the item is no longer the player's, call situation 11, its thanks (only for item numbers under
             10000);
     part 2: stand (moving step 0) when the taking motion (kind 9) ends.
   It walks, not runs, all the while.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_reference_facing_669340(DrawObjFull *obj) {
    DrawObjFull *p = gPlayers;
    s32 r = -1;
    ItemSlot *e;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->wantHeading = get_yaw_between_points(obj->pos, p->pos);
        r = Partner_PickHeading(obj, -2);
        if ((u16)((u16)((u16)obj->rot[1] - obj->wantHeading) + 0x4000) < 0x8000) {
            r = -1;
            if (Char_StartPickUp(obj, obj->wantItem) == 0) {
                obj->moveSubStep[0]++;
            }
        }
        break;
    case 1:
        e = &gRoomItems[obj->wantItem];
        if ((u16)e->owner != p->kind + 1) {
            obj->moveSubStep[0]++;
            if (e->itemId < 10000) {
                Partner_QueueAdLib(obj, 0xB);
            }
        }
        break;
    case 2:
        if (obj->motionKind != 9) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
    obj->unkFF2[0] = 0;
    apply_actor_steering_flags(obj, r);
}

/* Which herb Cindy would use on the player: the Green+Red mix (item 0x131) in place 28 of her herb case (her extra
   item places) when the player is in danger, not dying, with health above 0 and under the healing share (the table
   D_006E6EE4, in per cent of the maximum health); else, when the player is poisoned (status bit 1), the first Blue
   Herb (item 0x12D) in places 10 to 18 of her case. Answers 1 and writes the herb into `item`, or answers 0 (also for
   every other character). Asked by Partner_ChooseGoal (goal 15) and every frame of goal 15's walk.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 answers 0 while Cindy has dropped her items (flag 0x2000000, which Char_DropHeldItems
   puts on) or has her File 2 mark 0x100 (in the marks at 0x10BA, "no healing"; what puts that on is not known
   yet).
   Games: Both games.
   Versions: Japanese. */
s8 Partner_PickHealingItem(DrawObjFull *obj, DrawObjFull *player, u8 *item) {
    u8 *slots;
    f32 lim;
    u8 k;
    s32 i;
    u8 sel;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 0x100 */
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 0x100) {
        return 0;
    }
#endif
    if (obj->character != CHARACTER_CINDY) {
        return 0;
    }
    slots = obj->extraItems;
    lim = player->maxHp * D_006E6EE4[0] / 100.0f;
    if (!(player->status & 8) && player->condition == CONDITION_DANGER && player->hp > 0 &&
        player->hp < lim) {
        k = slots[0x1C];
        if (k != 0 && gRoomItems[k].active != 0 && gRoomItems[k].itemId == 0x131) {
            *item = k;
            return 1;
        }
    }
    if (player->status & 1) {
        sel = 0;
        for (i = 0; i < 9; i++) {
            k = slots[0xA + i];
            if (k != 0 && gRoomItems[k].active != 0 && gRoomItems[k].itemId == 0x12D) {
                sel = k;
                break;
            }
        }
        if (sel != 0 && gRoomItems[sel].itemId == 0x12D) {
            *item = sel;
            return 1;
        }
    }
    return 0;
}

/* Moving step 9: the partner holds an item (the one kept at unk108C[0]) out to the player. You see it turn to you and
   offer it. Part 0 turns to the player and starts the holding-out action (admit_item_action_24_and_put_away_hand,
   the item action that puts the hand item away and holds this one out) until its motion kind is 0x15; part 1 holds
   it (the goal moves it on); part 2 presses the run button and stands (moving step 0) once the holding-out motion
   ends. Runs every frame while the step is on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_reference_facing_669270(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];

    obj->unkFF2[0] = 0;
    switch (obj->moveSubStep[0]) {
    case 0:
        admit_item_action_24_and_put_away_hand(obj, obj->unk108C[0]);
        if (obj->motionKind == 0x15) {
            obj->moveSubStep[0]++;
        }
        obj->wantHeading = get_yaw_between_points(obj->pos, me->pos);
        /* no break: part 1 does nothing */
    case 1:
        break;
    case 2:
        obj->unkFF2[0] = 1;
        if (obj->motionKind != 0x15) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
    apply_actor_steering_flags(obj, -1);
}

/* Moving step 10: the partner uses its item (wantItem) on the player. You see Cindy turn to you and use a herb on
   you, and call situation 12. Part 0 starts the use (Char_UseItemOnCharacter) until its motion kind is 0x12; part 1
   waits for goal 15 to move on. Runs every frame while the step is on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_single_reference_request_6694c0(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];

    obj->unkFF2[0] = 0;
    switch (obj->moveSubStep[0]) {
    case 0:
        Char_UseItemOnCharacter(obj, me, obj->wantItem);
        if (obj->motionKind == 0x12) {
            obj->moveSubStep[0]++;
            Partner_QueueAdLib(obj, 0xC);
        }
        obj->wantHeading = get_yaw_between_points(obj->pos, me->pos);
        /* no break: part 1 does nothing */
    case 1:
        break;
    }
    apply_actor_steering_flags(obj, -1);
}

/* Goal 15's thinking step: Cindy takes the player a herb and uses it on them. You see her come to you and heal you.
   Runs every frame while goal 15 is on.
     part 0: a 10-second limit; within reach use the herb (moving step 10, part 2); else walk to the player (part 1);
     part 1: while a herb still suits the player (Partner_PickHealingItem), follow the route; within reach and not
             busy, use it (part 2); a route that ended short ends the goal;
     part 2: count the 10 seconds, then move on (part 3); it runs on into part 3 every frame;
     part 3: once the use motion (kind 0x12) is over, look over its items (requests 1, 2, 4, 8; answers 1 when that
             started something), then end the goal.
   It ends at once on stop mask 0xF86 (the urgent stops and changes in health, virus or enemies seen), when the
   player is busy or in another room.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 run_char_reference_item_goal(DrawObjFull *obj) {
    s32 quit = 0;
    DrawObjFull *p = &gPlayers[0];
    f32 dist = gCharRelations[obj->kind][gPlayers[0].kind].dist;
    F3 pos;
    u8 item;

    if (test_single_actor_goal_interruption_mask(obj, 0xF86)) {
        quit = 1;
    }
    if (Partner_OtherIsBusy((s32)obj, p)) {
        quit = 1;
    }
    if (p->room != obj->room) {
        quit = 1;
    }
    if (quit) {
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
        return 0;
    }
    quit = 0;
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkTimer[0] = 300;
        if (dist <= 80.0f) {
            obj->thinkStep[0] = 2;
            Partner_SetAction(obj, 0xA);
        } else {
            obj->thinkStep[0]++;
            pos = *(F3 *)p->pos;
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                Partner_SetGoal(obj, 0);
                return 0;
            }
            Partner_SetAction(obj, 2);
        }
        break;
    case 1:
        if (Partner_PickHealingItem(obj, p, &item) == 0) {
            quit = 1;
            break;
        }
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            if (!Partner_IsBusy(obj)) {
                obj->thinkStep[0]++;
                Partner_SetAction(obj, 0xA);
            }
        } else if (obj->navResult == 1 && obj->aiStep == 0) {
            Partner_SetGoal(obj, 0);
        }
        break;
    case 2:
        if (obj->thinkTimer[0] == 0) {
            obj->thinkStep[0]++;
            obj->moveSubStep[0]++;
        } else {
            obj->thinkTimer[0]--;
        }
        /* no break: the next piece runs at once, in the same frame */
    case 3:
        if (obj->motionKind != 0x12) {
            obj->inventoryEvents = 0xF;
            if (Partner_ServiceInventoryEvents(obj)) {
                return 1;
            }
            quit = 1;
        }
        break;
    }
    if (quit) {
        Partner_SetAction(obj, 0);
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

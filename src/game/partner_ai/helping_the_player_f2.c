/* FILE 2 ONLY | game > partner ai > helping_the_player_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partners offline: which of its items a partner brings the player,
   what it does with a medicine the player gives it, and goal 12 (bring the player an item). You see a partner come
   to you and hold out a herb, ammunition or a weapon.

   The lead player is the human player, gPlayers[0]. Times at 30 frames a second; distances in game units.

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"
#include "game_partner_ai_decls.h"
#include "helping_the_player_f2_decls.h"
#include "enums/condition.h"
#include "enums/character.h"

s32 Partner_OtherIsBusy(DrawObjFull *o, DrawObjFull *other);

/* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the function answers a
   one-byte number; this file reads it as a full number and cuts it to a byte itself, as the original does. */
s32 Partner_FindReloadItem(DrawObjFull *o, u8 item);
extern s32 (*D_0083A1D0[])(DrawObjFull *o, u8 *slots, s32 n);

/* Which of the n items in slots the partner brings the player, in this order (each pick the best-ranked for the
   player: a lower get_single_inventory_priority_byte is better):
     1. George and Cindy only: when the player is in danger (not dying, health above 0 and under the healing share,
        the table D_00728774, in per cent), a healing item (Green Herb, the four Green mixes, items 0x12F to 0x132,
        Green+Red+Blue, First Aid Spray, Recovery Medicine); when the player is poisoned (status bit 1), Blue Herb,
        Green+Red+Blue or Antidote; when the partner itself is bleeding (status bit 2), the Hemostat or First Aid
        Spray;
     2. rounds for a weapon the player carries (a weapon: item flag 1) and has no rounds for
        (Partner_FindReloadItem);
     3. its character's three item rules, in its order (the rule-order table D_007EFFE0 picks from the rule table
        D_0083A1D0, picking_up_items.c: 2 the best weapon, 3 the best medicine, 4 the best ammunition): Kevin and
        Alyssa 2, 4, 3; Mark and David 4, 2, 3; Jim and Yoko 4, 3, 2; George and Cindy 3, 4, 2;
     4. the best item with item flag 0x10 (what that flag marks is not known yet).
   Answers the item, or 0. Asked by choose_partner_item_to_load (using_items_f2.c) when the partner's level with the
   player (its inDanger byte, File 2) is 2.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the four Green mixes
   are tested as one range, as the original does; two separate tests would build an extra step.
   Games: File 2 only.
   Versions: Japanese. */
u8 choose_partner_item_for_lead(DrawObjFull *o, u8 *slots, s32 n) {
    u8 best = 0xFF;
    s32 at;
    s32 i;
    DrawObjFull *lead = gPlayers;
    f32 low;
    u8 v;
    u8 r;
    u8 own[8];
    ChoiceOrder order;
    s32 m;

    if (o->character == CHARACTER_GEORGE || o->character == CHARACTER_CINDY) {
        low = (f32)lead->maxHp * D_00728774[0] / 100.0f;
        if (!(lead->status & 8) && lead->condition == CONDITION_DANGER && lead->hp > 0 && (f32)lead->hp < low) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (gRoomItems[slots[i]].itemId == 0x12C ||
                                      (u32)(gRoomItems[slots[i]].itemId - 0x12F) <= 3 ||
                                      gRoomItems[slots[i]].itemId == 0x134 || gRoomItems[slots[i]].itemId == 0x136 ||
                                      gRoomItems[slots[i]].itemId == 0x135)) {
                    v = get_single_inventory_priority_byte(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
        if (lead->status & 1) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (gRoomItems[slots[i]].itemId == 0x12D || gRoomItems[slots[i]].itemId == 0x134 ||
                                      gRoomItems[slots[i]].itemId == 0x13A)) {
                    v = get_single_inventory_priority_byte(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
        if (o->status & 2) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (gRoomItems[slots[i]].itemId == 0x137 || gRoomItems[slots[i]].itemId == 0x135)) {
                    v = get_single_inventory_priority_byte(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
    }
    m = flatten_single_actor_carried_item_ids(lead, own, 8);
    for (i = 0; i < m; i++) {
        if (own[i] > 0 && ItemSlot_TestFlags(own[i], 1) && !(u8)Partner_FindReloadItem(lead, own[i]) &&
            (r = Partner_FindReloadItem(o, own[i])) != 0) {
            return r;
        }
    }
    order = D_007EFFE0;
    for (i = 0; i < 3; i++) {
        r = D_0083A1D0[order.v[o->character][i]](o, slots, n);
        if (r != 0) {
            return r;
        }
    }
    for (at = -1, i = 0; i < n; i++) {
        if (slots[i] != 0 && ItemSlot_TestFlags(slots[i], 0x10)) {
            v = get_single_inventory_priority_byte(lead, slots[i]);
            if (v < best) {
                best = v;
                at = i;
            }
        }
    }
    if (at >= 0) {
        return slots[at];
    }
    return 0;
}

/* What the partner does with a medicine it is given (picking_up_items.c): Recovery Medicine (0x136), Hemostat
   (0x137), Antidote (0x13A) or Antivirus (0x13C). Answers 1 to load it into the capsule shooter put in *out, 0 to use
   it on itself. The shooter (items 15 to 18, blue, red, green, white): an empty one at once, else one of the
   medicine's own colour, else any other. Who needs it: the player (health at or under 60 per cent, bleeding,
   poisoned, virus over 30 per cent of what kills) and the partner (the same, virus over 50 per cent). It uses it on
   itself (0) when there is no shooter, when only it needs the medicine, and, for a red or green shooter of the
   medicine's colour, whenever it needs it.
   The medicine's number is the item's number; the shooter goes into `out`.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 pick_partner_item_for_request(DrawObjFull *o, u8 item, u8 *out) {
    u8 r = 0;
    u8 state = 3;
    u8 need = 0;
    u16 kind;
    u8 slots[8];
    s32 n;
    s32 i;
    s32 want;
    DrawObjFull *lead;
    u8 slot;
    ItemSlot *e;
    u16 id;

    /* Its shooter colour, and who needs it (a number with yes-or-no parts: 1 the player, 2 the partner). */
    switch (*(u16 *)gRoomItemId[item]) {
    case 0x136:
        kind = 0xF;
        lead = gPlayers;
        if ((f32)lead->hp / (f32)lead->maxHp <= 0.6f) {
            need |= 1;
        }
        if ((f32)o->hp / (f32)o->maxHp <= 0.6f) {
            need |= 2;
        }
        break;
    case 0x137:
        kind = 0x10;
        if (gPlayers[0].status & 2) {
            need |= 1;
        }
        if (o->status & 2) {
            need |= 2;
        }
        break;
    case 0x13A:
        kind = 0x11;
        if (gPlayers[0].status & 1) {
            need |= 1;
        }
        if (o->status & 1) {
            need |= 2;
        }
        break;
    case 0x13C:
        kind = 0x12;
        if (!((f32)(u32)gPlayers[0].virus / (f32)(u32)gVirusMax[gPlayers[0].character] <= 0.3f)) {
            need |= 1;
        }
        if (!((f32)(u32)o->virus / (f32)(u32)gVirusMax[o->character] <= 0.5f)) {
            need |= 2;
        }
        break;
    }
    /* The shooter to load: state 0 an empty one, 1 the medicine's colour, 2 another, 3 none. */
    n = flatten_single_actor_carried_item_ids(o, slots, 8);
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the original cuts
       the item's kind to a two-byte number once, here, and keeps that copy. */
    want = kind;
    for (i = 0; i < n; i++) {
        /* @bug: tests the first slot instead of slot i. */
        if (slots[0] != 0) {
            slot = slots[i];
            e = &gRoomItems[slot];
            id = e->itemId;
            if (id >= 0xF && id <= 0x12) {
                if (e->count == 0) {
                    *out = slot;
                    state = 0;
                    break;
                } else if (state > 1 && want == id) {
                    *out = slot;
                    state = 1;
                } else if (state > 2 && want != id) {
                    *out = slot;
                    state = 2;
                }
            }
        }
    }
    /* Load it (1) unless the partner should use it itself (0). */
    switch (state) {
    case 0:
        if (need == 2) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    case 1:
        switch (*(u16 *)gRoomItemId[*out]) {
        case 0xF:
            if (need == 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x10:
            if (need & 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x11:
            if (need & 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x12:
            if (need == 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        }
        break;
    case 2:
        if (need == 2) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    }
    return r;
}

/* A computer-run partner brings the lead player an item.

   What the player sees: the partner calls out, walks over to you, stops beside you and holds the item out. If you
   have walked off it follows to where you were. It gives up if you are busy, in another room, or the item is gone.
   When the game runs it: once a frame while goal 12 ("bring the player an item") is the partner's goal.
   In: o, the partner. The item is the one kept at unk108C[0] (choose_partner_item_to_load picked it). The "lead"
   is the human player (gPlayers[0]).
   Out: 1 when looking over its items (at the end) started something this frame, otherwise 0.

   The pieces, by the number in o->thinkStep[0]:
        0  call out (runs straight on into piece 1)
        1  if the lead is within 200 units, go to the hand-over; if not, set off towards the lead
        2  walk; on arriving, if the lead has moved away, set off to where the lead stood
        3  walk there; if still not near, try again from piece 1 once, then give up
        4  wait for the holding-out motion to begin (runs straight on into 5 when it has)
        5  hold it out for up to 5 seconds (150 frames; runs straight on into 6)
        6  when the motion is over, look over its items and end
   Name: worked out from what it does.
   How the games differ: File 1's goal 12 is run_owned_item_reference_goal (helping_the_player.c).

   Games: File 2 only.
   Versions: Japanese. */
s32 run_partner_bring_item_step(DrawObjFull *o) {
    s32 wait = 0; /* 1 when something stops the partner from going on this frame */
    DrawObjFull *lead = gPlayers; /* the lead player */
    f32 dist = gCharRelations[o->kind][lead->kind].dist; /* how far the partner is from the lead */
    Vec3 pos; /* a place to walk to */
    s32 place; /* which of the room's standing places that is */

    o->unk108A = 0; /* the timer that can start goal 12 is spent */
    /* No new chance roll for goal 12 for 2 to 4 minutes (Partner_ChooseGoal waits for this no-roll timer,
       f2_unk_10B2, to run out). */
    o->f2_unk_10B2 = WAIT_FRAMES(7200, 7200);
    /* Five things stop the partner. One: an event in stop mask 0x986 (test_single_actor_goal_interruption_mask: it
       is dying or held up by a helper, it is being hurt or held (status bit 0x400), or the player's or its own health
       or virus changed). */
    if (test_single_actor_goal_interruption_mask(o, 0x986)) {
        wait = 1;
    }
    /* Two: the partner itself is going through a door or turning on the spot (motion kinds 0x21 to 0x24, set by the
       door-entering and turning steps). */
    switch (o->motionKind) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        wait = 1;
        break;
    }
    /* Three: the lead is busy. */
    if (Partner_OtherIsBusy(o, lead)) {
        wait = 1;
    }
    /* Four: the lead is in another room. */
    if (lead->room != o->room) {
        wait = 1;
    }
    /* Five: the partner no longer has the item (the look-up answers 0xFF for "not there"; the function has no name
       yet). */
    if ((u8)func_005C5EC0(o, o->unk108C[0]) == 0xFF) {
        wait = 1;
    }
    /* Stopped. If it already holds the item out (motion kind 0x15), let that end: jump to piece 5, and end moving
       step 9's holding out. If not, drop the goal altogether. */
    if (wait) {
        if (o->motionKind == 0x15) {
            o->thinkStep[0] = 5;
            if (o->aiStep == 9) {
                o->moveSubStep[0] = 2;
            }
        } else {
            Partner_SetAction(o, 0);
            Partner_SetGoal(o, 0);
            return 0;
        }
    }
    switch (o->thinkStep[0]) {
    case 0:
        /* Piece 0: allow one retry (thinkTimer) and call situation 0xE (an ad-lib, by chance). */
        o->thinkTimer[0] = 1;
        Partner_QueueAdLib(o, 0xE);
    case 1:
        /* No "break" above: straight on into piece 1. Near enough (200 units): hold the item out, moving step 9. */
        if (dist <= 200.0f) {
            o->thinkStep[0] = 4;
            Partner_SetAction(o, 9);
        } else {
            /* Too far: remember where the lead stands now, find the room's standing place nearest to the lead, and set
               off for it (moving step 2). If there is no such place, or no way to it, give up the goal. */
            o->thinkStep[0]++;
            pos = *(Vec3 *)lead->pos;
            D_008055E0[o->kind] = pos;
            place = (s8)select_position_node_query_mode(lead, &pos.x, 1);
            if (place == -1) {
                Partner_SetGoal(o, 0);
                return 0;
            }
            copy_single_room_node_xyz(&pos.x, lead->room, place);
            if (set_single_actor_navigation_destination(o, &pos.x, lead->room) == -1) {
                Partner_SetGoal(o, 0);
                return 0;
            }
            Partner_SetAction(o, 2);
        }
        break;
    case 2:
        /* Piece 2: walk one step. A negative answer is "cannot get there": give up. */
        o->navResult = advance_single_actor_navigation(o);
        if (o->navResult < 0) {
            Partner_SetAction(o, 0);
            Partner_SetGoal(o, 0);
            return 0;
        }
        /* Near the lead and not busy: hold the item out. */
        if (dist <= 200.0f) {
            if (!Partner_IsBusy(o)) {
                o->thinkStep[0] = 4;
                Partner_SetAction(o, 9);
            }
        /* At the route's end (navResult 1) but the lead is not near: set off for the spot where the lead stood. */
        } else if (o->navResult == 1 && o->aiStep == 0) {
            o->thinkStep[0]++;
            pos = D_008055E0[o->kind];
            if (set_single_actor_navigation_destination(o, &pos.x, lead->room) == -1) {
                Partner_SetGoal(o, 0);
                return 0;
            }
            Partner_SetAction(o, 2);
        }
        break;
    case 3:
        /* Piece 3: walk one step; give up if it cannot get there. */
        o->navResult = advance_single_actor_navigation(o);
        if (o->navResult < 0) {
            Partner_SetAction(o, 0);
            Partner_SetGoal(o, 0);
            return 0;
        }
        /* Near the lead and not busy: hold the item out. */
        if (dist <= 200.0f) {
            if (!Partner_IsBusy(o)) {
                o->thinkStep[0] = 4;
                Partner_SetAction(o, 9);
            }
        /* Arrived and the lead is still not near: with the retry left, start again from piece 1; without it, give up.
           */
        } else if (o->navResult == 1 && o->aiStep == 0) {
            if (o->thinkTimer[0] == 0) {
                Partner_SetGoal(o, 0);
            } else {
                o->thinkTimer[0]--;
                o->thinkStep[0] = 1;
            }
        }
        break;
    case 4:
        /* Piece 4: wait until the holding-out motion (0x15) has begun. */
        if (o->motionKind != 0x15) {
            break;
        }
        o->thinkTimer[0] = 150; /* then hold it out for 5 seconds */
        o->thinkStep[0]++;
    case 5:
        /* No "break" above: straight on into piece 5. When the 5 seconds are up, end the holding out. */
        if (o->thinkTimer[0] == 0) {
            o->thinkStep[0]++;
            o->moveSubStep[0] = 2;
        } else {
            o->thinkTimer[0]--;
        }
    case 6:
        /* No "break" above: straight on into piece 6. Once the motion is over and the partner stands, look over its
           items (requests 1, 2, 4, 8: pick up, look over, change weapon, reload). If that started something, answer
           1; if not, drop the goal. */
        if (o->motionKind != 0x15 && o->aiStep == 0) {
            o->inventoryEvents = 0xF;
            if (Partner_ServiceInventoryEvents(o)) {
                return 1;
            }
            Partner_SetGoal(o, 0);
        }
        break;
    }
    return 0;
}

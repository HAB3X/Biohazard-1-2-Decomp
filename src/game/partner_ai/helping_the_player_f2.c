/* FILE 2 ONLY | game > partner ai > helping_the_player_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: which of its items the lead player needs, and bringing
   it. */
#include "partner_ai_file2.h"
#include "game_partner_ai_decls.h"
#include "helping_the_player_f2_decls.h"
#include "enums/condition.h"
#include "enums/character.h"

s32 Partner_OtherIsBusy(DrawObjFull *o, DrawObjFull *other);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: both games' files have these
   return u8; this file reads the whole register and masks it itself. */
s32 Partner_FindReloadItem(DrawObjFull *o, u8 item);
extern s32 (*D_0083A1D0[])(DrawObjFull *o, u8 *slots, s32 n);

/* By the partner's character, the order to try the three item choices in. */

/* The item among slots the partner should pick for the lead: for characters 3 and 7 first by the lead's
   state (low health, status, the partner's status), then by what it can load, by the character's
   choices, and last by flag 0x10; 0 none.

   Written this way so it rebuilds the original exactly; the game plays the same. match: the range 0x12F-0x132 as one
   unsigned compare; two compares add an instruction. File 2 only.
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

/* For a lead's request item (0x136, 0x137, 0x13A, 0x13C), picks the partner's item among its 0xF-0x12
   (the one asked for first, an empty one at once) into *out; 1 when the item picked isn't needed.
   File 2 only. */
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
    n = flatten_single_actor_carried_item_ids(o, slots, 8);
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original masks kind to
       16 bits once here, into its own register. */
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

   What the player sees: the partner calls out, walks over to you, stops beside you and hands the item over. If you have
   walked off it follows to where you were. It gives up if you are busy, in another room, or the item is gone.
   When the game runs it: once a frame while "bring the item" is the partner's goal.
   In: o, the partner. The item is the one noted in o->unk108C[0]. The "lead" is the human player (gPlayers[0]).
   Out: 1 when the hand-over was done this frame, otherwise 0.

   The pieces, by the number in o->thinkStep[0]:
        0  call out (runs straight on into piece 1)
        1  if the lead is within 200 units, go to the hand-over; if not, set off towards the lead
        2  walk; on arriving, if the lead has moved away, set off to where the lead stood
        3  walk there; if still not near, try again from piece 1 once, then give up
        4  wait for the hand-over move to begin (runs straight on into 5 when it has)
        5  wait up to 150 frames (runs straight on into 6)
        6  when the move is over, hand the item over and end

   Games: File 2 only.
   Versions: Japanese. */
s32 run_partner_bring_item_step(DrawObjFull *o) {
    s32 wait = 0; /* 1 when something stops the partner from going on this frame */
    DrawObjFull *lead = gPlayers; /* the lead player */
    f32 dist = gCharRelations[o->kind][lead->kind].dist; /* how far the partner is from the lead */
    Vec3 pos; /* a place to walk to */
    s32 place; /* which of the room's standing places that is */

    o->unk108A = 0; /* clear a counter of the partner's (what it counts is not known yet) */
    /* Set a timer of the partner's to 7200 frames, half that at 30 frames a second (what it times is not known yet). */
    o->f2_unk_10B2 = WAIT_FRAMES(7200, 7200);
    /* Five things stop the partner. One: something in the list 0x986 has happened that should break off its thinking
       (the list's bits are not all named yet). */
    if (test_single_actor_goal_interruption_mask(o, 0x986)) {
        wait = 1;
    }
    /* Two: the partner itself is doing one of the things numbered 0x21 to 0x24 (what others see it doing; these four
       are not named yet). */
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
    /* Stopped. If the hand-over move (0x15) is already under way, let it finish: jump to piece 5, and end the moving
       step early if it is step 9. If not, drop the goal altogether. */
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
        /* Piece 0: allow one retry (thinkTimer) and say the line for this situation (ad-lib 0xE, by chance). */
        o->thinkTimer[0] = 1;
        Partner_QueueAdLib(o, 0xE);
    case 1:
        /* No "break" above: straight on into piece 1. Near enough (200 units): go to the hand-over, moving step 9. */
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
        /* Near the lead and not busy: go to the hand-over. */
        if (dist <= 200.0f) {
            if (!Partner_IsBusy(o)) {
                o->thinkStep[0] = 4;
                Partner_SetAction(o, 9);
            }
        /* Arrived (the answer 1: the animation has ended) but the lead is not near: set off for the spot where the
           lead stood. */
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
        /* Near the lead and not busy: go to the hand-over. */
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
        /* Piece 4: wait until the hand-over move (0x15) has begun. */
        if (o->motionKind != 0x15) {
            break;
        }
        o->thinkTimer[0] = 150; /* then allow it 150 frames */
        o->thinkStep[0]++;
    case 5:
        /* No "break" above: straight on into piece 5. When the 150 frames are up, end the moving step. */
        if (o->thinkTimer[0] == 0) {
            o->thinkStep[0]++;
            o->moveSubStep[0] = 2;
        } else {
            o->thinkTimer[0]--;
        }
    case 6:
        /* No "break" above: straight on into piece 6. Once the move is over and the moving step has ended, ask for
           every kind of hand-over (the four bits of 0xF) and carry one out. If one was done, answer 1; if none, drop
           the goal. */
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

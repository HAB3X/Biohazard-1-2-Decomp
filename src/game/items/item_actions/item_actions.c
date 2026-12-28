/* BOTH GAMES | game > items > item actions > item_actions.c */
/* The item screen's actions, and what happens when items change hands: the list of actions an item offers (use, equip,
   combine, give, drop ...), moving the screen's cursors, taking an item out of a character's slots, and swapping or
   removing a room item while telling the other players' machines.

   Words: an item slot is the item's place in the room's item list (gRoomItems); a character's four slots are
   o->items[0..3], and some characters have extra ones (o->extraItems: Yoko's rucksack, Cindy's herb case). gItemCursor
   is the item screen's state: [0] the chosen item (0-3), [1] the chosen action, [2] a two-way choice or the target
   character, [8..15] the chosen item's list of actions. A character's "item news" (o->itemEvents) is a set of yes/no
   notes its next update message carries to the other players' machines, so they copy what happened: 2 swapped an
   item, 0x40 put the hand item away, 0x800 an item left the room, 0x1000 used one item with another, 0x2000 dropped
   everything, 0x4000 took an item off a downed player's list. "NPC" is a computer-run person.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "enemy.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "engine_text_decls.h"
#include "game_items_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_items_room_items_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#include "item_actions_decls.h"
#include "ctrl_bits.h"

extern char D_0070E550[];
extern u8 gRoomItemId[];
extern u8 D_006D8AB0[][8];
extern u8 (*D_006D8B30[])(DrawObjFull *o, u8 *p);

void Char_SendUpdate(DrawObjFull *o, u8 kind);
ItemInfo *ItemSlot_GetInfo(u8 i);
s32 ItemSlot_GetClass(s32 i);       /* items.c takes a u8; the caller here passes the slot as it is */
void remove_first_position_record_id(u8 slot);

extern u32 gCtrlRepeat[][12]; /* the pads: the first word holds the direction bits */
extern u8 D_00389749[];      /* whether the action after each one exists */

#define PadDir(p) ((gCtrlRepeat[(u8)(p)][0] | ((gCtrlRepeat[(u8)(p)][0] & 0xF0000) >> 16)) & 0xF)
u8 *get_item_cell_text(void *s);
void set_item_message(void *src, s32 v);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
s32 Item_UsePickedSlot(DrawObjFull *o, u8 *slot);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 item);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
s32 Item_SwapHeldWithRoomItem(u8 item, u8 held);
void store_position_record(ItemPosition *rec);
void ItemSlot_RemoveActor(s32 i);
s8 Item_RemoveFromBankList(s8 index, s8 id);
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot);

/* The message that tells the player why an item cannot be used, copied into a text area the game keeps for it
   (D_0070E550): the second message for the Leech Man's item 0x3201 (a scenario's own item; the item list gives it no
   name), the first for every other.
   Out: the text.
   Runs when an item used on a character from the item screen fails (ItemScreen_UseOnCharacter).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
char *Item_CopyRejectionText(u8 slot) {
    strcpy(D_0070E550, get_item_use_rejection_text_unchecked(0));
    /* Code note: kept this way to rebuild the original exactly: a choice with one case lays out the jumps the way
       the original does; a plain "if" does not. */
    switch (*(u16 *)(gRoomItemId + slot * 60)) {
    case 0x3201:
        strcpy(D_0070E550, get_item_use_rejection_text_unchecked(1));
        break;
    }
    return D_0070E550;
}

/* The weapon kind (its row of the weapon table gWeapons) of the item in slot i; 0 for an item that is no weapon.
   Used when a character puts an item in its hand (Char_PlaceHandItem).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 Item_GetWeaponKind(u8 i) {
    return ItemSlot_GetWeapon(i);
}

/* The weapon (row of gWeapons) in o's hand; 0 when the hand is empty.
   Used when a character readies, aims or swaps weapons.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 Char_GetHeldWeaponKind(DrawObjFull *o) {
    s16 r = 0;

    if (o->handItem != 0) {
        r = ItemSlot_GetWeapon(o->handItem);
    }
    return r;
}

/* Takes the item in slot out of character o's slots (one of the four, or an extra one), leaving the place empty.
   Out: 0 when done, 1 when o did not have it.
   Used whenever an item leaves a character: given away, used up or let go.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot) {
    u8 k = Char_GetItemPlace(o, slot);

    if (k == 0xFF) {
        return 1;
    }
    if (k & 0x80) {
        o->extraItems[k & 0x7F] = 0;
    } else {
        o->items[k] = 0;
    }
    return 0;
}

/* Character o stops carrying the item in slot: it leaves o's slots, and if o held it in either hand it is put away and
   the hand is empty again (no weapon).
   Out: 0 when done, 1 when o did not have it.
   Used whenever an item is used up, combined away, swapped or taken by another player.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot) {
    if (Char_TakeOutItem(o, slot) != 0) {
        return 1;
    }
    if (o->otherHandItem == slot) {
        ItemSlot_PutAway(slot);
        o->otherHandItem = 0;
        o->weaponKind = 0;
    }
    if (o->handItem == slot) {
        ItemSlot_PutAway(slot);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    return 0;
}

/* Finds the item id among the items character o carries: first the four slots, then the 32 extra ones. File 2 skips
   slots whose item is no longer in use.
   Out: the item's slot number, 0 when o does not carry it.
   Used by story checks ("does this character carry the key?") and item rules.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 Char_FindItemSlot(DrawObjFull *o, u16 id) {
    u32 i;
    u8 k;

    for (i = 0; i < 4; i++) {
        k = o->items[i];
        if (k != 0
#ifdef VERSION_F2
            && gRoomItems[k].active != 0
#endif
            && id == gRoomItems[k].itemId) {
            return k;
        }
    }
    for (i = 0; i < 32; i++) {
        k = o->extraItems[i];
        if (k != 0
#ifdef VERSION_F2
            && gRoomItems[k].active != 0
#endif
            && id == gRoomItems[k].itemId) {
            return k;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Where character o keeps the item in slot: 0-3 one of its four slots; 128 plus n (0x80 + n: the top bit marks an
   extra place) for extra place n; 0xFF when o does not carry it.
   Used by Char_TakeOutItem.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->items[i] == slot) {
            return i;
        }
    }
    for (i = 0; i < 32; i++) {
        if (o->extraItems[i] == slot) {
            return i | 0x80;
        }
    }
    return 0xFF;
}

/* How many of character o's four slots are free. A large item (flag 0x20000) takes two slots.
   Used before a pick-up, to see whether it fits.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_GetItemRoom(DrawObjFull *o) {
    u32 i = 0;
    s32 n = 0;

    do {
        if (o->items[i] != 0) {
            n += ItemSlot_TestFlags(o->items[i], 0x20000) != 0 ? 2U : 1U;
        }
        i++;
    } while (i < 4);
    return 4 - n;
}

/* How many free extra places character o has for the item in slot item: Yoko's rucksack (extra slots 1-4) takes any
   item; Cindy's herb case has three places for each herb (green: extra slots 1-3, blue: 10-12, red: 19-21). Every
   other character has 0. When the item slot is not in use, only Yoko's count is given.
   Used before a pick-up into the extra places (Item_TakeConfirmed).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ExtraRoomForItem(DrawObjFull *o, s32 item) {
    u8 c = o->character;
    s32 n = 0;
    u32 i;
    u16 id;

    if (c == CHARACTER_YOKO) {
        for (i = 0; i < 4; i++) {
            if (o->extraItems[1 + i] == 0) {
                n++;
            }
        }
    }
    if (gRoomItems[item].active == 0) {
        return n;
    }
    id = gRoomItems[item].itemId;
    if (c == CHARACTER_CINDY && id >= 0x12C && id < 0x12F) {
        switch (id) {
        case 0x12C:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[1 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12D:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[10 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12E:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[0x13 + i] == 0) {
                    n++;
                }
            }
            break;
        }
    }
    return n;
}

/* Fills the item screen's list of actions (the eight places gItemCursor[8] to [15]) for the chosen item: the item's
   action group (the byte item.h names loadKind, in its row of facts) picks one of the game's eight-action lists
   (D_006D8AB0 in the program's data, one list per group: use, equip, combine and so on).
   Out: 1 when filled, 0 when the item offers no actions (row -1).
   Runs when the player picks an item on the item screen, before its action list shows.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemMenu_LoadActions(DrawObjFull *o) {
    s8 k = FIELD(ItemSlot_GetInfo(o->items[gItemCursor[0]]), s8, 0x10);
    u32 i;

    if (k == -1) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        gItemCursor[8 + i] = D_006D8AB0[k][i];
    }
    return 1;
}

/* Runs the action the player chose on the item screen: the action's own function, found in the game's table of action
   functions (D_006D8B30), gets character o and the chosen item's slot. When the action left notes in o's item news
   (o->itemEvents), the other players' machines are told (update message kind 7, "items changed").
   When it runs: once a frame while an item screen action runs (ItemMenu_RunScreen); the player sees the action play
   out.
   Out: the action's answer (1: the action is over); 1 when the chosen slot is empty.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 ItemMenu_RunSelected(DrawObjFull *o) {
    u8 r;

    if (o->items[gItemCursor[0]] == 0) {
        return 1;
    }
    r = D_006D8B30[gItemCursor[8 + gItemCursor[1]]](o, &o->items[gItemCursor[0]]);
    if (o->itemEvents != 0) {
        Char_SendUpdate(o, 7); /* (online) tell the other players' machines (update kind 7) */
        o->itemEvents = 0;
    }
    return r;
}

/* An item screen action that does nothing and is over at once: always 1. It fills places in File 1's table of item
   screen actions (game_ptr_tables_f1.c), which runs it when the player picks such an action.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005C2370(void) {
    return 1;
}

#ifdef VERSION_F1
/* The item menu's "combine" choice: with one item picked, pressing the confirm button on a second item mixes or
   loads the two.
   When it runs: every frame the item menu is on that choice, from the menu's table of handlers
   (game_ptr_tables_f1.c);
   the player sees the two items become one (or one get reloaded), hears a confirm or refusal sound, or watches the
   character do the reload by hand.
   In: o, our character; m, the picked item's slot byte in its inventory (cleared when the item is used up).
   Out: 1 when the menu should stay as it is (nothing done, or refused), 0 when something was started or done.
   Step map (gItemCursor[5]):
     0. On the button: refuse (sound event 3) while status bit 0x80 is set, when the two items do not combine, or
        when Item_FindPairAction says 0xFF. The second item is the one under the cursor (gItemCursor[2]: 0 to 3 the
        carried items, 4 the extra slot; on the extra slot nothing happens for Yoko and the characters numbered after
        her).
        a. A pair that needs an animation (Item_FindPairAction not 0, and not combine kinds 7, 8, 0x16, 0x17): start
           action 1, step 0x40 with that number in act[3], tell the other players, go to step 1.
        b. Otherwise combine now (Item_Combine): 0 refused; 1 done, both kept; 2 the picked item is used up; 3 the
           second item is used up. An item in hand that is used up, or (except for kinds 0x16 and 0x17) either item
           being the one in hand, is put away first.
     1. While the animation plays (motion kinds 0x17 and 0x1C) answer 0; any other motion kind answers 1.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, not matched yet.
   Games: File 1 only.
   Versions: Japanese. */
s32 ItemMenu_RunCombine(DrawObjFull *o, u8 *m) {
    s32 defer;
    s32 kind;

    switch (gItemCursor[5]) {
    case 0:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            /* Refusals. */
            if (o->status & 0x80) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (gItemCursor[2] < 4) {
                kind = Item_GetCombineKind(m[0], o->items[gItemCursor[2]]);
                if (kind == 0) {
                    request_bank_zero_sound_event_three();
                    return 1;
                }
            } else {
                if (o->character >= CHARACTER_YOKO) {
                    return 1;
                }
                kind = (s16)(Item_GetCombineKind(m[0], o->extraItems[0]) & 0xFF);
                if (kind == 0) {
                    request_bank_zero_sound_event_three();
                    return 1;
                }
            }
            /* Note the pair, and ask whether it needs an animation. */
            o->loadItem = m[0];
            if (gItemCursor[2] < 4) {
                o->loadWith = o->items[gItemCursor[2]];
            } else {
                o->loadWith = o->extraItems[0];
            }
            defer = Item_FindPairAction(o, &o->loadItem, &o->loadWith);
            switch ((s16)kind) {
            case 7:
            case 8:
            case 0x16:
            case 0x17:
                defer = 0;
                break;
            }
            if ((u8)defer == 0xFF) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            /* a. It does: start the reload action and wait for it in step 1. */
            if (defer != 0) {
                o->useItem = o->loadItem;
                o->motionKind = 0x1C;
                o->act[0] = 1;
                o->act[1] = 0x40;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->act[3] = defer;
                Char_SendUpdate(o, 1);
                gItemCursor[5] = 1;
                o->ctrl.pressed &= ~CTRL_CONFIRM;
                request_bank_zero_sound_event_zero();
                return 0;
            }
            /* b. Combine now. First put away the item in hand if it is one of the two. */
            if ((s16)kind != 0x17 && (s16)kind != 0x16) {
                if (o->loadItem == o->handItem || o->loadWith == o->handItem) {
                    ItemSlot_PutAway(o->handItem);
                    o->handItem = 0;
                    o->weaponKind = 0;
                }
            }
            o->itemA = m[0];
            if (gItemCursor[2] < 4) {
                o->itemB = o->items[gItemCursor[2]];
            } else {
                o->itemB = o->extraItems[0];
            }
            switch (Item_Combine(m[0], (gItemCursor[2] < 4) ? o->items[gItemCursor[2]] : o->extraItems[0])) {
            case 0:
                request_bank_zero_sound_event_three();
                break;
            case 1:
                play_bank_sound_default(5, 0);
                mark_own_items_changed(o);
                request_bank_zero_sound_event_zero();
                break;
            case 2: /* the picked item is used up */
                play_bank_sound_default(5, 0);
                if (m[0] == o->handItem) {
                    ItemSlot_PutAway(m[0]);
                    o->handItem = 0;
                    o->weaponKind = 0;
                }
                m[0] = 0;
                Char_TidyItems(o);
                mark_own_items_changed(o);
                request_bank_zero_sound_event_zero();
                break;
            case 3: /* the second item is used up */
                play_bank_sound_default(5, 0);
                if (gItemCursor[2] < 4) {
                    if (o->items[gItemCursor[2]] == o->handItem) {
                        ItemSlot_PutAway(o->handItem);
                        o->handItem = 0;
                        o->weaponKind = 0;
                    }
                    o->items[gItemCursor[2]] = 0;
                } else {
                    if (o->extraItems[0] == o->handItem) {
                        ItemSlot_PutAway(o->handItem);
                        o->handItem = 0;
                        o->weaponKind = 0;
                    }
                    o->extraItems[0] = 0;
                }
                Char_TidyItems(o);
                mark_own_items_changed(o);
                request_bank_zero_sound_event_zero();
                break;
            }
        }
        break;
    case 1: /* the reload animation is playing */
        switch (o->motionKind) {
        case 0x17:
        case 0x1C:
            break;
        default:
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/* The item screen's "check" action: shows the item's description text for 120 frames (2 seconds at 60 frames a
/* The item screen's "check" action: shows the item's description text for 120 frames (4 seconds at 30 a
   second).
   In: p, the item's slot. Out: 1 (done).
   Runs when the player picks this action on the item screen (from the action table).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemAction_ShowText(void *unused, u8 *p) {
    D_0023BE94 = (s32)get_item_cell_text(&gRoomItems[p[0]]);
    D_0023BE90 = 0x78;
    set_item_message((void *)D_0023BE94, 0x78);
    return 1;
}

#ifdef VERSION_F1
/* Using an item on something in the room in an online game of File 1, where the server decides whether the use counts.

   What the player sees: the character puts its weapon away and plays the "use item" pose (step 0x24 of action 1, the
   normal actions); the player presses the run button to confirm; online, the game then waits up to 1200 frames (40
   seconds at 30 frames a second) for the server's yes or no. On a yes the item leaves the room. Then the character
   steps out of the pose (step 0x25).
   When the game runs it: once a frame while this item screen action runs.
   In: o, the character; item, the item's slot. Out: 1 when the use is over (or o cannot use items now), 0 while it
   runs.

   Steps (its step counter is kept in D_00389745[0]):
     0  put the item away if o holds it, and note that for the others; goes straight on to step 2
     1  wait for the put-away motion (motion 23, 0x17) to end; never reached, since step 0 skips it
     2  start the pose, tell the others, and send the use; offline the item is let go at once
     3  wait for the run button; it sends the request and starts the 1200-frame wait; leaves when not online
     4  wait for the server: yes removes the item (step 5), no goes back to step 3, no answer in time too
     5  end the pose
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_UseAtSpotWithServer(DrawObjFull *o, u8 *item) {
    u8 h;

    if (Char_ItemActionBlocked(o, 6)) {
        return 1;
    }
    switch (D_00389745[0]) {
    case 0:
        /* Step 0: put the item away if it is in o's hand (event 0x40 tells the others). Goes on to step 2. */
        D_00389745[0] = 2;
        if ((h = o->handItem) != 0 && h == *item) {
            o->itemEvents |= 0x40;
            o->useItem = o->handItem;
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        break;
    case 1:
        /* Step 1: wait for the put-away motion (0x17) to end. */
        if (o->motionKind != 0x17) {
            D_00389745[0]++;
        }
        break;
    case 2:
        /* Step 2: start the "use item" pose (action 1, step 0x24), tell the others and send the use. */
        D_00389745[0]++;
        o->useItem = *item;
        o->act[0] = 1;
        o->act[1] = 0x24;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart((ActorD *)o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        clear_answer_and_send_item_message(o, 2, *item);
        if (is_session_offline() == 1) {
            ItemSlot_Release(*item, 0xFF);
        }
        break;
    case 3:
        /* Step 3: the pose was broken off: over. The run button sends the request and starts a 1200-frame wait.
           Offline there is no server: go to the end (step 5). The player can turn meanwhile. */
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (o->ctrl.pressed & CTRL_RUN) {
            clear_answer_and_send_item_message(o, 1, o->useItem);
            D_00389745[0]++;
            o->timer3 = 0x4B0;
        }
        if (!is_session_submode_1_or_2()) {
            D_00389745[0] = 5;
        }
        turn_actor_yaw_to_stick_heading(o);
        break;
    case 4:
        /* Step 4: wait for the server's answer to this request (an answer to an older one is dropped): 1 yes, the
           item leaves the room; 2 no, back to step 3; no answer within the wait, back to step 3 too. */
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (is_session_submode_1_or_2() == 1) {
            if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
                o->serverAnswer = 0;
            }
            switch (o->serverAnswer) {
            case 1:
                Item_RemoveFromRoomForActor(o, 0, o->useItem);
                D_00389745[0]++;
                break;
            case 2:
                D_00389745[0] = 3;
                break;
            default:
                if (o->timer3 != 0) {
                    o->timer3--;
                }
                if (o->timer3 == 0) {
                    D_00389745[0] = 3;
                }
                break;
            }
            o->serverAnswer = 0;
        }
        break;
    case 5:
        /* Step 5: step out of the pose (step 0x25) and tell the others. */
        if (o->act[1] != 0x24) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart((ActorD *)o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        return 1;
    }
    return 0;
}
#endif

/* The item screen's "use" action: uses the chosen item on character o or on someone near, unless o is too busy to use
   an item now.
   Out: 1 when refused, else the use's answer.
   Runs when the player picks "use" on the item screen (File 1's action table).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemMenu_UseSelected(DrawObjFull *o, s32 a) {
    if (Char_ItemActionBlocked(o, 7)) {
        return 1;
    }
    return Item_UsePickedSlot(o, (u8 *)a);
}

/* An empty function: does nothing. Both games' item prompts (update_item_prompt, Menu_RunPickUpQuestion) call
   it with a character and 0; the original program has it, so it stays to rebuild the original exactly.

   Games: Both games.
   Versions: Japanese. */
void func_005C3950(void) {
}

/* Moves one of the item screen's cursors one place when the player pushes left (back) or right (on), and plays the
   cursor sound when it moved.
   In: o, the character (online the first pad is used); mode, which cursor: 0 the item (0-3), 1 the action (only up to
   the last action the item has), 4 a two-way choice (0 or 1), 6 the target character (0-3). Modes 2, 3, 5, 7 and 8
   move nothing.
   Runs once a frame while the item screen is open.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemMenu_MoveCursor(DrawObjFull *o, s32 mode) {
    s32 old;
    s32 v;
    s32 sel = (is_session_submode_1_or_2() == 1) ? 0 : o->kind;
    u32 pad = sel & 0xFF;

    /* PadDir: 1 left (back one), 2 right (on one). */
    switch (mode & 0xFF) {
    case 0:
        switch (PadDir(pad)) {
        case 1:
            if (gItemCursor[0] > 0) {
                gItemCursor[0]--;
                request_bank_zero_sound_event_two();
            }
            break;
        case 2:
            if (gItemCursor[0] < 3) {
                gItemCursor[0]++;
                request_bank_zero_sound_event_two();
            }
            break;
        }
        break;
    case 1:
        old = gItemCursor[1];
        switch (PadDir(pad)) {
        case 1:
            gItemCursor[1] = old - (old > 0);
            break;
        case 2:
            /* On one only when the next action in the list exists. */
            gItemCursor[1] += (old >= 7) ? 0 : (D_00389749[old] != 0);
            break;
        }
        if (old != gItemCursor[1]) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 4:
        v = gItemCursor[2];
        switch (PadDir(pad)) {
        case 1:
            gItemCursor[2] = v - (v > 0);
            break;
        case 2:
            gItemCursor[2] = v + (v < 1);
            break;
        }
        if (v != gItemCursor[2]) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 6:
        switch (PadDir(pad)) {
        case 1:
            if (gItemCursor[2] > 0) {
                gItemCursor[2]--;
                request_bank_zero_sound_event_two();
            }
            break;
        case 2:
            if (gItemCursor[2] < 3) {
                gItemCursor[2]++;
                request_bank_zero_sound_event_two();
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
        break;
    }
}

/* Character o swaps an item it carries (held) for an item lying in the room (item), as when the player picks something
   up with full hands.
   In: kind 0: run on o's own machine only; kind 1: run on the other machines only (copying what o's machine did).
   Out: 1 swapped; 0 not (the swap answered 0 or 2; the player is told why); -1 when o is not a player or this machine
   skips it.
   Runs when a pick-up swaps items (Item_TakeConfirmed), and on the others' machines.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Item_SwapRoomItemAndLog(DrawObjFull *o, u8 kind, u8 item, u8 held) {
    s8 result;

    /* Only players; and only on the machine kind picks (gGamePlayerNo[0] is the number of this machine's player). */
    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    switch (kind) {
    case 0:
        if (o->kind != gGamePlayerNo[0]) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == gGamePlayerNo[0]) {
            return -1;
        }
        break;
    }
    /* Empty the hand if it held the item being given up, then swap. */
    if (o->handItem == held) {
        o->handItem = 0;
        o->weaponKind = 0;
    }
    ItemSlot_PutAway(held);
    result = Item_SwapHeldWithRoomItem(item, held);
    switch (result) {
    case 1:
        /* Swapped: o lets go of the old item, the player sees "got" text, and the pick-up goes in the player's file
           (file event 32, 0x20: "picked up an item"). */
        Char_LetGoOfItem(o, held);
        if (is_session_up()) {
            ItemSlot_Release(held, o->kind);
        }
        show_local_player_obtained_item_text(gRoomItems[item].itemId, o->kind);
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0x20, gRoomItems[item].itemId, 0);
        }
        break;
    case 0:
    case 2:
        clear_answer_and_send_item_message(o, 2, item);
        return 0;
    }
    /* On o's own machine, note the swap (event 2, both items) for the others. */
    if (kind == 1) {
        return result;
    }
    o->itemEvents |= 2;
    o->itemA = item;
    o->itemB = held;
    return result;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Takes the item in slot out of the room on behalf of character o (as when a used item is gone).
   In: mode 0: only on o's own machine; mode 1: only on the others (copying it); any other mode always. Computer-run
   people (NPCs) skip the mode test.
   Out: 1, or -1 when this machine skips it. Except in mode 1, o sets the note 0x800 ("an item left the room") in its
   item news for the others.
   Runs when a used item is gone, and when another player's machine reports it.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_RemoveFromRoomForActor(DrawObjFull *o, u8 mode, s32 slot) {
    if (o->type != ACTOR_TYPE_NPC) {
        switch (mode) {
        case 0:
            if (o->kind != gGamePlayerNo[0]) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGamePlayerNo[0]) {
                return -1;
            }
            break;
        }
    }
    ItemSlot_RemoveActor(slot);
    if (mode == 1) {
        return 1;
    }
    o->itemEvents |= 0x800;
    o->itemA = slot;
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Takes item id out of the list of items a downed player left behind (each player has one list of 8 items; group is
   the player's number counted from 1) and puts the list back in order.
   In: mode 0: only on player o's own machine; mode 1: only on the others (copying it).
   Out: Item_RemoveFromBankList's answer (1 when the id was there); -1 when o is not a player or this machine skips it.
   Except in mode 1, o sets the note 0x4000 ("took an item off a downed player's list") in its item news for the
   others.
   Runs when another player's machine reports the change (Char_ReceiveUpdate).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 remove_bank_item(DrawObjFull *o, s32 mode, s8 group, s8 id) {
    s32 result;
    s32 index;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    switch ((u8)mode) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == gGame.playerNo) {
            return -1;
        }
        break;
    }
    index = (s8)group - 1;
    result = Item_RemoveFromBankList(index, id);
    Item_RegroupBankList(index);
    if ((u8)mode == 1) {
        return result;
    }
    o->itemEvents |= 0x4000;
    o->itemA = id;
    o->itemB = group;
    return result;
}

/* Marks where an item lies, for the map screen: when the item in slot has a map kind and nobody carries it, its room
   and floor position go into the list of marked places.
   Runs when a swap leaves the old item on the floor.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemPosition_Record(void *unused, s32 slot) {
    ItemPosition rec;
    s32 kind = (s8)ItemSlot_GetClass(slot);

    if (kind != 0) {
        if (gRoomItems[(u8)slot].owner == 0) {
            rec.slot = slot;
            rec.kind = (s8)kind - 1;
            rec.room = (u8)gRoomItems[(u8)slot].room;
            rec.x = gRoomItems[(u8)slot].pos[0];
            rec.z = gRoomItems[(u8)slot].pos[2];
            store_position_record(&rec);
        }
    }
}

/* Takes the item in slot off the map screen's marked places, when nobody carries it or character o does. An owner
   number is a player's number + 1, or an NPC's model + 5.
   Runs when an item is picked up.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void remove_resource_position_marker(DrawObjFull *o, s32 slot) {
    s32 owner;

    ItemSlot_GetClass(slot);
    owner = (u16)gRoomItems[(u8)slot].owner;
    if (owner != 0) {
        if ((u16)owner != (o->type == ACTOR_TYPE_PLAYER ? o->kind + 1 : o->npcModel + 5)) {
            return;
        }
    }
    remove_first_position_record_id(slot);
}

/* Whether action value is one of the eight actions in list number row of the item screen's action lists (D_006D8AB0).
   Out: 1 yes, 0 no.
   Used by the item screen (ItemMenu_Run).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 ItemMenu_RowHasValue(u8 row, u8 value) {
    u8 found = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (value == D_006D8AB0[row][i]) {
            found = 1;
        }
    }
    return found;
}

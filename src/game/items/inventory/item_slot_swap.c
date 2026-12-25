/* BOTH GAMES | game > items > inventory > item_slot_swap.c */
/* Carried items: swapping two carried items, the "can it be used" answers, a script using an item, taking one away,
   the online item message, and recording a use in the player's file.

   Words used below: an item's row flags are yes/no marks in its kind's row of facts (gItemInfo): 1 a weapon, 4
   healing, 8 put down in the room, 0x40 a kind the code does not name yet. Item 0x3201 is the Leech Man's item (a
   scenario's own item; the item list gives numbers from 10000 up no name); put down, it becomes item 0x3200. Status
   bits 1 and 2 are two ailments: 1 poison (the antidote and blue herb cure it), 2 bleeding (the hemostat cures it), as
   the scenario item tables show (api-run/rewrite/reports/item-ids.md). An "operation" is one of the online item
   messages Item_RunRemoteOperation lists.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "job.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "caterpillar_init_f1.h"
#include "game_game_flow_decls.h"
#include "enums/item_id.h"

s32 Item_CanTake(u16 who, s32 item);
void ItemSlot_RemoveActor(s32 i);
s8 ItemSlot_UseOnceByKind(DrawObjFull *o, s32 slot);
void Item_SendOperation(u16 a, u8 b, u8 c);
u8 Char_FindItemSlot(DrawObjFull *o, u16 id);
s32 Item_UseOnce(DrawObjFull *o, u16 slot);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
extern ItemObj *gLastItemObj;
void Session_SendMessage(s32 kind, void *buf, s32 a, s32 size);

/* Two characters' carried items change places: each character now carries the other's item (the slots keep their
   numbers and owners; what they hold changes).

   When it runs: when a computer partner takes a carried item in exchange for one of its own
   (acquire_or_replace_single_inventory_item); each character then shows the other's item in its list.
   In: item and at, the two item slots. Out: 1 when swapped; 2 when either character cannot take the other's item; 0
   when a slot is empty.

   Code note: kept this way to rebuild the original exactly: the slot numbers are passed on as whole numbers, the
   answer starts at 0 so every exit shares one ending, and each 60-byte slot record is copied whole.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_SwapContents(s32 item, s32 at) {
    s32 r = 0;
    u16 owner;
    u8 index;
    ItemSlot *a = &gRoomItems[(u8)item];
    ItemSlot *b = &gRoomItems[(u8)at];
    ItemSlot tmp;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    if (a->owner != 0 && b->owner != 0) {
        if (!Item_CanTake(b->owner - 1, item)) {
            return 2;
        }
        if (!Item_CanTake(a->owner - 1, at)) {
            return 2;
        }
        ItemSlot_RemoveActor(item);
        ItemSlot_RemoveActor(at);
        memcpy(&tmp, a, 0x3C);
        memcpy(a, b, 0x3C);
        memcpy(b, &tmp, 0x3C);
        r = 1;
        owner = a->owner;
        a->owner = b->owner;
        b->owner = owner;
        index = a->index;
        a->index = b->index;
        b->index = index;
    }
    return r;
}

/* Uses an item whose row has flag 0x40 (a kind the code does not name yet) on a character: does nothing and answers
   0, so nothing is spent (Item_UseOnCharacter's last effect).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 resource_effect_mask40_returns_zero(void) {
    return 0;
}

/* Says a healing item can be used: always 1 (ItemSlot_CanUseByTypeFlag's test for flag 4).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 resource_use_flag4_admission_returns_one(void) {
    return 1;
}

/* Says a weapon can be used: always 1 (ItemSlot_CanUseByTypeFlag's test for flag 1).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 resource_use_flag1_admission_returns_one(void) {
    return 1;
}

/* Says an item whose row has flag 0x40 (a kind the code does not name yet) can be used: always 1
   (ItemSlot_CanUseByTypeFlag's last test).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 admit_use_flag40(void) {
    return 1;
}

/* A script uses an item the character carries: it is used once (Item_UseOnce) and the other players' machines are
   told (operation 1, "use it once").

   When it runs: from File 2 routines not yet turned into C (the symbol list's collision_proxy_consume_query_..._
   candidate, and two others not named yet), when a room's script takes an item from the character.
   In: o, the character; id, the item number. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list); one name for both games.

   Games: File 2 only.
   Versions: Japanese. */
#ifdef VERSION_F2
void send_item_operation_if_held(DrawObjFull *o, u16 id) {
    u8 v;
    u16 slot;

    if (o != NULL) {
        v = Char_FindItemSlot(o, id);
        if (v != 0) {
            slot = v;
            if ((s8)Item_UseOnce(o, slot)) {
                Item_SendOperation(slot, o->kind, 1);
            }
        }
    }
}
#else
/* A script uses an item the character carries (in its four item places): it is used once
   (ItemSlot_UseOnceByKind) and the other players' machines are told (operation 1, "use it once").

   When it runs: from a File 1 routine not yet turned into C (the symbol list's collision_proxy_consume_query_..._
   candidate), when a room's script takes an item from the character.
   In: o, the character; id, the item number. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void send_item_operation_if_held(DrawObjFull *o, u16 id) {
    s32 i;
    u8 s;
    u16 slot;
    ItemSlot *it;

    if (o != NULL) {
        for (i = 0; i < 4; i++) {
            s = o->items[i];
            if (s != 0) {
                /* Code note: kept this way to rebuild the original exactly: naming the slot first makes the
                   machine code compare in the original's order. */
                it = &gRoomItems[s];
                if (it->itemId == id) {
                    slot = s;
                    if (ItemSlot_UseOnceByKind(o, slot) != 0) {
                        Item_SendOperation(slot, o->kind, 1);
                        return;
                    }
                }
            }
        }
    }
}
#endif

/* Takes a carried item away for good, and the character's other items close up.

   When it runs: when a character uses up an item (Char_ConsumeItemById, Combine_ChangeRemove) and when another
   machine's item operation arrives.
   In: o, the character; slot, the item slot. Out: nothing. The player at this machine also starts the scenario's event
   for the item.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void ItemSlot_UseUpAndCloseGap(DrawObjFull *o, u16 slot) {
    if (o != NULL) {
        if (is_locally_controlled_actor(o) == 1) {
            trigger_scenario_event(gRoomItems[slot].itemId);
        }
        Char_LetGoOfItem(o, slot);
        Char_TidyItems(o);
        ItemSlot_UseUp(slot);
    }
}

/* Online: tells the other players' machines that an item operation happened (message 9; Item_RunRemoteOperation, the
   receiving function, lists the operations). Nothing is sent outside an online game.

   When it runs: whenever an item is used, removed or set off (Char_UseItemById, Combine_ChangeRemove, the time bomb).
   In: a, the item slot; b, the player; c, the operation. Out: nothing.

   Code note: the message area is 48 bytes, of which the message uses the first 8, as in the original.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Item_SendOperation(u16 a, u8 b, u8 c) {
    u8 m[48];

    if (is_session_submode_1_or_2()) {
        m[0] = 9;
        m[1] = 8;
        *(u16 *)(m + 4) = a;
        m[6] = b;
        m[7] = c;
        Session_SendMessage(5, m, 0, 4);
    }
}

/* Counts the Leech Man's placed items 0x3200 in the room whose models are in use and loaded (at most 11 may be down:
   Item_CanDeployType3201).

   When it runs: before the Leech Man's item 0x3201 is put down (Item_CanDeployType3201, Item_DeployType3201IfRoom).
   Out: how many there are.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s8 count_active_type3200_instances(void) {
    s8 n = 0;
    ItemObj *p;

    for (p = gLastItemObj; p != NULL; p = p->prev) {
        if (p->active != 0 && (s8)p->modelLoaded != 0 && p->id == 0x3200 && gRoomItems[p->index].active != 0) {
            n++;
        }
    }
    return n;
}

/* Records an item use in the player's file (the game's log of events).

   When the game runs it: after a healing item worked (Item_ApplyHealthEffects).
   In: it, the item slot; mode, what happened (1 healed, 2 a mark set, 4 poison cured, 8 bleeding stopped); p, the
   character it was used on. Out: nothing.
   Only the holder's own machine records. Used on someone else: file event 31 (0x1F, "used an item on another
   character") with that character. Otherwise event 4 (bleeding stopped), 3 (poison cured), 2 (an anti-virus taken),
   or 1 (healed).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Item_LogUseEvent(ItemSlot *it, s32 mode, DrawObjFull *p) {
    s32 id;

    if (is_locally_controlled_actor(&gPlayers[it->owner - 1])) {
        if (it->owner - 1 != p->kind) {
            Log_EventRecordWithValues(0x1F, p->character, 0);
            return;
        }
        if (mode & 8) {
            Log_EventRecordWithValues(4, it->itemId, 0);
        } else if (mode & 4) {
            Log_EventRecordWithValues(3, it->itemId, 0);
        } else {
            if (mode & 2) {
                id = it->itemId;
                if (id == ITEM_ANTIVIRUS || id == ITEM_ANTIVIRUS_LARGE) {
                    Log_EventRecordWithValues(2, id, 0);
                    return;
                }
            }
            if (mode & 3) {
                Log_EventRecordWithValues(1, it->itemId, 0);
            }
        }
    }
}

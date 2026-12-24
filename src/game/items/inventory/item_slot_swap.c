/* BOTH GAMES | game > items > inventory > item_slot_swap.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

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
s8 consume_item_by_type_flags(DrawObjFull *o, s32 slot);
void Item_SendOperation(u16 a, u8 b, u8 c);
u8 Char_FindItemSlot(DrawObjFull *o, u16 id);
s32 Item_UseOnce(DrawObjFull *o, u16 slot);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
extern ItemObj *gLastItemObj;
void Session_SendMessage(s32 kind, void *buf, s32 a, s32 size);

/* Swaps the items of two owned slots, each keeping its own slot id and owner; returns 1, or 2 when an owner cannot
   take the other's item and 0 when a slot is unused.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the item arguments reach the
   two callees unmasked (their parameters are s32 here); `r` is preset so the original's exits share one block; the
   ItemSlot copies are memcpy calls (0x3C bytes).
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

/* Returns 0.
   File 1 only. */
s32 resource_effect_mask40_returns_zero(void) {
    return 0;
}

/* Returns 1.
   File 1 only. */
s32 resource_use_flag4_admission_returns_one(void) {
    return 1;
}

/* Returns 1.
   File 1 only. */
s32 resource_use_flag1_admission_returns_one(void) {
    return 1;
}

/* Returns 1.
   File 1 only. */
s32 admit_use_flag40(void) {
    return 1;
}

/* Uses the item id that o carries, and tells the other players.
   File 2 only. */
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
/* Uses the item id that the character carries, and tells the other players.
   File 1 only. */
void send_item_operation_if_held(DrawObjFull *o, u16 id) {
    s32 i;
    u8 s;
    u16 slot;
    ItemSlot *it;

    if (o != NULL) {
        for (i = 0; i < 4; i++) {
            s = o->items[i];
            if (s != 0) {
                /* Written this way so it rebuilds the original exactly; the game plays the same. match: the pointer
                   local puts the compare's operands in the original's order. */
                it = &gRoomItems[s];
                if (it->itemId == id) {
                    slot = s;
                    if (consume_item_by_type_flags(o, slot) != 0) {
                        Item_SendOperation(slot, o->kind, 1);
                        return;
                    }
                }
            }
        }
    }
}
#endif

/* Uses up item slot that o carries, logging it for our player, and closes the gap in o's items.
   File 1 only. */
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

/* In an online session, sends a type 9 message with an item slot and two operation bytes.
   Both games. */
void Item_SendOperation(u16 a, u8 b, u8 c) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original reserves 0x30
       bytes of locals (the message is the first 8) */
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

/* Counts the active type 0x3200 item objects in the list.
   File 1 only. */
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

/* Logs the use of our player's item: event 0x1F with the other character when it was used on somebody else,
   otherwise event 1 to 4 by the effect bits in mode.
   File 1 only. */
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

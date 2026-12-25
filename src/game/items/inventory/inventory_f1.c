/* FILE 1 ONLY | game > items > inventory > inventory_f1.c */
/* What using an item costs (ClassifyUse, ItemSlot_TakeUseCost), loading other rounds into a grenade launcher, and
   moving counts between two carried items.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "game_game_flow_decls.h"
#include "shared_decls.h"
#include "enums/character.h"
#include "enums/item_id.h"

ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s32 ItemSlot_SwapEmptyWeapon(u8 slot, DrawObjFull *o);

/* Sorts a used item by its row's flags: 1 for the kinds with flag 0x01000000 or any of 0x700000, 2 for the others
   (ItemSlot_TakeUseCost's answer).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline s32 ClassifyUse(u32 flags) {
    if (flags & 0x01000000) {
        return 1;
    }
    if (flags & 0x700000) {
        return 1;
    }
    return 2;
}

/* Takes the cost of one use off a carried weapon's count.

   What the player sees: the weapon's count goes down. For a weapon with flag 0x02000000 the cost depends on who uses
   it: 6 for Mark, 2 for David, 4 for everyone else (never below 1 left). A weapon that changes when empty (flag
   0x80000) and has fewer than 2 left becomes its next item (ItemSlot_SwapEmptyWeapon).
   When the game runs it: from Item_UseOne, each time a character uses a weapon.
   In: it, the item slot; user, the character. Out: 3 when the weapon ran out and changed; otherwise 1 or 2
   (ClassifyUse). Offline, with the rule switch gRuleBits bit 1 on, nothing is spent and the answer is 2.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemSlot_TakeUseCost(ItemSlot *it, DrawObjFull *user) {
    u32 flags = ItemSlot_TypeInfo(it)->flags;

    if (is_session_offline() == 1 && (gRuleBits[0] & 1)) {
        return 2;
    }
    if (flags & 0x02000000) {
        switch (user->character) {
        case CHARACTER_MARK:
            it->count -= 6;
            break;
        case CHARACTER_DAVID:
            it->count -= 2;
            break;
        default:
            it->count -= 4;
            break;
        }
        if (it->count <= 0) {
            it->count = 1;
        }
    }
    if (it->count < 2 && (flags & 0x80000)) {
        it->count = 0;
        ItemSlot_SwapEmptyWeapon(it->index, user);
        return 3;
    }
    return ClassifyUse(flags);
}

void ItemSlot_SetItem(void *slot, s32 item);
s32 Combine_ChangeLauncherRounds(ItemSlot *a, ItemSlot *b, s32 item);

/* Combination kinds 7 and 8: loads other rounds into a grenade launcher.

   What the player sees: the launcher now fires the new rounds (b's), as many as it holds; the rounds it had come out as
   a loose box of their own kind (items 0x101-0x105), or b keeps what did not fit, or b is used up.
   In: a, the launcher; b, the rounds loaded; item, the launcher's item number for the new rounds. Out: 0 when a is no
   grenade launcher (or b's count is below 0); 1 when loaded; 3 when b was used up.
   Name: worked out from what it does (combination kinds 7 and 8 change a grenade launcher's rounds).

   Games: File 1 only.
   Versions: Japanese. */
s32 Combine_ChangeLauncherRounds(ItemSlot *a, ItemSlot *b, s32 item) {
    s16 other;
    s16 old;
    s32 id;
    s16 max;
    s32 r;

    if (b->count < 0) {
        return 0;
    }
    /* The loose rounds the launcher's present rounds come out as. */
    switch (a->itemId) {
    case ITEM_GRENADE_LAUNCHER_BURST:
        id = 0x101;
        break;
    case ITEM_GRENADE_LAUNCHER_FLAME:
        id = 0x102;
        break;
    case ITEM_GRENADE_LAUNCHER_ACID:
        id = 0x103;
        break;
    case ITEM_GRENADE_LAUNCHER_EXTINGUISHER:
        id = 0x104;
        break;
    case ITEM_GRENADE_LAUNCHER_GAS:
        id = 0x105;
        break;
    default:
        id = -1;
        break;
    }
    if ((s16)id < 0) {
        return 0;
    }
    /* The launcher takes the new rounds, as many as it holds. */
    old = a->count;
    a->count = 0;
    ItemSlot_SetItem(a, item);
    other = b->count;
    max = ItemSlot_TypeInfo(a)->max;
    if (max < other) {
        a->count = max;
        other -= max;
    } else {
        a->count = other;
        other = 0;
    }
    r = 1;
    /* Its old rounds come out as their own box; else b keeps what did not fit; else b is used up. */
    if (old > 0) {
        ItemSlot_SetItem(b, id);
        b->count = old;
    } else if (other > 0) {
        b->count = other;
    } else {
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}
s32 is_locally_controlled_actor(void *o);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void Char_TidyItems(DrawObjFull *o);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);

s32 ItemSlot_UseOnceByKind(void *o, s32 slot);
#ifdef NON_MATCHING
#include "game_items_inventory_f1_decls.h"
/* Uses an item up by its kind: one comes off an item that gets used up (flag 0x40000; the last one goes), or the item
   turns into its next item (flag 0x80000; the timed item 0x3717 also gets a full count).

   When the game runs it: when another player's machine reports operation 1 (Item_RunRemoteOperation).
   In: o, the character; slot, the item slot. Out: 1 when something happened, 0 when not.
   The player at this machine also starts the scenario's event for the item.

   Not finished: this C does not rebuild the original yet. The answer lands in a different working place (register s0
   for s1, swapped), and the two early answers of 0 are laid out differently (about 41 of 83 instructions differ).
   Name: worked out from what it does (uses an item once, by its kind flags).

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemSlot_UseOnceByKind(void *o, s32 slot) {
    ItemSlot *item;
    s32 result;

    result = 0;
    if (o == 0) {
        return 0;
    }
    item = &gRoomItems[(u16)slot];
    if (item->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        trigger_scenario_event(item->itemId);
    }
    if (ItemSlot_TypeInfo(item)->flags & 0x40000) {
        item->count = item->count - 1;
        result = 1;
        if (item->count <= 0) {
            Char_LetGoOfItem(o, (u8)slot);
            Char_TidyItems(o);
            ItemSlot_UseUp((u8)slot);
            result = 1;
        }
        return result;
    } else if (ItemSlot_TypeInfo(item)->flags & 0x80000) {
        ItemSlot_SetItem(item, ItemSlot_TypeInfo(item)->becomes);
        result = 1;
        if (item->itemId == 0x3717) {
            item->count = ItemSlot_GetFullCount((u8)slot);
            result = 1;
        }
    }
    return result;
}
#endif

s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *out);
s8 ItemSlot_SwapCounts(ItemSlot *a, ItemSlot *b);
s8 ItemSlot_MoveCount(ItemSlot *a, ItemSlot *b, s16 n);
s8 ItemSlot_MoveCountCopy(ItemSlot *a, ItemSlot *b, s16 n);

/* Moves some of one carried item's count to another, the way the two combine: kind 13 or 1 moves up to n,
   kinds 11 and 12 swap the two counts.

   In: item and other, the two item slots; n, how much to move. Out: what the moving function answers (0 nothing moved,
   1 some moved, 3 the item given from was used up).
   Only items with any of the flags 0xC01 and with flag 0x100000 move counts this way.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemSlot_MovePairQuantity(u8 item, u8 other, s16 n) {
    s32 result = 0;
    ItemSlot *a;
    ItemSlot *b;
    s16 out;
    s32 flags;

    if (n <= 0) {
        return 0;
    }
    a = &gRoomItems[item];
    if (a->active == 0) {
        return 0;
    }
    if (a->owner != 0) {
        flags = ItemSlot_TypeInfo(a)->flags;
        /* Only items whose row allows it. */
        if ((flags & 0xC01) && (flags & 0x100000)) {
            b = &gRoomItems[other];
            if (b->active != 0 && b->owner != 0) {
                s16 k = Item_FindCombine(a, b, &out);

                if (k == 13) {
                    result = ItemSlot_MoveCount(a, b, n);
                } else if (k == 11) {
                    result = ItemSlot_SwapCounts(b, a);
                } else if (k == 12) {
                    result = ItemSlot_SwapCounts(a, b);
                } else if (k == 1) {
                    result = ItemSlot_MoveCountCopy(a, b, n);
                }
            }
        }
    }
    return result;
}
#include "room.h"
#include "job.h"
#include "message.h"
#include "game_items_inventory_f1_decls.h"
s32 is_locally_controlled_actor(void *o);

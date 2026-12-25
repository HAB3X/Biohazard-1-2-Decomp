/* BOTH GAMES | game > items > inventory > inventory.c */
/* Carried items: more combination kinds (moving and swapping counts, George's medical set), using an item up as it
   leaves the hand, placing item 0x3201 in the room, the facts the item screen uses to show an item's model, and the
   item messages players send each other online.

   How to read this file: carried_items_and_combining.c's top says what an item slot (gRoomItems), an item's row of
   facts (gItemInfo) and a combination kind are.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "zonerec.h"
#include "job.h"
#include "relation.h"
#include "enemy.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "shared_decls.h"
#include "game_items_inventory_types.h"
#include "game_setup.h"
#include "game_items_room_items_decls.h"
#include "game_items_inventory_f2_decls.h"
#include "enums/item_id.h"

DrawObjFull *Npc_FindByModel(s32 i);
void ItemSlot_RemoveActor(u8 i);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);
s32 ItemSlot_UseOnceByKind(void *o, s32 slot);
s32 ItemSlot_UseUpAndCloseGap(DrawObjFull *o, s32 slot);
void convert_item_3201_to_3200(DrawObjFull *o, s32 slot, f32 *pos);
void ItemSlot_RemoveIfType3200(s32 slot);
s32 ItemSlot_TurnIntoNextItem(DrawObjFull *o, s32 slot);
s32 is_session_offline(void);
void ItemSlot_LetGoOfModel(s32 slot, void *a, void *b);
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg);
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b);
s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);


/* Each item number's kind (its row in gItemInfo and gItemTypeProps). */
extern u8 gItemTypeById[600];
/* Per item kind: how the item screen shows its model (size, turn, height). */
extern ContentProps gItemTypeProps[];
extern u8 gItemCombos[0x300];

s8 count_active_type3200_instances(void);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
void Item_SendOperationWithPosition(u16 a, u8 b, u8 c, Vec3 *pos);
void Session_SendMessage(s32 type, void *msg, s32 a, s32 b);
s32 resource_use_flag4_admission_returns_one(ItemSlot *s);
s32 resource_use_flag1_admission_returns_one(ItemSlot *s);
s32 admit_use_flag40(ItemSlot *s);
s32 Item_CanDeployType3201(ItemSlot *item);
void Item_SendOperation(u8 slot, s32 player, s32 value);

/* Makes a carried item's hand model again: the old model goes and a new one is made, marked "shown in the hand"
   (flag 0x20000).

   When it runs: no caller in our C yet.
   In: slot, the item slot. Out: the new model, or NULL for an empty slot.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void *ItemSlot_RemakeHandModel(u8 slot) {
    ItemSlot *it = &gRoomItems[slot];
    ItemObj *obj;

    if (it->active == 0) {
        return NULL;
    }
    ItemSlot_RemoveActor(slot);
    it->flags &= ~0x20000;
    if (it->obj == NULL) {
        it->flags |= 0x20000;
        it->obj = ItemActor_New(it->itemId, 0);
        obj = it->obj;
        if (obj != NULL) {
            obj->flags = it->flags;
            ((ItemObj *)it->obj)->index = it->index;
        }
    }
    return it->obj;
}

/* Places item 0x3201 (not named yet) in the room where the character stands: it becomes item 0x3200 there. At most
   11 can be placed at once.

   When the game runs it: from Item_UseOnCharacter, for an item with flag 8.
   In: item, the item slot; o, the character. Out: 4 when it was placed ("used up"), 0 when not (another item, or 11
   are placed already).
   The other players' machines are told, with the place (online, operation 3).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_DeployType3201IfRoom(ItemSlot *item, DrawObjFull *o) {
    if (item->itemId == 0x3201) {
        if ((s8)count_active_type3200_instances() > 0xA) {
            return 0;
        }
        Item_SendOperationWithPosition(item->index, o->kind, 3, (Vec3 *)o->pos);
        convert_item_3201_to_3200(o, item->index, o->pos);
        return 4;
    }
    return 0;
}

/* Says whether a carried item can be used now: the test depends on the first of these flags its row has: 4 (healing),
   1 (weapon), 8 (placed in the room: Item_CanDeployType3201), 0x40.

   In: slot, the item slot. Out: nonzero when it can be used; 0 when not, or when the slot is empty, used up or not
   carried.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s8 ItemSlot_CanUseByTypeFlag(u8 slot) {
    s8 r = 0;
    ItemSlot *s = &gRoomItems[slot];
    u32 fl;

    if (s->active == 0 || s->count <= 0) {
        return 0;
    }
    if (s->owner != 0) {
        fl = ItemSlot_TypeInfo(s)->flags;
        if (fl & 4) {
            r = resource_use_flag4_admission_returns_one(s);
        } else if (fl & 1) {
            r = resource_use_flag1_admission_returns_one(s);
        } else if (fl & 8) {
            r = Item_CanDeployType3201(s);
        } else if (fl & 0x40) {
            r = admit_use_flag40(s);
        }
    }
    return r;
}

/* Says whether an item can be placed in the room: item 0x3201 not while 11 of item 0x3200 are placed; any other item
   always.

   Out: 1 yes, 0 no.

   Written this way so it rebuilds the original exactly; the game plays the same. match: `> 0xA` instead of `>= 0xB`
   puts the compare in $at, as the original does.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_CanDeployType3201(ItemSlot *item) {
    s32 r;

    if (item->itemId == 0x3201) {
        if ((s8)count_active_type3200_instances() > 0xA) {
            r = 0;
        } else {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* Combination kind 3: two stacks of the same item join, a filled first, the rest left in b. Nothing happens when
   either stack is full.

   Out: 0 when nothing happened; 1 when joined; 3 when b was emptied and used up.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_MergePair(ItemSlot *a, ItemSlot *b) {
    s32 r = 0;
    s16 cap;
    s16 sum;

    if (a->itemId == b->itemId) {
        cap = ItemSlot_TypeInfo(a)->max;
        if (a->count == cap || b->count == cap) {
            return 0;
        }
        sum = a->count + b->count;
        if (cap < sum) {
            a->count = cap;
            b->count = sum - cap;
        } else {
            a->count = sum;
            b->count = 0;
        }
        r = 1;
        if (b->count <= 0) {
            ItemSlot_UseUp(b->index);
            r = 3;
        }
    }
    return r;
}

/* Combination kinds 11 and 12: the two items swap counts, when b is not full and a is not empty.

   When it runs: when the player combines two items of these kinds on the item screen (Item_Combine).
   Out: always 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Combine_SwapCounts(ItemSlot *a, ItemSlot *b) {
    s16 mine = b->count;

    if (mine < ItemSlot_TypeInfo(b)->max) {
        if (a->count > 0) {
            b->count = a->count;
            a->count = mine;
        }
    }
    return 1;
}

/* Combination kinds 13 and 14: as much of src's count as fits goes into dst.

   Out: 0 when nothing moved (src empty or dst full); 1 when some moved; 3 when src was emptied and used up.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Combine_FillFirst(ItemSlot *dst, ItemSlot *src) {
    s32 r = 0;
    s16 max = ItemSlot_TypeInfo(dst)->max;
    s16 space;

    if (src->count <= 0) {
        return 0;
    }
    if (dst->count < max) {
        space = max - dst->count; /* how much more dst can hold */
        if (space < src->count) {
            dst->count = max;
            src->count -= space;
        } else {
            dst->count += src->count;
            src->count = 0;
        }
        r = 1;
        if (src->count <= 0) {
            ItemSlot_UseUp(src->index);
            r = 3;
        }
    }
    return r;
}

/* Combination kinds 15 and 16, George's medical set: used on a herb or medicine, it turns that into another medicine.
   The medical set itself stays.

   In: item, the item used (it must be the medical set); target, the item that changes; id, what it becomes (below 0:
   no change). Out: 1 when it changed, 0 when not.

   Written this way so it rebuilds the original exactly; the game plays the same. match: the result variable is
   returned from the early exit as well (the original keeps 0 in v0 across the type test).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Combine_UseMedicalSet(ItemSlot *item, ItemSlot *target, s16 id) {
    s32 r = 0;

    if (item->itemId != ITEM_MEDICAL_SET) {
        return r;
    }
    if (id >= 0) {
        ItemSlot_SetItem(target, id);
        r = 1;
    }
    return r;
}

/* Combination kind 20: a becomes item id; then, when b combined with the new a is of kind 0x14 as well, b changes
   too, into the item that combination names.

   When it runs: when the player combines two items of kind 20 on the item screen (Item_Combine, both games).
   Out: 1 when a changed, 0 when not (id below 0).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_ChangeWithFollowUp(ItemSlot *a, ItemSlot *b, s16 id) {
    s16 other;
    s32 changed = 0;

    if (id >= 0) {
        ItemSlot_SetItem(a, id);
        changed = 1;
        if (Item_FindCombine(b, a, &other) == 0x14) {
            if (other >= 0) {
                ItemSlot_SetItem(b, other);
            }
        }
    }
    return changed;
}

/* Combines two items, carried or lying in the room, for the two kinds that need no holder: kind 3 joins stacks, kind
   4 changes the first and removes the second.

   When the game runs it: when a picked-up item joins one already carried (taking an item, using an item).
   In: first and second, the two item slots. Out: what the kind's function answers (0 nothing happened).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_CombinePair(u8 first, u8 second) {
    s32 r = 0;
    ItemSlot *x = &gRoomItems[first];
    ItemSlot *y = &gRoomItems[second];
    s16 arg;
    s16 kind;

    if (x->active == 0 || y->active == 0) {
        return 0;
    }
    x->flags |= 1;
    y->flags |= 1;
    kind = Item_FindCombine(x, y, &arg);
    switch ((u8)kind) {
    case 3:
        r = Combine_MergeStacks(x, y);
        break;
    case 4:
        r = Combine_ChangeRemove(x, y, arg);
        break;
    }
    return r;
}

/* Moves up to amount from src's count to dst, as much as dst has room for.

   Out: 0 when nothing moved; 1 when some did; 3 when src was emptied and used up.
   ItemSlot_MoveCountCopy is a copy of it.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemSlot_MoveCount(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    /* No more than dst has room for. */
    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->count;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->count > 0) {
            /* No more than src holds. */
            if (amt <= src->count) {
                dst->count += amt;
                src->count -= amt;
            } else {
                dst->count += src->count;
                src->count = 0;
            }
            r = 1;
            if (src->count <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

/* The two items swap counts, when a is not full and b is not empty.

   When it runs: when File 1 uses an item once or moves an amount between two (ItemSlot_UseOnceByKind,
   ItemSlot_MovePairQuantity).
   Out: 1 when they swapped, 0 when not. (Combine_SwapCounts does the same with a and b the other way round, and
   always answers 1.)
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemSlot_SwapCounts(ItemSlot *a, ItemSlot *b) {
    s32 swapped = 0;
    s16 mine = a->count;

    if (mine < ItemSlot_TypeInfo(a)->max) {
        if (b->count > 0) {
            a->count = b->count;
            swapped = 1;
            b->count = mine;
        }
    }
    return swapped;
}

/* A copy of ItemSlot_MoveCount: moves up to amount from src's count to dst.

   Out: 0 when nothing moved; 1 when some did; 3 when src was emptied and used up.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemSlot_MoveCountCopy(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->count;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->count > 0) {
            if (amt <= src->count) {
                dst->count += amt;
                src->count -= amt;
            } else {
                dst->count += src->count;
                src->count = 0;
            }
            r = 1;
            if (src->count <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

/* Spends one of an item as it leaves the hand, and starts its model moving off on its own
   (ItemSlot_LetGoOfModel).

   When it runs: no caller in our C yet.
   In: slot, the item slot; a and b, the two sets of numbers for the model (see that function). Out: 0 for an empty
   slot; 1 when that was the last one; 2 when some are left.
   Offline, with the rule switch gRuleBits bit 1 on, nothing is spent.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemSlot_SpendAndLetGo(s32 slot, void *a, void *b) {
    ItemSlot *it = &gRoomItems[(u8)slot];

    if (it->active == 0) {
        return 0;
    }
    if (is_session_offline() == 1 && (gRuleBits[0] & 1) != 0) {
        ItemSlot_LetGoOfModel(slot, a, b);
        return 2;
    }
    it->count--;
    ItemSlot_LetGoOfModel(slot, a, b);
    return it->count <= 0 ? 1 : 2;
}

/* Lets an item's model leave the hand: it is no longer "shown in the hand", and takes flags 0x80000 and 0x100000 and
   two sets of numbers that steer it from now on (what they hold is not known yet; 12 bytes at 0x20C, 8 at 0x224;
   zero when none is given).

   When it runs: when an item is spent as it leaves the hand (ItemSlot_SpendAndLetGo, File 2's use_up_item_charge).
   In: slot, the item slot; vecA and vecB, the two sets of numbers, or NULL. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_LetGoOfModel(s32 slot, void *vecA, void *vecB) {
    ItemSlot *it = &gRoomItems[(u8)slot];
    ItemObj *o;

    if (it->active == 0) {
        return;
    }
    it->flags &= ~0x20000; /* not in the hand any more */
    o = it->obj;
    if (o == NULL) {
        return;
    }
    o->flags &= ~0x20800;
    o->flags |= 0x180000;
    FIELD(o, s16, 0xC) = 0;
    if (vecA != NULL) {
        memcpy(o->unk20C, vecA, 0xC);
    } else {
        memset(o->unk20C, 0, 0xC);
    }
    if (vecB != NULL) {
        memcpy((u8 *)o + 0x224, vecB, 8);
    } else {
        memset((u8 *)o + 0x224, 0, 8);
    }
}

/* Puts a carried item where its holder stands, 90 units up, marks it with 9 (byte 0x2C) and makes its pick-up area.

   When the game runs it: from a character's item-use task (character_steps_and_update_lists.c), at its start.
   In: index, the item slot. Out: nothing.
   The holder is a player (owner 1-4) or a computer-run character (from 5).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void ItemSlot_PlaceAboveHolder(s32 index) {
    ItemSlot *item = &gRoomItems[(u8)index];
    DrawObjFull *owner;

    if (item->active != 0) {
        if (item->owner != 0) {
            if (item->owner < 5) {
                owner = &gPlayers[item->owner - 1];
            } else {
                owner = Npc_FindByModel(item->owner - 5);
            }
            if (owner != NULL) {
                *(Vec3 *)item->pos = *(Vec3 *)owner->pos;
                item->pos[1] += 90.0f;
            }
            item->unk2C = 9;
            ItemSlot_MakeArea(item);
        }
    }
}

/* Finds, among an item's rows of the combination list, the first of combination kind id: the item it combines with
   that way.

   When it runs: when a character shows the item it holds and when it looks for where to use one (Char_ShowHeldItem,
   Char_FindItemPlaceForUse).
   In: it, the item slot; id, the combination kind wanted; out, where that row's arg goes. Out: the other item's
   number, or 0 when there is none.
   The row is read as three numbers: the other item, the arg, the kind (as ItemCombo).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Item_FindComboByKind(ItemSlot *it, s16 id, s16 *out) {
    s32 r = 0;
    s32 first;
    s32 i;
    s32 n;
    s16 *p;

    if (it == NULL) {
        return 0;
    }
    first = ItemSlot_TypeInfo(it)->combo;
    n = ItemSlot_TypeInfo(it)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    p = (s16 *)gItemCombos + first;
    for (i = 0; i < n; i++, p += 3) {
        if (id == p[2]) {
            r = p[0];
            *out = p[1];
            break;
        }
    }
    return r;
}

/* Gives how large the item screen draws an item's model (its kind's first number over 100); 0.5 for an item number
   out of range. Item numbers from 10000 up count as (id % 100) + 500, as everywhere.
   When it runs: when File 1's item screen sets up the model it shows (setup_item_preview_model).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
f32 ItemType_GetScale(u16 id) {
    f32 r = 0.5f;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = (f32)gItemTypeProps[type].unk0 / 100.0f;
    }
    return r;
}

/* Gives the item screen's first turn angle for an item's model (its kind's second number; the screen calls it rx);
   0 for an item number out of range.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
u16 ItemType_GetMenuTurnX(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = gItemTypeProps[type].unk2;
    }
    return r;
}

/* Gives the item screen's second turn angle for an item's model (its kind's third number; the screen calls it rz);
   0 for an item number out of range.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
u16 ItemType_GetMenuTurnZ(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = gItemTypeProps[type].unk4;
    }
    return r;
}

/* Gives how far up or down the item screen moves an item's model (its kind's fourth number, which can be below
   zero, over 100); 0 for an item number out of range.
   When it runs: when File 1's item screen sets up the model it shows (setup_item_preview_model).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
f32 ItemType_GetMenuRaise(u16 id) {
    f32 r = 0.0f;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = (s16)gItemTypeProps[type].unk6 / 100.0f;
    }
    return r;
}

/* Online: tells the other players' machines that an item operation happened at a place (message 9).

   When it runs: when a placed item 0x3201 is put down in the room (Item_DeployType3201IfRoom).
   In: a, the item slot; b, the player; c, the operation (Item_RunRemoteOperation lists them); pos, the
   place. Out: nothing. Nothing is sent outside an online game.

   Written this way so it rebuilds the original exactly; the game plays the same. match: the original reserves 0x30
   bytes of locals (the message is the first 0x14).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Item_SendOperationWithPosition(u16 a, u8 b, u8 c, Vec3 *pos) {
    u8 m[48];

    if (is_session_submode_1_or_2()) {
        m[0] = 9; /* message 9: an item operation */
        m[1] = 0x14; /* its length in bytes */
        *(u16 *)(m + 4) = a;
        m[6] = b;
        m[7] = c;
        *(Vec3 *)(m + 8) = *pos;
        Session_SendMessage(5, m, 0, 4);
    }
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_10_f2.c. */
/* Online: does on this machine an item operation another player's machine reported.

   In: slot, the item slot; who, the character (0-3 a player, from 4 a computer-run one); op, the operation; pos, the
   place (for operation 3). Out: nothing.
   The operations: 0 use one, 1 use it by its kind (ItemSlot_UseOnceByKind), 2 take it out and close the gap, 3
   place item 0x3201 in the room, 4 remove a placed item 0x3200, 5 turn it into its next item.
   Name: worked out from what it does; one name for this function in both games (File 2's copy is in
   inventory_10_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
void Item_RunRemoteOperation(s32 slot, u8 who, u8 op, f32 *pos) {
    DrawObjFull *o;

    if (is_session_submode_1_or_2()) {
        if (who < 4) {
            o = &gPlayers[who];
        } else {
            o = Npc_FindByModel(who - 4);
        }
        switch (op) {
        case 0:
            ItemSlot_UseOne(o, slot);
            break;
        case 1:
            ItemSlot_UseOnceByKind(o, slot);
            break;
        case 2:
            ItemSlot_UseUpAndCloseGap(o, slot);
            break;
        case 3:
            convert_item_3201_to_3200(o, slot, pos);
            break;
        case 4:
            ItemSlot_RemoveIfType3200(slot);
            break;
        case 5:
            ItemSlot_TurnIntoNextItem(o, slot);
            break;
        }
    }
}

/* Removes a placed item 0x3200 and tells the other players' machines (operation 4).

   When it runs: when File 1's leechman takes or chases a placed item (leechman_steps_f1.c, leechman_find_target_f1.c).
   In: slot, the item slot. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void ItemSlot_FreeType3200AndSendOp4(s32 slot) {
    u8 id = slot;

    ItemSlot_RemoveIfType3200(id);
    Item_SendOperation(id, 0, 4);
}

/* Removes the item in a slot, model and all, when it is a placed item 0x3200; any other item is left alone.
   When it runs: from ItemSlot_FreeType3200AndSendOp4 and when another machine's item operation arrives.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void ItemSlot_RemoveIfType3200(s32 slot) {
    if (gRoomItems[(u16)slot].itemId == 0x3200) {
        ItemSlot_RemoveActor(slot);
        ItemSlot_Free(slot);
    }
}

/* Finds an item of one number lying in one room (nobody carries it, flag 1 on).

   When the game runs it: when the leech man looks for an item to go for.
   In: group, the room; content, the item number. Out: the first such item slot, or 0 when there is none.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
u8 ItemSlot_FindUnownedFlagged(u8 group, u16 content) {
    s32 i;
    u8 r = 0;
    ItemSlot *it = gRoomItems;

    for (i = 0; i < 256; i++, it++) {
        if (it->active != 0 && it->owner == 0 && (it->flags & 1) != 0 && (u8)it->room == group &&
            it->itemId == content && it->owner == 0) {
            r = i;
            break;
        }
    }
    return r;
}

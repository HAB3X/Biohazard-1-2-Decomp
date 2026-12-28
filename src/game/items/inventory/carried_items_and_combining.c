// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > inventory > carried_items_and_combining.c */
/* The items a character carries: taking one out of play, using it up, picking it up, showing it in the hand, and
   combining two of them (the "combine" command on the item screen).

   How to read this file. Every item in the game, lying in the room or carried, has a numbered "item slot", a record in
   the list gRoomItems (256 records). A slot says which item it is (itemId), how many it holds (count: bullets, uses),
   who carries it (owner: the player's number + 1; 0 when it lies in the room), and its "thing": the model drawn in the
   room or in a hand (obj). Each kind of item also has a row of facts in gItemInfo (ItemSlot_TypeInfo finds it): the
   largest count it can hold (max), what it turns into, and yes/no "flags" (one bit each of a number).

   How combining works. Item_FindCombine looks the pair up in the combination list gItemCombos and gives a "kind" (what
   sort of combination it is) and an "arg" (usually the item the result becomes). Item_Combine then runs the function
   for that kind. Each kind's function answers: 0 nothing happened, 1 both items stay, 2 the first item was used up,
   3 the second item was used up.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
#include "item_bank_step.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "game_game_flow_decls.h"
#include "game_items_decls.h"
#include "game_items_inventory_types.h"
#include "game_items_room_items_decls.h"
#include "game_items_inventory_f1_decls.h"
#include "enums/item_id.h"
#include "world_state.h"

/* The combination list: for each item kind, the items it combines with and how (ItemCombo rows). */
extern u8 gItemCombos[0x300];


s32 Zone_Free();

void ItemSlot_RemoveActor(u8 i);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 a);
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s32 ItemSlot_MergePair(ItemSlot *a, ItemSlot *b);
s32 Combine_SwapCounts(ItemSlot *a, ItemSlot *b);
s32 Combine_FillFirst(ItemSlot *a, ItemSlot *b);
void ItemSlot_ChangeItem(u8 slot, s32 id);
s32 Combine_ChangeLauncherRounds(ItemSlot *a, ItemSlot *b, s32 item);
s32 Combine_UseMedicalSet(ItemSlot *a, ItemSlot *b, s16 arg);
s32 ItemCombine_UseVinylTape(ItemSlot *a, ItemSlot *b, s32 arg);
s32 Combine_UseJunkParts(ItemSlot *a, ItemSlot *b, s16 arg);
s32 ItemSlot_ChangeWithFollowUp(ItemSlot *a, ItemSlot *b, s16 arg);
s16 Item_FindTapeCombine(ItemSlot *a, ItemSlot *b, s16 *arg);
void Item_RecordCombineInFile(s16 kind, s16 arg, s16 x, DrawObjFull *o);
s8 Item_Combine(u8 ia, u8 ib);
void queue_actor_weapon_sound_bank(DrawObjFull *o);
#ifdef VERSION_F2
void func_1DABC0(DrawObjFull *o);
#endif
void ItemSlot_Remove(u8 i);
void ItemSlot_SetItem(ItemSlot *e, s16 id);

/* Takes item slot i's model out of the room, and the area around it where a player can pick it up. The slot itself
   stays: the item still exists.

   When the game runs it: whenever an item stops being drawn where it was (picked up, used up, swapped).
   In: i, the item slot. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_RemoveActor(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        /* Its model goes back to the pool of free item models. */
        if (e->obj != NULL) {
            ItemActor_Free(e->obj);
            e->obj = NULL;
        }
        /* Its pick-up area goes too. */
        if (e->proxy != 0) {
            Zone_Free(e->proxy);
            e->proxy = 0;
        }
    }
}

/* Puts a held item away: its model leaves the hand, and flag 0x20000 ("shown in the hand") goes off.

   When it runs: when a character lets go of or swaps its item (Char_LetGoOfItem), when a partner changes items, and
   when a room item's model updates.
   In: i, the item slot. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_PutAway(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        ItemSlot_RemoveActor(i);
        e->flags &= ~0x20000;
    }
}
s32 Item_CanTake(u16 who, u8 item);

/* Combination kind 1 (and 2, 22, 23 the other way round): b tops up a's stack, for example loose bullets into a gun.

   In: a, the item topped up; b, the item poured in. Out: 0 when a is full already or b is empty; 1 when a was topped
   up; 3 when b was emptied and used up.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max;
    s16 n;

    if (b->count <= 0) {
        return 0;
    }
    max = ItemSlot_TypeInfo(a)->max;
    if (a->count < max) {
        /* Pour all of b into a; whatever goes over a full stack stays in b. */
        n = a->count + b->count;
        if (max < n) {
            a->count = max;
            n -= max;
        } else {
            a->count = n;
            n = 0;
        }
        b->count = n;
        r = 1;
        /* An empty b is used up. */
        if (b->count <= 0) {
            ItemSlot_UseUp(b->index);
            r = 3;
        }
    }
    return r;
}
#ifdef VERSION_F2
/* File 2's combination kinds 24 and 25 (Item_Combine's list in item_combine_f2.c; which items the tables give these
   kinds is not checked yet): b adds 8 to a's count (never past a full stack), and b is used up.

   In: a, the item topped up; b, the item used. Out: 3 when b was used up; 0 when a is full already.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 ItemCombine_AddEight(ItemSlot *a, ItemSlot *b) {
    s32 r = 0;
    s16 max = ItemSlot_TypeInfo(a)->max;

    if (a->count < max) {
        a->count += 8;
        if (max < a->count) {
            a->count = max;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}
/* Each item slot's item number, read here 30 words (one slot record) apart. */
extern u16 gRoomItemId[];

/* Takes the item in slot i out of the game when it is one of three single-use items (0x2CF7, 0x2B01, 0xA1; not named
   yet). Any other item is left alone. The first two numbers are far above every item number in enums/item_id.h (the
   highest is near 0x1D0), so they may never match an item; 0xA1 is not in that list either.

   When it runs: when another machine's item operation arrives (Item_RunRemoteOperation) and when File 2 sends a room
   item's removal (RoomItem_SendRemove).
   In: i, the item slot. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomItem_RemoveSingleUse(u16 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0 && (gRoomItemId[i * 0x1E] == 0x2CF7 || gRoomItemId[i * 0x1E] == 0x2B01
            || gRoomItemId[i * 0x1E] == 0xA1)) {
        ItemSlot_RemoveActor((u8)i);
        ItemSlot_Free((u8)i);
    }
}
#endif

/* Combination kinds 4, 5 (and 6 the other way round): a turns into another item, and b is used up.

   In: a, the item that changes; b, the item used up; arg, the item a becomes (below 0: no change). Out: 3 when it
   happened, 0 when not.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Combination kinds 9 and 10: a turns into another item, and b stays as it is.

   When it runs: when the player combines two items of these kinds on the item screen (Item_Combine).
   In: a, the item that changes; b, the other item; arg, the item a becomes (below 0: no change). Out: 1 when it
   happened, 0 when not.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s8 Combine_ChangeKeep(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        r = 1;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/item_combine_lookup_f2.c. */
/* Says whether two items can be combined, and how.

   What the player sees: when David (character 4) carries both items, some pairs (a knife, pipe, pole or stick with
   another thing, for example) combine his own way, with his vinyl tape (Item_FindTapeCombine). Every other pair
   is looked up in a's rows of the combination list.
   When the game runs it: when the player picks two items to combine, and when the game checks whether two can be.
   In: a and b, the two item slots; arg, where the answer's extra number goes (usually the item the result becomes).
   Out: the combination kind (Item_Combine runs it), or 0 when they do not combine.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg) {
    s16 kind = 0;
    s16 *info;
    s32 first;
    ItemCombo *c;
    s32 i;
    s32 n;

    /* Two items are needed, and an item cannot combine with itself. */
    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
    /* Both carried by player characters (owner 1-4), and both by David: some items have his own combinations. */
    if ((u16)a->owner < 5 && (u16)b->owner < 5 && gPlayers[(u16)a->owner - 1].character == 4 &&
        gPlayers[(u16)b->owner - 1].character == 4) {
        switch (a->itemId) {
        case ITEM_PESTICIDE_SPRAY:
        case ITEM_KITCHEN_KNIFE:
        case ITEM_IRON_PIPE:
        case ITEM_LONG_POLE:
        case ITEM_WOODEN_STICK:
        case ITEM_CONCRETE_PIECE:
        case ITEM_LIGHTER:
        case ITEM_BATTERY:
            kind = Item_FindTapeCombine(a, b, arg);
            if (kind != 0) {
                return kind;
            }
            break;
        }
    }
    /* Otherwise look through a's rows of the combination list for a row naming b. */
    first = ItemSlot_TypeInfo(a)->combo;
    n = ItemSlot_TypeInfo(a)->combos;
    if (first < 0 || n <= 0) {
        return 0; /* a combines with nothing */
    }
    for (i = 0, c = (ItemCombo *)((s16 *)gItemCombos + first); i < n; i++, c++) {
        if (b->itemId == c->with) {
            *arg = c->arg;
            kind = c->kind;
            break;
        }
    }
    return kind;
}

/* Combination kind 17, David's tape: one length of the vinyl tape he carries is spent, a turns into a new item (a
   home-made weapon) and b is used up.

   In: a and b, the two items; arg, the item a becomes. Out: 3 when it happened, 0 when not (a's owner is not a player,
   or arg is below 0).
   The flame spray (item 0x1D, made from the pesticide spray and a lighter) keeps the count of the pesticide spray.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 ItemCombine_UseVinylTape(ItemSlot *a, ItemSlot *b, s32 arg) {
    s32 r = 0;
    s16 count = 1;
    s32 i;
    DrawObjFull *o;
    s16 k;

    if (a->owner > 4) {
        return r; /* only a player's character can do this */
    }
    k = arg;
    if (k >= 0) {
        o = &gPlayers[a->owner - 1];
        /* Find his tape among his 32 extra carried items and spend one length; empty tape is let go and used up. */
        for (i = 0; i < 32; i++) {
            u8 n = o->extraItems[i];

            if (n != 0) {
                ItemSlot *s = &gRoomItems[n];

                if (s->active != 0 && s->itemId == ITEM_VINYL_TAPE && s->count > 0) {
                    s->count--;
                    if (s->count <= 0) {
                        Char_LetGoOfItem(o, o->extraItems[i]);
                        ItemSlot_UseUp(o->extraItems[i]);
                    }
                    break;
                }
            }
        }
        /* The flame spray takes over the pesticide spray's count, whichever of the two was the spray. */
        if (k == 0x1D) {
            if (a->itemId == ITEM_PESTICIDE_SPRAY) {
                count = a->count;
            } else {
                count = b->count;
            }
        }
        ItemSlot_ChangeItem(a->index, arg);
        if (k == 0x1D) {
            a->count = count;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Says how the items in two slots combine (Item_FindCombine), without combining them.

   When the game runs it: when the item screen or a partner checks whether two items can be combined.
   In: ia and ib, the two item slots. Out: the combination kind; 0 when they do not combine or a slot is empty.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 Item_GetCombineKind(u8 ia, u8 ib) {
    ItemSlot *a = &gRoomItems[ia];
    ItemSlot *b = &gRoomItems[ib];
    s16 arg;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    return Item_FindCombine(a, b, &arg);
}
/* Combines two carried items.

   What the player sees: two items picked on the item screen become one (bullets go into a gun, herbs mix, David makes
   a weapon, and so on).
   When the game runs it: when the player, or a partner, combines two items.
   In: ia and ib, the two item slots. Out: 0 nothing happened; 1 both items stay; 2 the first (ia) was used up; 3 the
   second (ib) was used up.

   Pieces: Item_FindCombine says which kind of combination it is; the switch runs that kind's function. A kind with an
   even number is usually the same as the one before it with the two items the other way round, so its answer 3 ("the
   item passed second was used up") becomes 2 here. Kind 21 does not exist. Last, a combination that happened is
   recorded in the player's file (Item_RecordCombineInFile).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
#ifndef VERSION_F2   /* File 2 still lacks names for three of the functions it calls */
s8 Item_Combine(u8 ia, u8 ib) {
    s8 r = 0;
    s16 kind;
    s16 x = 0;
    s16 arg;
    ItemSlot *a = &gRoomItems[ia];
    ItemSlot *b = &gRoomItems[ib];

    /* Both slots must hold an item (their first byte is "active"). */
    if (*(s8 *)a == 0 || *(s8 *)b == 0) {
        return 0;
    }
    /* Both must be carried by someone. */
    if (a->owner != 0 && b->owner != 0) {
        kind = Item_FindCombine(a, b, &arg);
        switch ((u8)kind) {
        case 1: /* b tops up a */
            r = Combine_TopUp(a, b);
            break;
        case 2: /* a tops up b */
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 3: /* two stacks of the same item join */
            r = ItemSlot_MergePair(a, b);
            break;
        case 4: /* a changes, b is used up */
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 5:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 6: /* b changes, a is used up */
            r = Combine_ChangeUseUp(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 7: /* a changes and the count is split */
            r = Combine_ChangeLauncherRounds(a, b, arg);
            break;
        case 8:
            r = Combine_ChangeLauncherRounds(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 9: /* a changes, b stays */
            r = Combine_ChangeKeep(a, b, arg);
            break;
        case 10:
            r = Combine_ChangeKeep(b, a, arg);
            break;
        case 11: /* the two counts change places */
            r = Combine_SwapCounts(a, b);
            break;
        case 12:
            r = Combine_SwapCounts(b, a);
            break;
        case 13: /* a is filled up from b */
            r = Combine_FillFirst(a, b);
            break;
        case 14:
            r = Combine_FillFirst(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 15: /* George's medicine mixing; x keeps the item that went in, for the file */
            x = b->itemId;
            r = Combine_UseMedicalSet(a, b, arg);
            break;
        case 16:
            x = a->itemId;
            r = Combine_UseMedicalSet(b, a, arg);
            break;
        case 17: /* David's tape */
            r = ItemCombine_UseVinylTape(a, b, arg);
            break;
        case 18:
            r = Combine_UseJunkParts(a, b, arg);
            break;
        case 19:
            r = Combine_UseJunkParts(b, a, arg);
            if (r == 2) {
                r = 3;
            }
            break;
        case 20: /* a changes, then a second change follows */
            r = ItemSlot_ChangeWithFollowUp(a, b, arg);
            break;
        case 22:
            r = Combine_TopUp(a, b);
            break;
        case 23:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        }
        /* Something happened: note it in the file of whoever still holds an item (a, else b). */
        if (r != 0) {
            DrawObjFull *o;

            if (*(s8 *)a != 0) {
                o = &gPlayers[a->owner - 1];
            } else {
                o = &gPlayers[b->owner - 1];
            }
            Item_RecordCombineInFile(kind, arg, x, o);
        }
    }
    return r;
}
#endif

/* Uses up a carried item for good: its model goes and its slot is freed. An item lying in the room is left alone.

   In: i, the item slot. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_UseUp(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0 && (u16)e->owner != 0) {
        ItemSlot_RemoveActor(i);
        ItemSlot_Free(e->index);
    }
}

/* Puts a carried item's model in its holder's hand.

   What the player sees: the character now holds the item (a gun, a pipe) in the hand.
   When the game runs it: when a character takes an item in hand (equips it, reloads, starts a room).
   In: i, the item slot. Out: the new model, or NULL when the slot is empty or nobody carries the item.

   Name: worked out from what it does.
   How the games differ: for a weapon, File 1 loads the weapon's sounds with queue_actor_weapon_sound_bank; File 2
   calls its own func_1DABC0.

   Games: Both games.
   Versions: Japanese. */
ItemObj *ItemSlot_ShowInHand(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return NULL;
    }
    if (!((u16)e->owner > 0)) {
        return NULL; /* nobody carries it */
    }
    /* Any old model goes; flag 0x20000 marks it "shown in the hand"; a new model is made for the hand. */
    ItemSlot_RemoveActor(i);
    e->flags |= 0x20000;
    e->obj = ItemActor_New(e->itemId, 0);
    if (e->obj != NULL) {
        ((ItemObj *)e->obj)->flags = e->flags;
        ((ItemObj *)e->obj)->index = i;
    }
    /* Item kinds with flag 1 (weapons) load their sounds for the holder, when the holder is a player. */
    if (ItemSlot_TypeInfo(e)->flags & 1) {
        if ((u16)e->owner <= gCharacterCount) {
#ifdef VERSION_F2
            func_1DABC0(&gPlayers[(u16)e->owner - 1]);
#else
            queue_actor_weapon_sound_bank(&gPlayers[(u16)e->owner - 1]);
#endif
        }
    }
    return e->obj;
}

/* A player picks up an item lying in the room.

   What the player sees: the item vanishes from the floor and is now carried.
   When the game runs it: when a pick-up, a take or a swap goes ahead.
   In: i, the item slot; who, the player's number. Out: 0 the slot is empty; 2 the player cannot take it (Item_CanTake
   says no: no room, for example); 1 the item is now carried.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 ItemSlot_PickUp(u8 i, u16 who) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    e->flags |= 1; /* flag 1 on (what it does is not known yet) */
    if (Item_CanTake(who, i) == 0) {
        return 2;
    }
    /* Now carried by who and no longer in the room; flag 0x800 on and 0x400 off (carried, not lying there). */
    e->owner = who + 1;
    e->inRoom = 0;
    e->flags |= 0x800;
    e->flags &= ~0x400;
    e->unk2C = ItemSlot_TypeInfo(e)->unkC + 2; /* a value from the item's row of facts, plus 2 (not known yet) */
    /* Its model on the floor and its pick-up area go. */
    if (e->obj != NULL) {
        ItemActor_Free(e->obj);
        e->obj = NULL;
    }
    if (e->proxy != 0) {
        Zone_Free(e->proxy);
        e->proxy = 0;
    }
    return 1;
}

/* Takes an item out of the game, carried or not.

   In: i, the item slot. Out: nothing.
   A carried item is used up (ItemSlot_UseUp); an item in the room loses its model and pick-up area and its slot is
   freed.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_Remove(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        if ((u16)e->owner != 0) {
            ItemSlot_UseUp(i);
        } else {
            if (e->obj != NULL) {
                ItemActor_Free(e->obj);
                e->obj = NULL;
            }
            if (e->proxy != 0) {
                Zone_Free(e->proxy);
                e->proxy = 0;
            }
            ItemSlot_Free(e->index);
        }
    }
}

/* Joins two stacks of the same item: a is filled first, whatever does not fit stays in b.

   When it runs: when two items of the same kind are combined (ItemSlot_CombinePair).
   In: a and b, the two stacks. Out: 0 when they are different items; 1 when joined; 2 when b was emptied and
   removed.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 n;
    s16 max;

    if (a->itemId == b->itemId) {
        n = a->count + b->count;
        max = ItemSlot_TypeInfo(a)->max;
        if (max < n) {
            a->count = max;
            b->count = n - max;
        } else {
            a->count = n;
            b->count = 0;
        }
        r = 1;
        if (b->count <= 0) {
            ItemSlot_Remove(b->index);
            r = 2;
        }
    }
    return r;
}

/* A combination where a turns into another item and b is removed, carried or not.

   When it runs: when such a pair is combined (ItemSlot_CombinePair).
   In: a, the item that changes; b, the item removed; arg, the item a becomes (below 0: no change). Out: 2 when it
   happened, 0 when not.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg) {
    s8 r = 0;

    if (arg >= 0) {
        ItemSlot_SetItem(a, arg);
        ItemSlot_Remove(b->index);
        r = 2;
    }
    return r;
}
void Item_SpawnSlotEffects(ItemObj *o);

void Item_SendOperation(u16 a, u8 b, u8 c);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);
void ItemSlot_UseUpAndCloseGap(DrawObjFull *o, u16 slot);

/* Finds the row of facts (gItemInfo) for the kind of item in slot e.

   In: e, the item slot. Out: its row; the blank row (row 128 of gItemInfo) for an empty slot or a slot with no kind
   (kind 0xFF, none).
   Code note: match: it sits here, below the functions that call it, as in the original, so the functions after it
   build the way the original's do.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *e) {
    if (e == NULL || e->active == 0) {
        return &gItemInfo[0x80];
    }
    if (e->type == 0xFF) {
        return &gItemInfo[0x80];
    }
    return &gItemInfo[e->type];
}

/* Uses one of an item the character holds, when a door or thing asks for it (a key, for example).

   What the player sees: the item is used, and when it is the kind that gets used up, its count goes down by one.
   When the game runs it: from the door zones, when the character uses a needed item there.
   In: o, the character; item, the item number. Out: nothing.

   Pieces: look through the four hand slots for that item with flag 0x200 (usable here). The local player's use starts
   the scenario's event for the item. Items with flag 0x40000 (used up when used) lose one, and the other players'
   machines are told (online).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_UseItemById(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[VER(0xC84, 0xC94) + i]; /* the character's item slots, one byte each */
        if (id != 0) {
            it = &gRoomItems[id];
            if (it->itemId == item && (ItemSlot_TypeInfo(it)->flags & 0x200) != 0) {
                /* The player at this machine: the scenario reacts to the item being used. */
                if (is_locally_controlled_actor(o) == 1) {
                    trigger_scenario_event(it->itemId);
                }
                if ((ItemSlot_TypeInfo(it)->flags & 0x40000) == 0) {
                    return; /* this item is not used up by using it */
                }
                Item_SendOperation(it->index, ((u8 *)o)[3], 0); /* (online) tell the others: 0, one used */
                ItemSlot_UseOne(o, it->index);
                break;
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_2_f2.c. */
/* Takes the first copy of an item out of a character's items, when a script takes it (a key handed over, for example).

   In: o, the character; item, the item number. Out: nothing.
   It looks in the four hand slots first, then, for Yoko (character 6), in her rucksack's slots. The other players'
   machines are told (online), and the gap the item leaves is closed up.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_ConsumeItemById(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    /* The four hand slots. */
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[CHR(0xC84) + i];
        if (id != 0) {
            it = &gRoomItems[id];
            if (it->itemId == item) {
                Item_SendOperation(it->index, ((u8 *)o)[3], 2); /* (online) 2: taken out */
                ItemSlot_UseUpAndCloseGap(o, it->index);
                return;
            }
        }
    }
    /* Yoko's extra slots (character 6). */
    if (((u8 *)o)[CHR(0xB98)] == 6) {
        for (i = 1; i < 32; i++) {
            id = ((u8 *)o)[CHR(0xC88) + i];
            if (id != 0) {
                it = &gRoomItems[id];
                if (it->itemId == item) {
                    Item_SendOperation(it->index, ((u8 *)o)[3], 2);
                    ItemSlot_UseUpAndCloseGap(o, it->index);
                    return;
                }
            }
        }
    }
}

/* Turns a carried item into the item its row of facts names as "becomes", when the row allows it (flag 0x80000).

   When the game runs it: when an item changes on use, or a timed item runs out (Char_TickTimedItems).
   In: o, the character holding it; slot, the item slot. Out: 1 when it changed, 0 when not.
   The player at this machine also starts the scenario's event for the item.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_TurnIntoNextItem(DrawObjFull *o, s32 slot) {
    ItemSlot *it;
    s32 r = 0;

    if (o == NULL) {
        return 0;
    }
    it = &gRoomItems[(u16)slot];
    if (it->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        trigger_scenario_event(it->itemId);
    }
    if ((ItemSlot_TypeInfo(it)->flags & 0x80000) != 0) {
        ItemSlot_SetItem(it, ItemSlot_TypeInfo(it)->becomes);
        r = 1;
    }
    return r;
}

#ifdef VERSION_F2
#define ItemSlot_SwapEmptyWeapon func_00589360
#endif

/* Swaps an empty weapon for the item it turns into, with a full count.

   What the player sees: a used-up weapon in the hand changes into its next form; when its model is showing, an effect
   and sound 5 of the character's sound bank play (which sound that is, the code does not show).
   When the game runs it: when a carried weapon (flag 1) that changes (flag 0x80000) has a count of 0 or less.
   In: slot, the item slot; o, the character holding it. Out: 1 when it changed, 0 when not.

   Name: worked out from what it does.
   How the games differ: File 2 plays the effect only for items whose row of facts has the mark 0x02000000 (not known
   yet), takes the lighter's (item 0x1C2)
   model away, and loads the weapon's sounds with its own func_1DABC0.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_SwapEmptyWeapon(u8 slot, DrawObjFull *o) {
    s16 alt;
    u32 fl;
    s32 r = 0;
    ItemSlot *it = &gRoomItems[slot];

    if (it->active == 0) {
        return 0;
    }
    if ((u16)it->owner != 0) {
        fl = ItemSlot_TypeInfo(it)->flags;
        if ((fl & 1) != 0 && (fl & 0x80000) != 0) {
            alt = ItemSlot_TypeInfo(it)->becomes;
            if (it->count <= 0 && alt >= 0) {
                /* The model is in the hand and loaded: show the change. */
                if (it->obj != NULL) {
                    if ((s8)((ItemObj *)it->obj)->modelLoaded == 1) {
#ifdef VERSION_F2
                        if (ItemSlot_TypeInfo(it)->flags & 0x02000000) {
                            Item_SpawnSlotEffects(it->obj);
                            request_actor_sound_or_class1_remap(o, 5);
                        }
#else
                        Item_SpawnSlotEffects(it->obj);
                        request_actor_sound_or_class1_remap(o, 5);
#endif
                    }
                }
                /* Become the new item, full, and load its sounds. */
                ItemSlot_SetItem(it, alt);
#ifdef VERSION_F2
                if (alt == 0x1C2 && it->obj != NULL) {
                    ItemSlot_RemoveActor(slot);
                }
                it->count = ItemSlot_GetFullCount(slot);
                func_1DABC0(o);
#else
                it->count = ItemSlot_GetFullCount(slot);
                queue_actor_weapon_sound_bank(o);
#endif
                r = 1;
            }
        }
    }
    return r;
}

/* Sets size bytes of memory from p onward to zero (nothing when p points nowhere, NULL).

   Code note: match: the original has this zero-fill as a helper of this file's own, copied in where it is used, so
   it sits here rather than in items.c.
   When it runs: the item lists of the world state use it (Item_RemoveFromBankList and the like), and so do some effects
   and speech curves.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void ClearBytes(u8 *p, s32 size) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--size != 0);
    }
}

/* Takes one item out of a player's item list in the world state (gWorldState.bankIds: eight item slots per player;
   where the game shows it is not known yet), and sorts the rest by their kind (0-3). The write-back would stop after
   12 items, though a list holds only 8, so that limit never comes into play.

   When the game runs it: when an item leaves that player, for example when another player takes it.
   In: bank, the player's number (0-3); id, the item slot. Out: 1 when the item was in the list, 0 when not.

   Pieces: sort the list's other items into four piles by kind; when the item was there, write the piles back, kind 3
   first.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s8 Item_RemoveFromBankList(s8 bank, u8 id) {
    u8 ids[4][8];
    s32 n[4];
    s8 found = 0;
    s32 i, j, k;
    u8 s;
    u8 kind;

    ClearBytes((u8 *)n, sizeof(n)); /* every pile starts empty */
    /* Sort the list's items, all but id, into piles by kind. */
    for (i = 0; i < 8; i++) {
        s = gWorldState.bankIds[bank][i];
        if (s != 0) {
            if (s == id) {
                found = 1;
            } else if (gRoomItems[s].active != 0) {
                kind = ItemSlot_TypeInfo(&gRoomItems[s])->unk15[0];
                ids[kind][n[kind]] = s;
                n[kind]++;
            }
        }
    }
    if (found == 0) {
        return 0; /* it was not in the list: leave the list as it was */
    }
    /* Clear the list and write the piles back, kind 3 first. */
    memset(gWorldState.bankIds[bank], 0, 8);
    for (i = 3, k = 0; i >= 0; i--) {
        for (j = 0; j < n[i]; j++) {
            if (k >= 0xC) {
                break;
            }
            gWorldState.bankIds[bank][k++] = ids[i][j];
        }
    }
    return found;
}

/* Sorts a player's item list in the world state (see Item_RemoveFromBankList) by kind again, kind 3 first. As there,
   the write-back would stop after 12 items, more than the list's 8.

   When it runs: after an item leaves a player or is picked up (remove_bank_item, Item_PickUpFromRoom, take_from_owner).
   In: bank, the player's number (0-3). Out: how many items the list now holds.

   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 also drops items the player no longer carries.

   Games: Both games.
   Versions: Japanese. */
s32 Item_RegroupBankList(s8 bank) {
    u8 ids[4][8];
    s32 n[4];
    s32 i, j, k;
    ItemSlot *e;
    u8 s;
    u8 kind;

    ClearBytes((u8 *)n, sizeof(n));
    i = 0;
    /* Sort the list's items into piles by kind. */
    for (; i < 8; i++) {
        s = gWorldState.bankIds[bank][i];
        if (s != 0) {
            e = &gRoomItems[s];
            if (e->active != 0
#ifdef VERSION_F2
                && e->owner == bank + 1
#endif
            ) {
                kind = ItemSlot_TypeInfo(e)->unk15[0];
                ids[kind][n[kind]] = s;
                n[kind]++;
            }
        }
    }
    /* Clear the list and write the piles back, kind 3 first. */
    memset(gWorldState.bankIds[bank], 0, 8);
    for (i = 3, k = 0; i >= 0; i--) {
        for (j = 0; j < n[i]; j++) {
            if (k >= 0xC) {
                break;
            }
            gWorldState.bankIds[bank][k++] = ids[i][j];
        }
    }
    return (s8)k;
}

#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
/* Adds items to a player's item list in the world state (see Item_RemoveFromBankList) and sorts it by kind.

   When the game runs it: when the player uses or drops items (item_actions_use_and_drop.c).
   In: bank, the player's number (0-3); extra, a list of item slots; extraCount, how many. Out: how many were added.

   Pieces: sort the list's items into piles by kind; add each item of extra the player carries whose slot does not
   have the mark 0x40 (ItemSlot_TestFlags; not known yet), at most eight per kind, and clear its "reserved by" mark
   (the player who had set it aside); when any were added, write the piles back, kind 3 first.

   Code note: match: built with a different build setting (optimization level 4), as in the original.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 Item_AppendOwnedToBank(s8 bank, u8 *extra, s32 extraCount) {
    u8 ids[4][8];
    s32 n[4];
    u8 s;
    u8 kind;
    s32 added = 0;
    s32 i, j, k;
    ItemSlot *e;

    ClearBytes((u8 *)n, sizeof(n));
    /* The list's own items, into piles by kind. */
    for (i = 0; i < 8; i++) {
        s = gWorldState.bankIds[bank][i];
        if (s != 0) {
            e = &gRoomItems[s];
            if (e->active != 0) {
                kind = ItemSlot_TypeInfo(e)->unk15[0];
                ids[kind][n[kind]] = s;
                n[kind]++;
            }
        }
    }
    /* The new items the player carries, onto the piles. */
    for (i = 0; i < extraCount; i++) {
        if (extra[i] != 0) {
            e = &gRoomItems[extra[i]];
            if (e->active != 0 && ItemSlot_TestFlags(extra[i], 0x40) == 0 && e->owner == bank + 1) {
                kind = ItemSlot_TypeInfo(e)->unk15[0];
                if (n[kind] < 8) {
                    e->reservedBy = 0;
                    ids[kind][n[kind]] = extra[i];
                    added = (s8)(added + 1);
                    n[kind]++;
                }
            }
        }
    }
    if ((s8)added <= 0) {
        return 0; /* nothing new: leave the list as it was */
    }
    /* Clear the list and write the piles back, kind 3 first, at most eight. */
    memset(gWorldState.bankIds[bank], 0, 8);
    for (i = 3, k = 0; i >= 0; i--) {
        for (j = 0; j < n[i]; j++) {
            if (k >= 8) {
                break;
            }
            gWorldState.bankIds[bank][k++] = ids[i][j];
        }
    }
    return added;
}
#pragma pop

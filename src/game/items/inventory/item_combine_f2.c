// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > inventory > item_combine_f2.c */
/* File 2's combining of two carried items (the item screen's "combine"), and three ways an item's count is spent.

   Words used below: gGame.unkC6 bit 0 is one of the online option screen's choices (apply_option_flags copies it in;
   which choice is not known yet); while it is on, counts do not run down.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "caterpillar_init_f1.h"
#include "enums/item_id.h"

extern u32 gCharacterCount;                /* the players in the session */

ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_SetItem(void *slot, s32 item);
void ItemSlot_ChangeItem(u8 item, s32 id);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void func_1DABC0(DrawObjFull *o);
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *out);
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b);
s32 ItemSlot_MergePair(ItemSlot *a, ItemSlot *b);
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s32 arg);
s8 ItemSlot_ConvertTo(ItemSlot *a, ItemSlot *b, s16 arg);
s8 func_00587A50(ItemSlot *a, ItemSlot *b);
s8 Combine_FillFirst(ItemSlot *a, ItemSlot *b);
s32 Combine_ChangeLauncherRoundsF2(ItemSlot *a, ItemSlot *b, s32 item);
s32 ItemCombine_ReplaceTarget(ItemSlot *item, ItemSlot *target, s32 id);
s32 ItemCombine_UseVinylTapeF2(ItemSlot *a, ItemSlot *b, s32 id);
s32 Combine_UseJunkPartsF2(ItemSlot *a, ItemSlot *b, s32 c);
s32 ItemSlot_ChangeWithFollowUp(ItemSlot *a, ItemSlot *b, s16 arg);
s32 ItemCombine_AddEight(ItemSlot *a, ItemSlot *b);
s8 ItemSlot_TransferCount(ItemSlot *a, ItemSlot *b, s16 n);
void Item_LogPlaceUse(s16 where, s16 item, s16 count, DrawObjFull *who);    /* match: the caller saw a short */

void ItemSlot_LetGoOfModel(s32 slot, void *vecA, void *vecB);

/* Takes one less than step off the item's count (step is the number its caller passes), never leaving less than 1.
   When it runs: when a character fires a weapon that spends several at a time (ItemSlot_UseUpShots, not turned into
   C yet); the player sees the count drop.
   Out: 1 when taken; 0 when the count was already used up; 2, taking nothing, while the online option bit
   (gGame.unkC6 bit 0) keeps counts from running down.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 ItemSlot_SpendCount(ItemSlot *e, s16 step) {
    if (gGame.unkC6 & 1) {
        return 2;
    }
    if (e->count <= 0) {
        return 0;
    }
    e->count -= (s16)(step - 1);
    if (e->count <= 0) {
        e->count = 1;
    }
    return 1;
}

/* Combines two items a character carries, as the player chose on the item screen.

   What the player sees: the two items become one (rounds into a gun, herbs mixed, a launcher's rounds changed ...),
   and the item screen shows the result.
   When the game runs it: when the player picks "combine" with two items.
   In: ia and ib, the two item slots (both carried). Out: 0 nothing happened; 2 ia was used up; 3 ib was used up; 1
   both are left.

   Pieces: Item_FindCombine gives the combination kind and its number (arg); each kind has its own function. Each
   "other way round" kind (2, 6, 8, 10, 12, 14, 16, 19, 23, 25) runs the same function as the kind before it with the
   two items swapped; for 2, 6, 8, 14, 23 and 25 an answer of 3 ("the second item was used up") becomes 2, and for 19
   an answer of 2 becomes 3. Kinds: 1, 2, 22, 23 top one up from the other; 3 merge two stacks; 4-6 change one and
   use the other up; 7, 8 change a grenade launcher's rounds; 9, 10 turn one into another item; 11, 12 swap the two
   counts (func_00587A50); 13, 14 fill the first; 15, 16 the medical set; 17 David's vinyl tape; 18, 19 the junk
   parts; 20 change with a follow-up; 24, 25 add eight. When anything happened, Item_LogPlaceUse
   runs for the owner; it takes the same four values as File 1's Item_RecordCombineInFile, which records the
   combination in the player's file.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 Item_Combine(u8 ia, u8 ib) {
    s8 r = 0;
    s16 kind;
    s16 x = 0;
    s16 arg;
    ItemSlot *a = &gRoomItems[ia];
    ItemSlot *b = &gRoomItems[ib];

    if (*(s8 *)a == 0 || *(s8 *)b == 0) {
        return 0;
    }
    if (a->owner != 0 && b->owner != 0) {
        kind = Item_FindCombine(a, b, &arg);
        switch ((u8)kind) {
        case 1:
            r = Combine_TopUp(a, b);
            break;
        case 2:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 3:
            r = ItemSlot_MergePair(a, b);
            break;
        case 4:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 5:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 6:
            r = Combine_ChangeUseUp(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 7:
            r = Combine_ChangeLauncherRoundsF2(a, b, arg);
            break;
        case 8:
            r = Combine_ChangeLauncherRoundsF2(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 9:
            r = ItemSlot_ConvertTo(a, b, arg);
            break;
        case 10:
            r = ItemSlot_ConvertTo(b, a, arg);
            break;
        case 11:
            r = func_00587A50(a, b);
            break;
        case 12:
            r = func_00587A50(b, a);
            break;
        case 13:
            r = Combine_FillFirst(a, b);
            break;
        case 14:
            r = Combine_FillFirst(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 15:
            x = b->itemId;
            r = ItemCombine_ReplaceTarget(a, b, arg);
            break;
        case 16:
            x = a->itemId;
            r = ItemCombine_ReplaceTarget(b, a, arg);
            break;
        case 17:
            r = ItemCombine_UseVinylTapeF2(a, b, arg);
            break;
        case 18:
            r = Combine_UseJunkPartsF2(a, b, arg);
            break;
        case 19:
            r = Combine_UseJunkPartsF2(b, a, arg);
            if (r == 2) {
                r = 3;
            }
            break;
        case 20:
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
        case 24:
            r = ItemCombine_AddEight(a, b);
            break;
        case 25:
            r = ItemCombine_AddEight(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        }
        if (r != 0) {
            DrawObjFull *o;

            if (*(s8 *)a != 0) {
                o = &gPlayers[a->owner - 1];
            } else {
                o = &gPlayers[b->owner - 1];
            }
            Item_LogPlaceUse(kind, arg, x, o);
        }
    }
    return r;
}

/* Combination kinds 7 and 8: loads other rounds into a grenade launcher or a capsule shooter (kind 8 is kind 7 with
   the two items the other way round).

   When it runs: when the player combines a launcher or shooter with other rounds on the item screen (Item_Combine).
   What the player sees: the launcher now fires the new rounds (b's), as many as it holds; the rounds it had come out
   as a loose box of their own kind (burst, flame, acid, extinguisher or gas rounds for the launchers; for the blue,
   red, green and white shooters, the recovery medicine, hemostat, antidote and antivirus they fire), or b keeps what
   did not fit, or b is used up. Whatever b ends up holding is also capped at b's own full stack.
   In: a, the launcher; b, the rounds loaded; item, the launcher's item number for the new rounds. Out: 0 when a is no
   launcher (or b's count is below 0); 1 when loaded; 3 when b was used up.

   How the games differ: File 1's Combine_ChangeLauncherRounds knows only the grenade launchers, does not cap b's
   count, and does not run func_1DABC0 (a main-program routine not worked out yet) for the player holding a grenade
   launcher.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Combine_ChangeLauncherRoundsF2(ItemSlot *a, ItemSlot *b, s32 item) {
    s16 max;
    s32 r;
    s16 other;
    s16 old;
    s32 id;

    if (b->count < 0) {
        return 0;
    }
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
    case ITEM_CAPSULE_SHOOTER_BLUE:
        id = 0x136;
        break;
    case ITEM_CAPSULE_SHOOTER_RED:
        id = 0x137;
        break;
    case ITEM_CAPSULE_SHOOTER_GREEN:
        id = 0x13A;
        break;
    case ITEM_CAPSULE_SHOOTER_WHITE:
        id = 0x13C;
        break;
    default:
        return 0;
    }
    old = a->count;
    a->count = 0;
    ItemSlot_SetItem(a, item);
    other = b->count;
    if (a->itemId >= ITEM_GRENADE_LAUNCHER_BURST && a->itemId < ITEM_PESTICIDE_SPRAY && a->owner <= gCharacterCount) {
        func_1DABC0(&gPlayers[a->owner - 1]);
    }
    max = ItemSlot_TypeInfo(a)->max;
    if (max < other) {
        a->count = max;
        other -= max;
    } else {
        a->count = other;
        other = 0;
    }
    r = 1;
    max = ItemSlot_TypeInfo(b)->max;
    if (old > 0) {
        ItemSlot_SetItem(b, id);
        if (max < old) {
            b->count = max;
        } else {
            b->count = old;
        }
    } else if (other > 0) {
        if (max < other) {
            b->count = max;
        } else {
            b->count = other;
        }
    } else {
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Combination kinds 15 and 16: George's medical set used on a herb or a medicine turns it into another with a new
   count. Runs from Item_Combine, when the player combines the medical set with a herb or medicine on the item screen.
   The changes, after the item table's own result (id): a large recovery medicine result becomes the recovery
   medicine with count 3; a large antivirus result becomes the antivirus with count 3; the mixed herb G+G+B keeps the
   table's result with count 2; the mixed herbs G+G (count 2), G+G+G (count 3) and G+R (count 3) become item 0x13A
   (the antidote, by the item list).
   In: item, the medical set (anything else does nothing); target, the item it is used on; id, what it becomes. Out: 1
   when it changed, 0 when not.

   How the games differ: File 1's copy is Combine_UseMedicalSet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 ItemCombine_ReplaceTarget(ItemSlot *item, ItemSlot *target, s32 id) {
    s32 r = 0;

    if (item->itemId != ITEM_MEDICAL_SET) {
        return r;
    }
    if ((s16)id == 0x13B) {
        target->count = 3;
        id = 0x136;
    } else if ((s16)id == 0x13D) {
        target->count = 3;
        id = 0x13C;
    } else if (target->itemId == ITEM_MIXED_HERB_GGB) {
        target->count = 2;
    } else if (target->itemId == ITEM_MIXED_HERB_GG) {
        target->count = 2;
        id = 0x13A;
    } else if (target->itemId == ITEM_MIXED_HERB_GGG) {
        target->count = 3;
        id = 0x13A;
    } else if (target->itemId == ITEM_MIXED_HERB_GR) {
        target->count = 3;
        id = 0x13A;
    }
    if ((s16)id >= 0) {
        ItemSlot_SetItem(target, id);
        r = 1;
    }
    return r;
}

/* Combination kind 17: David makes a new item with his vinyl tape: one length of the tape (item 0x199) he carries is
   spent (the last one goes), a becomes the new item and b is used up. When the new item is the flame spray (item
   0x1D, made from the pesticide spray), it keeps the pesticide spray's count. Runs from Item_Combine, when the player
   combines the two items on the item screen.
   In: a and b, the two items; id, what a becomes (below 0: nothing). Out: 3 when made, 0 when not (a computer-played
   holder, or an empty item).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 ItemCombine_UseVinylTapeF2(ItemSlot *a, ItemSlot *b, s32 id) {
    s32 r = 0;
    s16 count = 1;
    s32 i;
    DrawObjFull *o;
    s16 k;

    if (a->owner > 4) {
        return r;
    }
    if (a->count <= 0 || b->count <= 0) {
        return 0;
    }
    k = id;
    if (k >= 0) {
        o = &gPlayers[a->owner - 1];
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
        if (k == 0x1D) {
            if (a->itemId == ITEM_PESTICIDE_SPRAY) {
                count = a->count;
            } else {
                count = b->count;
            }
        }
        ItemSlot_ChangeItem(a->index, id);
        if (k == 0x1D) {
            a->count = count;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Moves count between two carried items during a loading action, by how they combine: kind 13 fill the first, 11 and
   12 swap the two counts (func_00587A50), 1 move up to n, the amount asked for (ItemSlot_TransferCount). Only items
   whose row has flag 1 (a weapon), 0x400 or 0x800 (two kinds not named yet), and also flag 0x100000 (counts can
   move), take part. Runs from Char_UseItem during the loading steps; the player sees one count go up and the other
   down.
   Out: what the move answered; 0 when nothing moved.

   How the games differ: File 1 has its own copy of the same name.
   Name: worked out from what it does.

   Games: File 2 only.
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
        if ((flags & 0xC01) && (flags & 0x100000)) {
            b = &gRoomItems[other];
            if (b->active != 0 && b->owner != 0) {
                s16 k = Item_FindCombine(a, b, &out);

                if (k == 13) {
                    result = Combine_FillFirst(a, b);
                } else if (k == 11) {
                    result = func_00587A50(a, b);
                } else if (k == 12) {
                    result = func_00587A50(b, a);
                } else if (k == 1) {
                    result = ItemSlot_TransferCount(a, b, n);
                }
            }
        }
    }
    return result;
}

/* Spends one of the item in slot i as it is thrown, and lets go of its model (ItemSlot_LetGoOfModel, given the two
   groups of numbers that steer the flying model: three in vecA, two in vecB).
   When it runs: when a character throws the item it holds (File 2's Char_ThrowHeldItem, and a routine beside it; both
   not turned into C yet); the player sees the item fly from the hand.
   Out: 0 the slot is empty; 2 some are left (or the online option bit gGame.unkC6 bit 0 keeps them); 1 the last one
   is gone.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 use_up_item_charge(s32 i, void *vecA, void *vecB) {
    ItemSlot *e = &gRoomItems[i & 0xFF];

    if (e->active == 0) {
        return 0;
    }
    if (gGame.unkC6 & 1) {
        ItemSlot_LetGoOfModel(i, vecA, vecB);
        return 2;
    }
    e->count--;
    ItemSlot_LetGoOfModel(i, vecA, vecB);
    return e->count <= 0 ? 1 : 2;
}

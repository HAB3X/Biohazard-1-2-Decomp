// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > inventory > carried_items_and_combining.c */
/* GAME.BIN: the items a character carries: taking one out of play, using it up, picking it up and showing it in hand,
   and combining two of them (mixing): topping up or merging stacks, turning one item into another, and the herb case's
   charges. Item_Combine is where a combination starts; Item_FindCombine says which way two items combine. */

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

extern u8 gItemCombos[0x300];


s32 Zone_Free();

void ItemSlot_RemoveActor(u8 i);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 a);
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s32 ItemSlot_MergePair(ItemSlot *a, ItemSlot *b);
s32 swap_pair_quantities(ItemSlot *a, ItemSlot *b);
s32 fill_first_quantity(ItemSlot *a, ItemSlot *b);
void ItemSlot_ChangeItem(u8 slot, s32 id);
s32 ItemSlot_ReplaceAndSplitCount(ItemSlot *a, ItemSlot *b, s32 item);
s32 replace_target_content(ItemSlot *a, ItemSlot *b, s16 arg);
s32 ItemCombine_UseVinylTape(ItemSlot *a, ItemSlot *b, s32 arg);
s32 consume_type19a_quantity(ItemSlot *a, ItemSlot *b, s16 arg);
s32 ItemSlot_ChangeWithFollowUp(ItemSlot *a, ItemSlot *b, s16 arg);
s16 Item_ClassifyBank199Recipe(ItemSlot *a, ItemSlot *b, s16 *arg);
void record_local_actor_resource_recipe(s16 kind, s16 arg, s16 x, DrawObjFull *o);
s8 Item_Combine(u8 ia, u8 ib);
void queue_actor_weapon_sound_bank(DrawObjFull *o);
#ifdef VERSION_F2
void func_1DABC0(DrawObjFull *o);
#endif
void ItemSlot_Remove(u8 i);
void ItemSlot_SetItem(ItemSlot *e, s16 id);

/* Removes item slot i's thing and pick-up area.
   Both games. */
void ItemSlot_RemoveActor(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        if (e->obj != NULL) {
            ItemActor_Free(e->obj);
            e->obj = NULL;
        }
        if (e->proxy != 0) {
            Zone_Free(e->proxy);
            e->proxy = 0;
        }
    }
}

/* Takes item slot i out of play: ItemSlot_RemoveActor, and flag 0x20000 cleared.
   Both games. */
void ItemSlot_PutAway(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        ItemSlot_RemoveActor(i);
        e->flags &= ~0x20000;
    }
}
s32 Item_CanTake(u16 who, u8 item);

/* Combine kind: b's count tops up a's stack; 1, or 3 when b is used up (0: a is full already).
   Both games. */
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max;
    s16 n;

    if (b->count <= 0) {
        return 0;
    }
    max = ItemSlot_TypeInfo(a)->max;
    if (a->count < max) {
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
        if (b->count <= 0) {
            ItemSlot_UseUp(b->index);
            r = 3;
        }
    }
    return r;
}
#ifdef VERSION_F2
/* Combine kind (File 2 only): b adds 8 to a's stack, up to a full one, and is used up (3); 0 when a is full already.
   File 2 only. */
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
extern u16 gRoomItemId[];

/* Takes the item in slot i out of the room when it is one of the three single-use ids (0x2CF7, 0x2B01, 0xA1).
   File 2 only. */
void RoomItem_RemoveSingleUse(u16 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0 && (gRoomItemId[i * 0x1E] == 0x2CF7 || gRoomItemId[i * 0x1E] == 0x2B01
            || gRoomItemId[i * 0x1E] == 0xA1)) {
        ItemSlot_RemoveActor((u8)i);
        ItemSlot_Free((u8)i);
    }
}
#endif

/* Combine kind: a becomes item arg, b is used up (3).
   Both games. */
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Combine kind: a becomes item arg, b stays (1).
   File 1 only. */
s8 Combine_ChangeKeep(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        r = 1;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/item_combine_lookup_f2.c. */
/* How items a and b combine (and its arg): character 4 carrying both has her own ways for some
   (Item_ClassifyBank199Recipe); else a's entries in gItemCombos. 0: they don't.
   File 1 only. */
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg) {
    s16 kind = 0;
    s16 *info;
    s32 first;
    ItemCombo *c;
    s32 i;
    s32 n;

    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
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
            kind = Item_ClassifyBank199Recipe(a, b, arg);
            if (kind != 0) {
                return kind;
            }
            break;
        }
    }
    first = ItemSlot_TypeInfo(a)->combo;
    n = ItemSlot_TypeInfo(a)->combos;
    if (first < 0 || n <= 0) {
        return 0;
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

/* Spends one charge of the vinyl tape (item 0x199, ITEM_VINYL_TAPE) the owner carries, turns a into item arg and uses
   b up;
   3 when it did. Item 0x1D keeps the count of whichever of the two was item 0x1C.
   File 1 only. */
s32 ItemCombine_UseVinylTape(ItemSlot *a, ItemSlot *b, s32 arg) {
    s32 r = 0;
    s16 count = 1;
    s32 i;
    DrawObjFull *o;
    s16 k;

    if (a->owner > 4) {
        return r;
    }
    k = arg;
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
        ItemSlot_ChangeItem(a->index, arg);
        if (k == 0x1D) {
            a->count = count;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* How item slots ia and ib combine (Item_FindCombine); 0 when either is empty.
   Both games. */
s16 Item_GetCombineKind(u8 ia, u8 ib) {
    ItemSlot *a = &gRoomItems[ia];
    ItemSlot *b = &gRoomItems[ib];
    s16 arg;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    return Item_FindCombine(a, b, &arg);
}
/* Combines item slots ia and ib (both carried): Item_FindCombine says how, each way its function;
   0 nothing, 2 ia used up, 3 ib used up (as the combining functions say it).
   File 1 only. */
#ifndef VERSION_F2   /* File 2 still lacks names for three of the functions it calls */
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
            r = ItemSlot_ReplaceAndSplitCount(a, b, arg);
            break;
        case 8:
            r = ItemSlot_ReplaceAndSplitCount(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 9:
            r = Combine_ChangeKeep(a, b, arg);
            break;
        case 10:
            r = Combine_ChangeKeep(b, a, arg);
            break;
        case 11:
            r = swap_pair_quantities(a, b);
            break;
        case 12:
            r = swap_pair_quantities(b, a);
            break;
        case 13:
            r = fill_first_quantity(a, b);
            break;
        case 14:
            r = fill_first_quantity(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 15:
            x = b->itemId;
            r = replace_target_content(a, b, arg);
            break;
        case 16:
            x = a->itemId;
            r = replace_target_content(b, a, arg);
            break;
        case 17:
            r = ItemCombine_UseVinylTape(a, b, arg);
            break;
        case 18:
            r = consume_type19a_quantity(a, b, arg);
            break;
        case 19:
            r = consume_type19a_quantity(b, a, arg);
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
        }
        if (r != 0) {
            DrawObjFull *o;

            if (*(s8 *)a != 0) {
                o = &gPlayers[a->owner - 1];
            } else {
                o = &gPlayers[b->owner - 1];
            }
            record_local_actor_resource_recipe(kind, arg, x, o);
        }
    }
    return r;
}
#endif

/* Uses up the carried item in slot i (ItemSlot_RemoveActor, and its thing).
   Both games. */
void ItemSlot_UseUp(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0 && (u16)e->owner != 0) {
        ItemSlot_RemoveActor(i);
        ItemSlot_Free(e->index);
    }
}

/* Shows the carried item in slot i in its holder's hand (its thing, flag 0x20000); the thing.
   Both games. */
ItemObj *ItemSlot_ShowInHand(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return NULL;
    }
    if (!((u16)e->owner > 0)) {
        return NULL;
    }
    ItemSlot_RemoveActor(i);
    e->flags |= 0x20000;
    e->obj = ItemActor_New(e->itemId, 0);
    if (e->obj != NULL) {
        ((ItemObj *)e->obj)->flags = e->flags;
        ((ItemObj *)e->obj)->index = i;
    }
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

/* Player who picks up the item in slot i: 2 if Item_CanTake says no; else it's carried (its
   thing and collision go), 1.
   Both games. */
s8 ItemSlot_PickUp(u8 i, u16 who) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    e->flags |= 1;
    if (Item_CanTake(who, i) == 0) {
        return 2;
    }
    e->owner = who + 1;
    e->inRoom = 0;
    e->flags |= 0x800;
    e->flags &= ~0x400;
    e->unk2C = ItemSlot_TypeInfo(e)->unkC + 2;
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

/* Removes item slot i: an owned one through ItemSlot_UseUp; else frees its room object and
   unk20 and clears the slot.
   Both games. */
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

/* Combine kind: two stacks of one item become one (a filled first, the rest left in b); 1, or
   2 when b is emptied and removed. 0 for different items.
   Both games. */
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

/* Combine kind: a becomes item arg and b is removed (2).
   Both games. */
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

/* Slot e's item type (the empty one, gItemInfo[0x80], for none). It is static and defined here, after every
   function of the file that sits below it in the original, so the compiler knows which registers it leaves alone
   in the functions below (the original keeps arguments in a2/a3 across calls to it).
   Both games. */
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *e) {
    if (e == NULL || e->active == 0) {
        return &gItemInfo[0x80];
    }
    if (e->type == 0xFF) {
        return &gItemInfo[0x80];
    }
    return &gItemInfo[e->type];
}

/* Uses one of the item the actor holds in its four hand slots when the item can be used up, and tells the others.
   Both games. */
void Char_UseItemById(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[VER(0xC84, 0xC94) + i];
        if (id != 0) {
            it = &gRoomItems[id];
            if (it->itemId == item && (ItemSlot_TypeInfo(it)->flags & 0x200) != 0) {
                if (is_locally_controlled_actor(o) == 1) {
                    trigger_scenario_event(it->itemId);
                }
                if ((ItemSlot_TypeInfo(it)->flags & 0x40000) == 0) {
                    return;
                }
                Item_SendOperation(it->index, ((u8 *)o)[3], 0);
                ItemSlot_UseOne(o, it->index);
                break;
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_2_f2.c. */
/* Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot.
   File 1 only. */
void Char_ConsumeItemById(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[0xC84 + i];
        if (id != 0) {
            it = &gRoomItems[id];
            if (it->itemId == item) {
                Item_SendOperation(it->index, ((u8 *)o)[3], 2);
                ItemSlot_UseUpAndCloseGap(o, it->index);
                return;
            }
        }
    }
    if (((u8 *)o)[0xB98] == 6) {
        for (i = 1; i < 32; i++) {
            id = ((u8 *)o)[0xC88 + i];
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

/* Turns an item slot into the item named in its type when its type allows it; returns 1 if it did.
   Both games. */
s32 transform_resource_to_template_half(DrawObjFull *o, s32 slot) {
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
#define replace_depleted_owned_resource func_00589360
#endif

/* Turns a used-up item into its replacement item with a full count, plays a sound and returns 1.
   Both games. */
s32 replace_depleted_owned_resource(u8 slot, DrawObjFull *o) {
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

/* Here rather than in items.c so that the static ItemSlot_TypeInfo above is known to the compiler. */
/* Fills size bytes at p with zero; nothing when p is null.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the zero-fill is a helper of
   the file's own, inlined with its null test. Both games.
   Games: Both games.
   Versions: Japanese. */
static inline void ClearBytes(u8 *p, s32 size) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--size != 0);
    }
}

/* Takes id out of bank's list of 8 resource ids and regroups the rest by kind (4 kinds, at most 12 kept). 1 when
   id was in the list.
   Both games. */
s8 Item_RemoveFromBankList(s8 bank, u8 id) {
    u8 ids[4][8];
    s32 n[4];
    s8 found = 0;
    s32 i, j, k;
    u8 s;
    u8 kind;

    ClearBytes((u8 *)n, sizeof(n));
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
        return 0;
    }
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

/* Regroups bank's 8 resource ids by kind (kinds 3 down to 0, at most 12) and returns how many there are. File 2 keeps
   only the ids of items the bank's character owns.
   Both games. */
s32 Item_RegroupBankList(s8 bank) {
    u8 ids[4][8];
    s32 n[4];
    s32 i, j, k;
    ItemSlot *e;
    u8 s;
    u8 kind;

    ClearBytes((u8 *)n, sizeof(n));
    i = 0;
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
/* Appends eligible owned item ids from extra into bank's 8-slot list and regroups them by category.
   Written this way so it rebuilds the original exactly; the game plays the same. match: optimization_level 4 keeps
   the slot count check unhoisted before the store. Both games.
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
        return 0;
    }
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

/* BOTH GAMES | game > items > inventory > item_swap_and_health_effects.c */
/* Carried items: swapping a held item for one in the room, using items (healing, sprays), and small questions about
   an item slot (its kind, its full count, its weapon).

   How to read this file: carried_items_and_combining.c's top says what an item slot (gRoomItems) and an item's row
   of facts (gItemInfo) hold. A "character" is a person in the game; "status" is a number of yes/no marks on a
   character (one bit each), such as status bits 1 and 2: two ailments that items cure. Bit 1 is poison (the antidote
   and blue herb cure it) and bit 2 bleeding (the hemostat cures it), as the scenario item tables show
   (api-run/rewrite/reports/item-ids.md). An item's row flags are yes/no marks in its kind's row: 1 a weapon, 4
   healing, 8 put down in the room, 0x10 sets a story flag when taken, 0x40 a kind not named yet. Item 0x3200 is the
   placed Leech Man's item (a scenario's own item; the item list gives numbers from 10000 up no name).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "shot.h"
#include "options.h"
#include "batch_gameplay_step.h"
#include "game_game_flow_decls.h"
#include "enemy_ai.h"
#include "game_items_room_items_decls.h"
#include "game_talk_speech_decls.h"
#include "enums/character.h"
#include "enums/item_id.h"
#include "enums/scenario.h"

/* A carried item's look, by holder kind and the item type's column. */
#ifdef VERSION_F2
extern u8 D_0073039C[][16];
#else
extern s32 D_006EF3AC[][7];
#endif

s32 Item_CanTake(u16 who, u8 item);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_RemoveActor(u8 i);
s32 ItemSlot_TakeUseCost(ItemSlot *it, DrawObjFull *user);
s32 Item_ApplyHealthEffects(ItemSlot *it, DrawObjFull *user);
s32 Item_DeployType3201IfRoom(ItemSlot *it, DrawObjFull *user);
s32 resource_effect_mask40_returns_zero(ItemSlot *it, DrawObjFull *user);
void Player_StartVibration(DrawObjFull *o, s32 a);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void Item_LogUseEvent(ItemSlot *it, s32 mode, DrawObjFull *p);
/* How much health each healing item gives back, by item number. */
extern s16 D_006D62B8[];
void ItemSlot_SetItem(ItemSlot *e, s16 id);

extern ItemInfo D_00717580;     /* (for no type) */
extern u8 *gLastItemObj;

s32 ItemSlot_TurnIntoNextItem(DrawObjFull *o, s32 slot);
void Item_SendOperation(u8 slot, s32 player, s32 value);
void rebind_room_item_to_id(ItemObj *obj, u16 id);
s16 ItemSlot_GetFullCount(u8 i);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);

#ifdef VERSION_F2
/* File 2's own copy of the item rows' "full stack" numbers, one 0x18-byte row per item kind. */
typedef struct {
    s16 max;
    u8 pad[0x16];
} ItemMaxView;
extern ItemMaxView D_0075D108[];
#endif

/* Swaps a carried item for one lying in the room: the room item is now carried, and the carried item lies where the
   room item was.

   What the player sees: the character puts down what it holds and picks up the item on the floor in one go.
   When the game runs it: when a player or partner swaps items at a pick-up spot.
   In: item, the room item's slot; held, the carried item's slot. Out: 1 when swapped; 2 when the holder cannot take
   the room item; 0 when there was nothing to swap.

   Both items are first marked placed (slot flag 1), so both count as in play. The dropped item's look number (which
   of its models it shows) comes from the look table: one row per kind of place it lies, one column per item kind.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 keeps its look table as bytes (D_0073039C) and makes the dropped item's model only
   when it lies in the room the game is showing.

   Games: Both games.
   Versions: Japanese. */
s32 Item_SwapHeldWithRoomItem(u8 item, u8 held) {
    ItemSlot *taken;
    ItemSlot *left;
    s32 result;
#ifndef VERSION_F2
    ItemInfo *info;
#endif

    result = 0;
    taken = &gRoomItems[item];
    left = &gRoomItems[held];
    if (taken->active == 0 || left->active == 0) {
        return 0;
    }
    taken->flags |= 1;
    left->flags |= 1;
    /* Only a room item (no owner) for a carried one (an owner). */
    if (taken->owner == 0 && left->owner != 0) {
        if (!Item_CanTake(left->owner - 1, item)) {
            return 2;
        }
        /* The room item is now the holder's. */
        taken->owner = left->owner;
        taken->unk2C = ItemSlot_TypeInfo(taken)->unkC + 2;
        taken->flags |= 0x800;
        /* The carried item takes the room item's room, place and look, and nobody owns it now.
           Code note: kept this way to rebuild the original exactly: the room number is read as a plain positive
           number and the place kind as a signed one, as the original reads them. */
        *(u8 *)&left->room = *(u8 *)&taken->room;
        left->place = taken->place;
        left->owner = 0;
        left->unk2D = *(s8 *)&taken->unk2D;
        left->flags |= taken->flags & 0xC00;
#ifdef VERSION_F2
        left->unk2C = D_0073039C[(s8)left->unk2D][ItemSlot_TypeInfo(left)->unkC];
#else
        info = ItemSlot_TypeInfo(left);
        left->unk2C = D_006EF3AC[(s8)left->unk2D][info->unkC];
#endif
        taken->flags &= ~0x400;
        /* The dropped item goes where the room item lay (its in-room position when it had one). */
        if (taken->inRoom != 0) {
            *(Vec3 *)left->pos = *(Vec3 *)taken->unk30;
            left->unk14 = 0;
            left->unk16 = taken->unk2E;
            taken->inRoom = 0;
        } else {
            *(Vec3 *)left->pos = *(Vec3 *)taken->pos;
            memcpy(&left->unk14, &taken->unk14, 4);
        }
        /* The picked-up item's floor model goes; the dropped item gets one. */
        ItemSlot_RemoveActor(item);
#ifdef VERSION_F2
        if ((u8)left->room == gOptionsRoom[0])
#endif
        {
            ItemSlot_MakeActor(left);
        }
        result = 1;
    }
    return result;
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_10_f2.c. */
/* Uses one of a carried item, for items that cost something to use (a gun's bullet, for example).

   When the game runs it: when a character fires or swings a weapon (an item whose row has flag 1): from
   Char_ReceiveUpdate for other players, the partners' item code and a Scissor Tail step (apply_item_use_result); the
   player sees the count go down.
   In: item, the item slot; user, the character. Out: 0 nothing happened; 1 one was used; 2 the last one was used and
   the item is gone (only items with row flag 0x40000, "used up when empty", go); 3 the weapon ran out and became its
   empty or broken form (ItemSlot_TakeUseCost answered 3).
   ItemSlot_TakeUseCost answers 1 when one should come off the count.
   Name: worked out from what it does.

   Code note: match: (kept this way to rebuild the original exactly) the parameters are written in the old style,
   below the first line, so the slot number is passed on as the original passes it.

   Games: File 1 only.
   Versions: Japanese. */
s8 Item_UseOne(item, user)
u8 item;
DrawObjFull *user;
{
    u32 flags;
    s8 r;
    s8 res;
    ItemSlot *s;

    s = &gRoomItems[(u8)item];
    r = 0;
    res = 0;
    if (s->active == 0 || s->count <= 0) {
        return 0; /* empty slot, or nothing left */
    }
    if (s->owner != 0) {
        flags = ItemSlot_TypeInfo(s)->flags;
        if (flags & 1) {
            r = ItemSlot_TakeUseCost(s, user);
        }
        if (s->count > 0 && r) {
            if (r == 1) {
                s->count--;
            }
            res = 1;
            /* The last one used: items that get used up go. */
            if (s->count <= 0 && (flags & 0x40000)) {
                ItemSlot_UseUp(item);
                res = 2;
            }
        }
        if (r == 3) {
            res = 3;
        }
    }
    return res;
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_10_f2.c. */
/* Uses an item on a character: a herb or medicine heals, a spray or other item does its own thing.

   What the player sees: the character uses the item (health goes up, an ailment is cured), and the item's count goes
   down; the last one used is gone.
   When the game runs it: when a player or partner uses an item on itself or another character (the item screen,
   the partners' healing code, and another player's update message).
   In: item, the item slot; user, the character it is used on. Out: 0 nothing happened; 1 one was used; 2 the item is
   gone; 3 the item's effect answered 3 (no effect here gives 3 today).

   Pieces: the row's flags pick the effect: 4 healing and curing (Item_ApplyHealthEffects), 8 putting the Leech Man's
   item down in the room (Item_DeployType3201IfRoom), 0x40 (a kind not named yet) an effect that does nothing. The
   effect answers 1 when one should come off the count; 4 counts as "gone". When anything happened and the character
   it was used on is run by this machine, the scenario's event for the item starts.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s8 Item_UseOnCharacter(item, user)
u8 item;
DrawObjFull *user;
{
    u32 flags;
    s8 r;
    s8 res;
    ItemSlot *s;

    s = &gRoomItems[(u8)item];
    r = 0;
    res = 0;
    if (s->active == 0 || s->count <= 0) {
        return 0;
    }
    if (s->owner != 0) {
        flags = ItemSlot_TypeInfo(s)->flags;
        /* Run the item's effect. */
        switch (flags & 0x4C) {
        case 4:
            r = Item_ApplyHealthEffects(s, user);
            break;
        case 8:
            r = Item_DeployType3201IfRoom(s, user);
            break;
        case 0x40:
            r = resource_effect_mask40_returns_zero(s, user);
            break;
        }
        /* It worked: take one off, and the last one goes when the item gets used up. */
        if (s->count > 0 && r) {
            if (r == 1) {
                s->count--;
            }
            res = 1;
            if (is_locally_controlled_actor(user) == 1) {
                trigger_scenario_event(s->itemId);
            }
            if (s->count <= 0 && (flags & 0x40000)) {
                ItemSlot_UseUp(item);
                res = 2;
            }
        }
        if (r == 3) {
            res = 3;
        }
        if (r == 4) {
            res = 2;
        }
    }
    return res;
}

/* Heals and cures a character with a herb or medicine.

   What the player sees: health goes up, an ailment goes away, or (for the Daylight, item 0x138) the controller shakes
   and two lines of text appear.
   When the game runs it: from Item_UseOnCharacter, for items whose row has flag 4 (healing).
   In: it, the item slot; user, the character. Out: 1 when anything happened, 0 when not (no character, or a character
   with any of four status marks, 0x20, 0x40, 0x80 and 0x100 together 0x1E0: states in which it cannot take items now;
   which states they are is not named yet).

   Pieces: the item row's effect number (its first "effect" byte) says what it does: 1 heals (300 health points when
   the character's status has bit 8, otherwise the item's amount from the healing table D_006D62B8, never past full
   health); 2, 4 or 8 sets one of three marks on the character (its flags 0x20, 8 or 0x10; what each does is not
   known yet); 0x10 cures poison (status bit 1); 0x20 stops bleeding (status bit 2). The Daylight sets flag 0x1000
   once. When anything happened, Char_Recover clears the cured ailments and the use is recorded (Item_LogUseEvent).

   Code note: kept this way to rebuild the original exactly: the healing amount is kept as a small (16-bit) number,
   as in the original.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_ApplyHealthEffects(ItemSlot *it, DrawObjFull *user) {
    u16 bits;
    s16 amount;
    s32 ret;
    s32 mode;
    s32 events;

    ret = 0;
    mode = 0; /* which ailments to cure: 2 poison (status bit 1), 4 bleeding (status bit 2) */
    events = 0; /* what happened, for the record */
    if (user == NULL) {
        return 0;
    }
    if (user->status & 0x1E0) {
        return 0;
    }
    bits = ItemSlot_TypeInfo(it)->unkA[0];
    /* Healing, when the character is not at full health. */
    if (user->maxHp > user->hp) {
        if (bits & 1) {
            if (user->status & 8) {
                amount = 300;
            } else {
                amount = D_006D62B8[it->itemId];
            }
            user->hp += amount;
            ret = 1;
            if (user->maxHp < user->hp) {
                user->hp = user->maxHp;
            }
            events |= 1;
        }
    }
    /* One of three marks on the character (what each does is not known yet). */
    if (bits & 0xE) {
        if (bits & 2) {
            user->flags |= 0x20;
        } else if (bits & 4) {
            user->flags |= 8;
        } else if (bits & 8) {
            user->flags |= 0x10;
        }
        ret = 1;
        events |= 2;
    }
    /* Curing poison (status bit 1), when the character has it. */
    if (bits & 0x10) {
        if (user->status & 1) {
            mode |= 2;
            ret = 1;
            events |= 4;
        }
    }
    /* Stopping bleeding (status bit 2), when the character has it. */
    if (bits & 0x20) {
        if (user->status & 2) {
            mode |= 4;
            ret = 1;
            events |= 8;
        }
    }
    /* The Daylight works once (flag 0x1000); the player at this machine gets a shake and two lines of text. */
    if (it->itemId == ITEM_DAYLIGHT) {
        if (!(user->flags & 0x1000)) {
            user->flags |= 0x1000;
            ret = 1;
            if (is_locally_controlled_actor(user) == 1) {
                ItemMenu_CloseStatus();
                Player_StartVibration(user, 6);
                create_text_message_unless_suppressed(0, 0x50, 0x17C, 0x3C, 0x18, get_interaction_prompt_string(0x20));
                create_text_message_unless_suppressed(0, 0x50, 0x198, 0x3C, 0x18, get_interaction_prompt_string(0x21));
            }
        }
    }
    /* Cure what was cured (Char_Recover's number for each mix of ailments), then record the use. */
    if (ret != 0) {
        switch (mode) {
        case 1:
            Char_Recover(user, 1);
            break;
        case 2:
            Char_Recover(user, 2);
            break;
        case 4:
            Char_Recover(user, 3);
            break;
        case 7:
            Char_Recover(user, 4);
            break;
        case 6:
            Char_Recover(user, 5);
            break;
        case 3:
            Char_Recover(user, 6);
            break;
        case 5:
            Char_Recover(user, 7);
            break;
        case 8:
            Char_Recover(user, 8);
            break;
        case 0xF:
            Char_Recover(user, 9);
            break;
        }
        Item_LogUseEvent(it, events, user);
    }
    return ret;
}

/* Breaks a gun: the handgun, the handgun SG or the shotgun turns into its broken copy.

   When the game runs it: from the item actions, when a gun breaks.
   In: id, the item slot. Out: 1 when it broke, 0 when the slot is empty or holds another item.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_BreakGun(u8 id) {
    ItemSlot *e = &gRoomItems[id];
    s16 item;

    if (e->active == 0) {
        return 0;
    }
    if (e->itemId == ITEM_HANDGUN) {
        item = ITEM_BROKEN_HANDGUN;
    } else if (e->itemId == ITEM_HANDGUN_SG) {
        item = ITEM_BROKEN_HANDGUN_SG;
    } else if (e->itemId == ITEM_SHOTGUN) {
        item = ITEM_BROKEN_SHOTGUN;
    } else {
        return 0;
    }
    ItemSlot_SetItem(e, item);
    return 1;
}

/* Finds an item's kind (its row in gItemInfo) from its item number.

   When it runs: when room items and their models are made and when a character shows its held item.
   In: id, the item number; a number from 10000 up counts as its last two digits plus 500. Out: the kind; 0 for a
   number out of range.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Item_TypeOfId(s16 id) {
    if (id >= 10000) {
        id = id % 100 + 500;
    }
    if (id < 0 || id >= 600) {
        return 0;
    }
    return gItemTypeById[id];
}

/* Gives the row of facts for the item in slot i; a blank row (D_00717580, all zeros) for an empty slot or one with no
   kind.
   When it runs: the partners' item and weapon choices use it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemInfo *ItemSlot_GetInfo(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0 || e->type == 0xFF) {
        return &D_00717580;
    }
    return &gItemInfo[e->type];
}

/* Asks whether the item in slot i has the given flags in its row: mask holds the flags asked about, and the answer
   is those of them the item has; 0 for an empty slot or a slot with no kind (kind 0xFF).
   When it runs: the partners' weapon choices and many item checks use it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_TestFlags(u8 i, s32 mask) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return mask & gItemInfo[e->type].flags;
}

/* Takes one off a carried item's count; the last one used, the character lets go of it, its other items close up and
   the item is used up.

   When it runs: when a character uses an item (Char_UseItemById), and online when another machine reports operation
   0, "use one" (Item_RunRemoteOperation); the player sees the count drop or the item vanish.
   In: o, the character; slot, the item slot. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_UseOne(DrawObjFull *o, s32 slot) {
    ItemSlot *e;

    if (o != NULL) {
        e = &gRoomItems[(u16)slot];
        if (e->active != 0) {
            e->count--;
            if (e->count <= 0) {
                Char_LetGoOfItem(o, slot);
                Char_TidyItems(o);
                ItemSlot_UseUp(slot);
            }
        }
    }
}

/* Finds who carries a given item: the first item slot in use, placed (slot flag 1, in play), holding item id and
   carried by someone.

   When the game runs it: when a room script or a room item asks who has an item.
   In: id, the item number; out, where the carrier's player number goes. Out: the item slot, or nothing (NULL) when
   nobody carries it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemSlot_FindOwned(s16 id, s16 *out) {
    ItemSlot *e = gRoomItems;
    s32 i;

    for (i = 0; i < 256; i++, e++) {
        if (e->active != 0 && (e->flags & 1) && e->itemId == id && (u16)e->owner > 0) {
            *out = (u16)e->owner - 1;
            return e;
        }
    }
    return NULL;
}

/* Turns a carried item into another item, with a full count.

   When it runs: when a combination turns an item into another (the Combine_ functions).
   In: i, the item slot; id, the new item number. Out: 1 when it changed; 0 when the slot is empty, already holds id,
   or the item is not carried.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_ChangeItem(u8 i, s16 id) {
    ItemSlot *e = &gRoomItems[i];
    s32 r = 0;

    if (e->active == 0) {
        return 0;
    }
    if (e->itemId == id) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        ItemSlot_SetItem(e, id);
        e->count = ItemSlot_GetFullCount(i);
        r = 1;
    }
    return r;
}

/* Makes slot e hold item id: its kind is looked up, and its model, if it has one, changes to the new item's look.
   When it runs: when an item is used, put down, broken or changed into another.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_SetItem(ItemSlot *e, s16 id) {
    e->itemId = id;
    e->type = Item_TypeOfId(id);
    if (e->obj != NULL) {
        rebind_room_item_to_id(e->obj, id);
    }
}

/* Gives the sound bank (set of sounds) of the weapon in slot i; -1 for an empty slot or an item with none. The item's
   row keeps it in the byte item.h names "weapon" and describes as the weapon sound bank; the weapon kind itself is
   the next byte (ItemSlot_GetWeapon).

   When it runs: when the game loads or plays a character's weapon sounds (load_actor_weapon_sound_bank_sync,
   queue_actor_weapon_sound_bank, play_other_room_character_sound).

   Games: Both games.
   Versions: Japanese. */
s8 func_00584790(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    return gItemInfo[e->type].weapon;
}

/* Gives the weapon kind of the item in slot i (its row in the weapon table gWeapons, kept in the item's row of
   facts); 0 for an empty slot or an item that is no weapon.
   When it runs: the partners' weapon and reload choices use it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 ItemSlot_GetWeapon(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return gItemInfo[e->type].unkF;
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_2_f2.c. */
/* Gives the story flag an item sets when taken: an item whose row has flag 0x10 keeps the flag's number in its row
   (the byte item.h calls unkA). -1 for an empty slot, a slot with no kind (0xFF) or an item without flag 0x10.
   When it runs: when this machine's own character takes such an item (Item_TakeConfirmed, and Char_ReceiveUpdate
   when another machine reports the pick-up); the caller then sets that story flag (FlagBank_Set).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s8 get_resource_template_signed_byte(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (ItemSlot_TestFlags(i, 0x10) == 0) {
        return -1;
    }
    return (s8)gItemInfo[e->type].unkA[0];
}

/* Gives a full count of the item in slot i (a full gun, a full spray); 0 for an empty slot.

   When it runs: the partners' reload and combine choices use it, and so do item changes.
   Name: worked out from what it does.
   How the games differ: File 1's timed item 0x3717 (a Decisions, Decisions item of its own; see Char_TickTimedItems)
   is full at 600 frames at 30 a second (normal play, halfRate on) or 1200 at 60 a second: 20 seconds either way.
   File 2 reads the count from its own copy of the rows' full-stack numbers (D_0075D108).

   Games: Both games.
   Versions: Japanese. */
s16 ItemSlot_GetFullCount(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
#ifdef VERSION_F2
    return D_0075D108[e->type].max;
#else
    if (e->itemId == 0x3717) {
        return gOptions.halfRate != 0 ? 0x258 : 0x4B0;
    }
    return gItemInfo[e->type].max;
#endif
}

/* Sorts the item in slot i into one of four classes by its row's flags: 1 (flag 4, a healing item), 2 (flag 1, a
   weapon), 3 (flag 2, a kind not named yet), 4 anything else; 0 for an empty slot.
   When it runs: when an item's place is recorded or its map mark taken away (item_actions.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_GetClass(u8 i) {
    ItemSlot *e = &gRoomItems[i];
    u32 flags;
    s32 r;

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    flags = gItemInfo[e->type].flags;
    if (flags & 4) {
        r = 1;
    } else if (flags & 1) {
        r = 2;
    } else if (flags & 2) {
        r = 3;
    } else {
        r = 4;
    }
    return r;
}

/* Hides or shows the model of the item in slot i (a held item during an animation, for example). The model's
   "hidden" flag (0x80000000, its highest bit) stops it being drawn (ItemActor_Update).

   When it runs: in the steps where a character uses its hand item on something (player_f1.c, push_and_scripted.c).
   In: i, the item slot; on, 0 to hide it, anything else to show it again. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_SetModelShown(u8 i, s8 on) {
    ItemSlot *e = &gRoomItems[i];
    ItemObj *o;

    if (e->active == 0) {
        return;
    }
    o = e->obj;
    if (o == NULL) {
        return;
    }
    if (on == 0) {
        o->flags |= 0x80000000;
    } else {
        o->flags &= 0x7FFFFFFF;
    }
}

/* The kind of item model looked for below, and how far above or below the point it may lie. */
#ifdef VERSION_F2
#define NEAR_ITEM_KIND 0x2B01
#define NEAR_ITEM_HEIGHT 200.0f
#else
#define NEAR_ITEM_KIND 0x3200
#define NEAR_ITEM_HEIGHT 100.0f
#endif

/* Finds the nearest item model of one kind to a point, for enemies that go for it: in File 1 the placed Leech Man's
   item 0x3200, in File 2 item 0x2B01 (a scenario's own item; the item list gives it no name).

   When the game runs it: File 1's Leech Man and tentacle tips heading for the item (Leechman_ChaseItem,
   TentacleTip_SeekItem and others); File 2's enemies going for it or eating it (Enemy_GoToNearestItem,
   Enemy_EatNearestItem).
   In: pos, the point; out, where the model's position goes. Out: the item slot of the nearest one, or 0 when there is
   none within 100 game units up or down (File 2: 200).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out) {
    /* Code note: kept this way to rebuild the original exactly: the search is written as jumps back to its start
       rather than as a plain loop, the only form that gives the original's machine code. */
    f32 best = 10000; /* the nearest so far: none yet */
    u8 r = 0;
    u8 *p;
    u8 *hit = NULL;
    f32 d;

    /* Walk the list of item models, from the last one made back through each one's link to the one made before it. */
    p = gLastItemObj;
    goto test;
loop:
    /* In use, loaded, the right kind, its slot still in use, and near enough in height. */
    if ((s8)p[0] != 0 && (s8)p[1] != 0 && FIELD(p, u16, 0x36) == NEAR_ITEM_KIND && *(s8 *)&gRoomItems[p[0x240]] != 0 &&
        flAbs(pos[1] - FIELD(p, f32, 0x204)) < NEAR_ITEM_HEIGHT) {
        d = flvecCalcDistance(pos, (f32 *)(p + 0x200));
        if (d < best) {
            best = d;
            hit = p;
        }
    }
    p = FIELD(p, u8 *, 0x1C);
test:
    if (p != NULL) {
        goto loop;
    }
    if (hit != NULL) {
        *(Vec3 *)out = *(Vec3 *)(hit + 0x200);
        r = hit[0x240];
    }
    return r;
}

#ifdef VERSION_F2
/* File 2 has no timed items: it keeps this function, which does nothing and answers 0.
   When it runs: once a frame for each player (Char_TickAuxiliary, from Player_Step).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_TickTimedItems(void) {
    return 0;
}
#else
/* Counts down the timed items (item 0x3717, a Decisions, Decisions item of its own) a character carries, in that
   scenario only.

   When the game runs it: once a frame for each character (from player.c).
   In: o, the character. Out: 1 when a timed item ran out and changed into its next item, 0 when not.
   Each one's count goes down by one a frame (30 a second); at 0 it changes (ItemSlot_TurnIntoNextItem) and the other
   players' machines are told (online, operation 5). Yoko's rucksack slots are counted down too.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_TickTimedItems(DrawObjFull *o) {
    s32 i;
    s32 r = 0;
    ItemSlot *it;
    u8 *p;
    u8 s;

    if (o == NULL) {
        return 0;
    }
    if (gOptions.scenario != SCENARIO_DECISIONS_DECISIONS) {
        return 0;
    }
    /* The four hand slots. */
    for (i = 0; i < 4; i++) {
        p = &o->items[i];
        if (*p != 0) {
            it = &gRoomItems[*p];
            if (it->itemId == 0x3717) {
                if (it->count >= 0) {
                    it->count--;
                }
                if (it->count == 0) {
                    s = *p;
                    if ((s8)ItemSlot_TurnIntoNextItem(o, s)) {
                        Item_SendOperation(s, o->kind, 5);
                        r = 1;
                    }
                }
            }
        }
    }
    /* Yoko's rucksack: the same for its 32 slots. */
    if (o->character == CHARACTER_YOKO) {
        for (i = 0; i < 32; i++) {
            p = &o->extraItems[i];
            if (*p != 0) {
                it = &gRoomItems[*p];
                if (it->itemId == 0x3717) {
                    if (it->count >= 0) {
                        it->count--;
                    }
                    if (it->count == 0) {
                        s = *p;
                        if ((s8)ItemSlot_TurnIntoNextItem(o, s)) {
                            Item_SendOperation(s, o->kind, 5);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}
#endif
#ifdef NON_MATCHING   /* the original's jump table is indexed with addi, ours with addiu */

/* Records a combination in the player's file (the game's log of what each player did; Log_EventRecordWithValues),
   for the ones the file lists.

   Not finished: this C does not rebuild the original yet (the original reaches its list of item cases with a
   slightly different instruction), so the build uses the original's machine code.
   When the game runs it: after Item_Combine combined two items.
   In: kind, the combination kind; arg, the item made; x, the item that went in (for George's medicines); o, the
   character. Out: nothing. Only the player at this machine records anything.
   George (kinds 15 and 16) records each medicine he mixes, one event each: 19 recovery medicine, 20 antidote, 21
   hemostat, 22 large recovery medicine, 23 antivirus, 24 large antivirus (0x13-0x18). David (kinds 17-19) records each
   weapon he makes: 26 spear, 27 flame spray, 28 hammer, 29 a handgun (handgun or handgun SG), 30 shotgun
   (0x1A-0x1E). Anyone making the firebomb (kinds 9 and 10) records event 25 (0x19).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Item_RecordCombineInFile(s16 kind, s16 arg, s16 x, DrawObjFull *o) {
    u8 c;

    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    c = o->character;
    if (c == CHARACTER_GEORGE && (kind == 15 || kind == 16)) {
        switch (arg) {
        case 0x136:
            Log_EventRecordWithValues(0x13, (u16)x, 0);
            return;
        case 0x13A:
            Log_EventRecordWithValues(0x14, (u16)x, 0);
            return;
        case 0x137:
            Log_EventRecordWithValues(0x15, (u16)x, 0);
            return;
        case 0x13B:
            Log_EventRecordWithValues(0x16, (u16)x, 0);
            return;
        case 0x13C:
            Log_EventRecordWithValues(0x17, (u16)x, 0);
            return;
        case 0x13D:
            Log_EventRecordWithValues(0x18, (u16)x, 0);
            return;
        }
        return;
    }
    if (c == CHARACTER_DAVID && ((u32)(kind - 0x11) < 2 || kind == 0x13)) {
        switch (arg) {
        case 0x71:
            Log_EventRecordWithValues(0x1A, 0, 0);
            return;
        case 0x1D:
            Log_EventRecordWithValues(0x1B, 0, 0);
            return;
        case 0x73:
            Log_EventRecordWithValues(0x1C, 0, 0);
            return;
        case 1:
        case 0:
            Log_EventRecordWithValues(0x1D, 0, 0);
            return;
        case 0xB:
            Log_EventRecordWithValues(0x1E, 0, 0);
            return;
        }
        return;
    }
    if ((kind == 9 || kind == 10) && arg == 0x72) {
        Log_EventRecordWithValues(0x19, 0, 0);
    }
}
#endif

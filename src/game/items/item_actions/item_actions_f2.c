/* FILE 2 ONLY | game > items > item actions > item_actions_f2.c */
/* File 2's own copies of item actions: the "cannot use" message, where a character keeps an item, the item screen's
   "use" check, taking a used item out of the room, the downed player's item lists, and a gun breaking.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "job.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "rwork.h"
#include "sce.h"
#include "engine_text_decls.h"
#include "cri/globals_2.h"
#include "game_items_item_actions_f2_decls.h"
#include "game_items_item_actions_decls.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"
#include "item_actions_f2_decls.h"

s32 Char_ItemActionBlocked(ActorD *a, u8 what);
void ItemSlot_RemoveActor(s32 i);
s8 Item_RemoveFromBankList(s8 bank, s8 id);

s32 Char_FindItemSlot(ActorD *a, u16 id);
s8 ItemSlot_BreakGun(s32 id);

/* The message that tells the player why an item cannot be used, copied into a text area the game keeps for it
   (D_00755C40): the second text for the scenario items 0x3201, 0x2B02 and 0x2CF4 (items that are put down rather
   than used on someone; the item list gives numbers from 10000 up no name), the first for every other. Runs when an
   item used on a character from the item screen fails (ItemScreen_UseOnCharacter).
   Out: the text.

   How the games differ: File 1's Item_CopyRejectionText has only item 0x3201.

   Games: File 2 only.
   Versions: Japanese. */
char *func_005C5A20(u32 slot) {
    strcpy(D_00755C40, get_language_text(0));
    switch (gRoomItems[(u8)slot].itemId) {
    case 0x3201:
    case 0x2B02:
    case 0x2CF4:
        strcpy(D_00755C40, get_language_text(1));
        break;
    }
    return D_00755C40;
}

/* Where character o keeps the item in slot: 0-3 one of its four slots; 128 plus n (0x80 + n: the top bit marks an
   extra place) for extra place n; 0xFF when o does not carry it (also for slot 0, no item). Used by Char_TakeOutItem.

   How the games differ: File 1's copy (item_actions.c) has no test for slot 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot) {
    u32 i;

    if (slot == 0) {
        return 0xFF;
    }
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

/* An item screen action that does nothing and is over at once: always 1. It sits in File 2's table of item screen
   actions, which runs it when the player picks such an action.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005C6CD0(void) {
    return 1;
}

/* The item screen's "use" check in File 2: refused (1) while character a is too busy to use an item, and for the
   scenario item 0x2CF4 (put down as 0x2CF7 in Desperate Times) while the room's own world flag is off (flag number
   room + 64 of the world state's flags, which the room's script sets); else the use goes on (Item_UsePickedSlot, not
   turned into C yet: File 2's counterpart of File 1's use-on-self-or-near action).
   When it runs: when the player picks "use" on File 2's item screen (from the action table).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005C8220(ActorD *a, u8 *p) {
    s32 bit;

    if (Char_ItemActionBlocked(a, 7)) {
        return 1;
    }
    if (gRoomItems[p[0]].itemId == 0x2CF4) {
        bit = a->room + 0x40;
        if (!((1 << (bit & 0x1F)) & gWorldState.flags[bit >> 5])) {
            return 1;
        }
    }
    return Item_UsePickedSlot(a, p);
}

/* An empty function (it reads the character's type and does nothing with it).
   When it runs: once a frame for each character, from File 2's Player_Step.

   Games: File 2 only.
   Versions: Japanese. */
void func_005C8A00(DrawObjFull *o) {
    /* Code note: kept this way to rebuild the original exactly: a choice with one case is what leaves the
       original's unused read of the character's type. */
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        return;
    }
}

/* Takes the item in slot out of the room on behalf of character a (as when a used item is gone).
   Runs when a used item is gone, and when another player's machine reports it.
   In: mode 0: only on a's own machine; mode 1: only on the others (copying it); any other mode always. Computer-run
   people (NPCs) skip the mode test.
   Out: 1, or -1 when this machine skips it. Except in mode 1, a sets the note 0x800 ("an item left the room") in its
   item news, which its next update message carries to the others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Item_RemoveFromRoomForActor(ActorD *a, u8 mode, s32 slot) {
    if (a->type != ACTOR_TYPE_NPC) {
        switch (mode) {
        case 0:
            if (a->kind != gGamePlayerNo[0]) {
                return -1;
            }
            break;
        case 1:
            if (a->kind == gGamePlayerNo[0]) {
                return -1;
            }
            break;
        }
    }
    ItemSlot_RemoveActor(slot);
    if (mode == 1) {
        return 1;
    }
    a->unkD96 |= 0x800;
    a->unkDA6 = slot;
    return 1;
}

/* Takes item id out of the list of items a downed player left (bank: which player's list, counted from 1) and puts
   the list back in order.
   Runs when another player's machine reports the change (Char_ReceiveUpdate).
   In: mode 0: only on player a's own machine; mode 1: only on the others.
   Out: Item_RemoveFromBankList's answer (1 when the id was there); -1 when a is not a player or this machine skips it.
   Except in mode 1, a sets the note 0x4000 ("took an item off a downed player's list") in its item news for the
   others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 remove_bank_item(ActorD *a, u8 mode, s8 bank, s8 id) {
    s8 result;
    s32 index;

    if (a->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (a->kind != gGamePlayerNo[0]) {
            return -1;
        }
        break;
    case 1:
        if (a->kind == gGamePlayerNo[0]) {
            return -1;
        }
        break;
    }
    index = bank - 1;
    result = Item_RemoveFromBankList(index, id);
    Item_RegroupBankList(index);
    if (mode == 1) {
        return result;
    }
    a->unkD96 |= 0x4000;
    a->unkDA6 = id;
    a->unkDA7 = bank;
    return result;
}

/* Character a's gun in slot id breaks (ItemSlot_BreakGun), unless a carries the lucky coin: if a held it, it is put
   away and the hand is empty.
   Runs from the struggle steps, and when another player's machine reports it.
   In: mode 0: run on a's own machine only; mode 1: on the others only (computer-run people skip the test). Out: 1
   when it broke, 0 when not; -1 when this machine skips it. Except in mode 1, a sets the note 0x8000 ("a gun broke")
   in its item news for the others.

   How the games differ: in File 1 the lucky coin does not save the gun.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 remap_item_content(ActorD *a, s32 mode, s32 id) {
    s32 result = 0;

    if (a->type != ACTOR_TYPE_NPC) {
        switch ((u8)mode) {
        case 0:
            if (a->kind != gGamePlayerNo[0]) {
                return -1;
            }
            break;
        case 1:
            if (a->kind == gGamePlayerNo[0]) {
                return -1;
            }
            break;
        }
    }
    if (!(Char_FindItemSlot(a, ITEM_LUCKY_COIN) & 0xFF)) {
        result = ItemSlot_BreakGun(id);
    }
    /* Code note: kept this way to rebuild the original exactly: the "any other answer" case comes first, as the
       original lays it out. */
    switch ((s8)result) {
    default:
        return 0;
    case 1:
        if (a->unkC8C == (u8)id) {
            ItemSlot_PutAway(a->unkC8C);
            a->unkC8C = 0;
            a->unkCB8 = 0;
        }
    }
    if ((u8)mode == 1) {
        return result;
    }
    a->unkD96 |= 0x8000;
    a->unkDA6 = id;
    return result;
}

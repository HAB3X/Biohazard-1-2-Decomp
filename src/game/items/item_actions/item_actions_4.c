/* BOTH GAMES | game > items > item actions > item_actions_4.c */
/* Using an item on a character from the item screen, and taking an item into the hand.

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
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "enemy_update.h"
#include "engine_sound_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "player_movement.h"
#include "game_items_item_actions_f2_decls.h"

extern s32 D_0023BE94;
extern s16 D_0023BE90;
extern u8 D_00389748[];
s8 Item_UseOnCharacter(s32 slot, DrawObjFull *p);
char *Item_CopyRejectionText(s32 slot);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
s32 ItemSlot_LacksFlag1(DrawObjFull *o, u8 slot);

/* The item screen's "use" on a character: character o uses the item in slot on character p (itself or a partner),
   sets the note 0x10 ("used an item on someone") in its item news (o->itemEvents, which its next update message
   carries to the other players' machines), sets off the room zones just in front of it (Char_TouchZones with place
   1, "in front", and touch kind 2), so a room trigger there can react, and shows a message for 120 frames (4
   seconds at 30 a second).

   In: slot, the item; o, the user; p, the one it is used on. Out: Item_UseOnCharacter's answer: 0 it could not be used
   (the message says why), 1 or 2 it worked (the message names the item, except for action 7 of the item's list).

   How the games differ: in File 2, three scenario items that are put down rather than used on someone (0x3201,
   0x2B02 and 0x2CF4; the item list gives numbers from 10000 up no name) take the "used" note off again, and the
   reason comes from File 2's own text function.
   Runs when the player uses an item on a character from the item screen.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 ItemScreen_UseOnCharacter(s32 slot, DrawObjFull *o, DrawObjFull *p) {
    s8 r = Item_UseOnCharacter(slot, p);

    o->usedSlot = slot;
    o->useItem = slot;
    o->itemEvents |= 0x10;
    o->itemA = p->kind;
    Char_TouchZones(o, 1, 2);
    switch (r) {
    case 0:
#ifdef VERSION_F2
        switch (gRoomItemId[(u8)slot][0]) {
        case 0x3201:
        case 0x2B02:
        case 0x2CF4:
            o->itemEvents &= ~0x10;
            break;
        }
        D_0023BE94 = (s32)func_005C5A20(slot);
#else
        D_0023BE94 = (s32)Item_CopyRejectionText(slot);
#endif
        D_0023BE90 = 0x78;
        set_item_message((void *)D_0023BE94, 0x78);
        break;
    case 1:
        if (D_00389748[gItemCursor[1]] != 7) {
            D_0023BE94 = (s32)format_selected_item_text();
            D_0023BE90 = 0x78;
            set_item_message((void *)D_0023BE94, 0x78);
        }
        break;
    case 2:
        if (D_00389748[gItemCursor[1]] != 7) {
            D_0023BE94 = (s32)format_selected_item_text();
            D_0023BE90 = 0x78;
            set_item_message((void *)D_0023BE94, 0x78);
        }
        break;
    }
    return r;
}

/* The item screen's "equip" action: character o takes the chosen item into its hand (it starts the "take in hand"
   step, step 0x2F of action 1, the normal actions; Char_StepTakeInHand in File 2's step table) and plays the draw
   sound when the item was not already in hand. Only an item whose row has flag 1 (a weapon) is taken: for any other
   item ItemSlot_LacksFlag1 answers 1 and nothing happens. Nothing happens either when o is busy, when o's status
   forbids it, or when o is already taking an item.
   Out: always 1 (the item screen action is over).

   How the games differ: the status marks that forbid it differ (0x1B8 in File 1, 0x168 in File 2: states in which
   the character cannot change what it holds; which states they are is not named yet).
   Runs when the player picks "equip" on the item screen (from the action table).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_StartItemStep2F(DrawObjFull *o, u8 *m) {
    if (Char_ItemActionBlocked(o, 1)) {
        return 1;
    }
    switch ((u8)ItemSlot_LacksFlag1(o, m[0])) {
    case 0:
        if ((o->status & VER(0x1B8, 0x168)) == 0 && o->act[1] != 0x2F) {
            o->useItem = m[0];
            o->itemEvents |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            if (o->handItem != o->useItem) {
                play_bank_sound_default(6, 0);
            }
        }
        break;
    case 1:
    case 2:
        break;
    }
    return 1;
}

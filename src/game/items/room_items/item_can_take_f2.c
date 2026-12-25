// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > room items > item_can_take_f2.c */
/* File 2's test for whether a character may pick up an item, with the story items of two scenarios that rule each
   other out.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "gamedecl.h"
#include "partner_ai_file2.h"
#include "game_items_room_items_decls.h"
#include "enums/scenario.h"

DrawObjFull *Npc_FindByModel(s32 i);


/* Whether character who (0-3 a player, 4 and up a character the computer plays) may pick up the item in slot item.

   What the player sees: the pick-up is refused when the character already carries the same item and the item's row
   has flag 0x8000000 ("one only"), or, in End of the road, when it carries another story item of the same group
   (0x2971 or 0x2972: one of the two; 0x296B, 0x296C or 0x296D: one of the three), or in Desperate times the other of
   the pair 0x2CEE and 0x2D1E. These are the scenarios' own items; the game's item list gives numbers from 10000 up
   no name.
   Out: 1 yes, 0 no (also when the slot is not in use or the character is missing).
   Runs before any pick-up or swap, for players and computer partners.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Item_CanTake(u16 who, u8 item) {
    ItemSlot *it = &gRoomItems[item];
    DrawObjFull *o;

    if (*(s8 *)it == 0) {
        return 0;
    }
    if (who < 4) {
        o = &gPlayers[who];
    } else {
        o = Npc_FindByModel(who - 4);
    }
    if (o == NULL) {
        return 0;
    }
    if (ItemSlot_TestFlags(item, 0x8000000) && (u8)Char_FindItemSlot(o, it->itemId)) {
        return 0;
    }
    if (gOptions.scenario == SCENARIO_END_OF_THE_ROAD) {
        switch (it->itemId) {
        case 0x2971:
            if ((u8)Char_FindItemSlot(o, 0x2972)) {
                return 0;
            }
            break;
        case 0x2972:
            if ((u8)Char_FindItemSlot(o, 0x2971)) {
                return 0;
            }
            break;
        case 0x296B:
            if ((u8)Char_FindItemSlot(o, 0x296C) || (u8)Char_FindItemSlot(o, 0x296D)) {
                return 0;
            }
            break;
        case 0x296C:
            if ((u8)Char_FindItemSlot(o, 0x296B) || (u8)Char_FindItemSlot(o, 0x296D)) {
                return 0;
            }
            break;
        case 0x296D:
            if ((u8)Char_FindItemSlot(o, 0x296B) || (u8)Char_FindItemSlot(o, 0x296C)) {
                return 0;
            }
            break;
        }
    } else if (gOptions.scenario == SCENARIO_DESPERATE_TIMES) {
        switch (it->itemId) {
        case 0x2CEE:
            if ((u8)Char_FindItemSlot(o, 0x2D1E)) {
                return 0;
            }
            break;
        case 0x2D1E:
            if ((u8)Char_FindItemSlot(o, 0x2CEE)) {
                return 0;
            }
            break;
        }
    }
    return 1;
}

// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > room items > item_can_take_f2.c */
/* File 2 versions of two shared functions: the floor test ahead of a character and the end of room loading. */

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


/* Tells whether player or NPC `who` may pick up the item slot: the slot must be in use, the holder must not already
   carry a flagged copy, and the scene's mutually exclusive items (the 0x296B group and the 0x2971 pair in scene 6, the
   0x2CEE pair in scene 15) must not already be held.
   File 2 only. */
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

/* FILE 1 ONLY | menus > inventory map and files > menu_load_player_items_f1.c */
/* How File 1 fills the item page of a player. File 2's copy is menu_load_player_items_f2.c. */

#include "common.h"
#include "menu_load_player_items_f1.h"
#include "enums/character.h"

#pragma push
/* match: only level 4 gives the original's registers for the player's place in the tables and the loops */
#pragma optimization_level 4
/* Fills the cells of a player's page with the items carried: the name of the character, each item with its picture, and
   where the cursor starts. Someone who is out of the game shows what was kept of them. With reset 1 it clears the whole
   screen first.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Menu_LoadPlayerItems(UiScreen *scr, s32 player, s32 reset) {
    DrawObjFull *o;
    s32 nameIdx;
    InvCell *cell;
    u8 *deadSlots;
    s16 *handOut;
    s32 i;
    s16 *handOut2;
    ItemInfo *info;
    u8 wide;

    if (reset == 1) {
        memset(scr, 0, sizeof(UiScreen));
        scr->sel = player;
        player = scr->sel;
    }
    o = &gPlayers[player];
    gUiScreen->names[player][0] = 0;
    nameIdx = find_npc_model_name_index(*(u16 *)(D_00477984 + player * sizeof(DrawObjFull)) - 1);
    if (nameIdx >= 0) {
        strcpy(gUiScreen->names[player], get_alternate_character_name(nameIdx));
    }
    cell = (InvCell *)&scr->items[player][0];
    ((s16 *)scr->storageCursor)[player] = -1;
    if (player != gGame.playerNo && (o->status & 0x4A0)) {
        gPlayerItemsHidden[player] = 1;
        gUiScreen->itemCursor[player] = 8;
        i = 0;
        deadSlots = ((u8 (*)[8])&gWorldState)[player];
        for (; i < gUiScreen->itemCursor[player]; i++, cell++) {
            /* match: bankIds[player][i], with its offset added last, as the original does */
            u8 *slotPtr = &((WorldState *)&deadSlots[i])->bankIds[0][0];

            cell->present = (*slotPtr != 0);
            if (!cell->present) {
                memset(cell, 0, sizeof(*cell));
                continue;
            }
            cell->itemId = *slotPtr;
            fill_item_cell_text(&gRoomItems[cell->itemId], cell);
            info = ItemSlot_GetInfo(cell->itemId);
            if (info == NULL) {
                cell->present = 0;
            } else {
                cell->flags = info->flags;
                cell->unk4F = info->unkC;
                cell->loadKind = info->loadKind;
                wide = (cell->icon != NULL) ? cell->icon[2] : 0;
                cell->present |= (u8)((wide & 1) << 7);
            }
        }
    } else {
        gPlayerItemsHidden[player] = 0;
        if (player != gGame.playerNo && o->character == CHARACTER_YOKO) {
            handOut = (s16 *)&scr->storageCursor[player];
            i = 0;
            gUiScreen->itemCursor[player] = 8;
            for (; i < gUiScreen->itemCursor[player]; i++, cell++) {
                if (i < 4) {
                    cell->present = (o->items[i] != 0);
                } else {
                    cell->present = (o->extraItems[i - 3] != 0);
                }
                if (!cell->present) {
                    memset(cell, 0, sizeof(*cell));
                    continue;
                }
                if (i < 4) {
                    cell->itemId = o->items[i];
                } else {
                    cell->itemId = o->extraItems[i - 3];
                }
                fill_item_cell_text(&gRoomItems[cell->itemId], cell);
                info = ItemSlot_GetInfo(cell->itemId);
                if (info == NULL) {
                    cell->present = 0;
                } else {
                    cell->flags = info->flags;
                    cell->unk4F = info->unkC;
                    cell->loadKind = info->loadKind;
                    wide = (cell->icon != NULL) ? cell->icon[2] : 0;
                    cell->present |= (u8)((wide & 1) << 7);
                    if (cell->itemId == o->handItem) {
                        *handOut = o->handItem;
                    }
                }
            }
        } else {
            handOut2 = (s16 *)&scr->storageCursor[player];
            i = 0;
            gUiScreen->itemCursor[player] = 4;
            for (; i < gUiScreen->itemCursor[player]; i++, cell++) {
                u8 *slotPtr = &o->items[i];

                cell->present = (*slotPtr != 0);
                if (!cell->present) {
                    memset(cell, 0, sizeof(*cell));
                    continue;
                }
                cell->itemId = *slotPtr;
                fill_item_cell_text(&gRoomItems[cell->itemId], cell);
                info = ItemSlot_GetInfo(cell->itemId);
                if (info == NULL) {
                    cell->present = 0;
                } else {
                    cell->flags = info->flags;
                    cell->unk4F = info->unkC;
                    cell->loadKind = info->loadKind;
                    wide = (cell->icon != NULL) ? cell->icon[2] : 0;
                    cell->present |= (u8)((wide & 1) << 7);
                    if (cell->itemId == o->handItem) {
                        *handOut2 = o->handItem;
                    }
                }
            }
        }
    }
    load_storage_cells(o);
}
#pragma pop

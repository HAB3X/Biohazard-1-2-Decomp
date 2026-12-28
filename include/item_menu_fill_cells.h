/* BOTH GAMES | include > item_menu_fill_cells.h */
#ifndef ITEM_MENU_FILL_CELLS_H
#define ITEM_MENU_FILL_CELLS_H

#include "common.h"
#include "object.h"
#include "item.h"
#include "uiscreen.h"

extern DrawObjFull gPlayers[];
extern u8 gPlayerItemsHidden[];
void fill_item_cell_text(ItemSlot *item, InvCell *out);

void ItemMenu_FillCells(s32 who);

#endif

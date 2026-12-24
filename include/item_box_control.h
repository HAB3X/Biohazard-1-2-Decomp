/* BOTH GAMES | include > item_box_control.h */
#ifndef ITEM_BOX_CONTROL_H
#define ITEM_BOX_CONTROL_H

#include "common.h"
#include "object.h"
#include "inventory_ui_screen.h"

/* The lists of actions, each ended by 0xFF; the one that is open, and whether one is. */
extern u8 *gItemActionLists[];
extern u8 gItemPopupKind[];
extern u8 gItemPopupOpen[];

/* The cell of the item that is moved or combined. */
extern InvCell *gItemCellA[];

/* The row the cursor of a request was on; the box's second cursor; the row shown before a swap or a move. */
extern u8 gItemRequestRow[];
extern u8 gBoxTargetRow[];
extern u8 gBoxShownRow[];
/* 1 when the choice in the box has ended. */
extern u8 gBoxPickEnded[];
/* Set once two items were combined. */
extern u8 gItemsCombined[];
/* Whether an item is being chosen. */
extern u8 gItemSelecting[];

void start_item_selection(void);
void combine_selected_items(DrawObjFull *o, u8 *slot);
void request_bank_zero_sound_event_four(void);

#endif

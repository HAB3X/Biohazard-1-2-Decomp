/* FILE 1 ONLY | include > game_items_item_actions_f1_decls.h */
#ifndef GAME_ITEMS_ITEM_ACTIONS_F1_DECLS_H
#define GAME_ITEMS_ITEM_ACTIONS_F1_DECLS_H

#include "common.h"

void ItemSlot_PutAway(u8 slot);
extern u8 D_00476890[];
extern u8 D_00476888[];
extern u16 gItemsTakenCount[];
extern u16 gItemsGivenCount[];
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);

#endif

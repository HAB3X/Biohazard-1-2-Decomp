/* FILE 1 ONLY | include > item_pair_action_f1.h */
#ifndef ITEM_PAIR_ACTION_F1_H
#define ITEM_PAIR_ACTION_F1_H

#include "common.h"
#include "object.h"
#include "item.h"
#include "player_25_f1_decls.h"

s32 ItemSlot_TestFlags(u8 i, s32 mask);
s8 ItemSlot_GetWeapon(u8 i);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second);

#endif

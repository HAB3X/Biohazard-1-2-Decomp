/* FILE 1 ONLY | include > item_select_use_action_f1_decls.h */
#ifndef ITEM_SELECT_USE_ACTION_F1_DECLS_H
#define ITEM_SELECT_USE_ACTION_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u32 flags;
    u8 unk4;
    u8 cls;
    u8 unk6[0x44 - 6];
} ActionWeaponRow;

extern ActionWeaponRow gWeapons[];
void Char_SaveStart(DrawObjFull *o);
s32 Char_CanLoadWeapon(DrawObjFull *o, u8 slot);
ItemInfo *ItemSlot_GetInfo(u8 i);
#endif

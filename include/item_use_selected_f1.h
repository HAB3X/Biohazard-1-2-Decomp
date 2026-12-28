/* FILE 1 ONLY | include > item_use_selected_f1.h */
#ifndef ITEM_USE_SELECTED_F1_H
#define ITEM_USE_SELECTED_F1_H

/* What using the picked item calls in File 1. */

#include "common.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"

extern u16 D_00389688[];

s32 ItemSlot_TestFlags(u8 i, s32 mask);
s32 Char_ItemActionBlocked();
void Char_SaveStart();
void Char_SendUpdate(DrawObjFull *o, u8 kind);
s32 pick_related_actor_in_slots(DrawObjFull *o, s32 mode, f32 bound);
void get_angles_between_characters(DrawObjFull *o, DrawObjFull *p, s16 *ang);
s8 ItemScreen_UseOnCharacter();
s32 is_locally_controlled_actor(DrawObjFull *o);
void Char_TidyItems(DrawObjFull *o);
s32 ItemSlot_CanUseByTypeFlag(u8 slot, DrawObjFull *o);
s32 Char_TooBusyToUseItem(DrawObjFull *o);
s32 route_item_to_npc_step_b6_or_b8(DrawObjFull *o, u8 id);
void ItemMenu_CloseStatus(void);

#endif

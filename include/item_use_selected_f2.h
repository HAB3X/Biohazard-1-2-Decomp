/* FILE 2 ONLY | include > item_use_selected_f2.h */
#ifndef ITEM_USE_SELECTED_F2_H
#define ITEM_USE_SELECTED_F2_H

#include "common.h"
#include "object.h"
#include "actor_f2.h"
#include "options.h"
#include "actord.h"

/* A character, as far as the item slots it uses. */
typedef struct {
    u8 unk0[0xC8F];
    u8 itemC8F;         /* 0xC8F */
    u8 unkC90[2];
    u8 itemC92;         /* 0xC92 */
} ItemSlotsUsed;

/* A character, as far as how far it turns a frame. */
typedef struct {
    u8 unk0[0xC5E];
    s16 turn;
} TurningActor;

extern u8 D_0038AE35[];
extern u8 D_0038AE32[];
extern u16 D_0038AE08[];

s32 ItemSlot_TestFlags(u8 i, s32 mask);
s32 Char_ItemActionBlocked();
DrawObjFull *Char_GetLinked();
void Char_SaveStart();
void Char_SendUpdate();
s32 func_0063A6B0(ActorD *a, s32 x, f32 range);
void get_angles_between_characters();
s8 ItemScreen_UseOnCharacter();
s32 is_locally_controlled_actor();
void Char_TidyItems();
s32 Item_CanUse();
s32 Char_IsBusyForItem();
s32 Char_StartItemStep();
void ItemMenu_CloseStatus();

s32 Item_UsePickedSlot(ActorF2 *o, u8 *slot);

#endif

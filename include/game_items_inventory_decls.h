/* BOTH GAMES | include > game_items_inventory_decls.h */
#ifndef GAME_ITEMS_INVENTORY_DECLS_H
#define GAME_ITEMS_INVENTORY_DECLS_H

#include "common.h"
#include "item.h"

s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg);
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s32 arg);
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b);
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b);
s32 ItemSlot_CanUseByTypeFlag(u8 slot, DrawObjFull *o);
s32 ItemSlot_ChangeItem(u8 i, s16 id);
s32 ItemSlot_ChangeWithFollowUp(ItemSlot *a, ItemSlot *b, s16 id);
s32 ItemSlot_CombinePair(u8 first, u8 second);
ItemSlot * ItemSlot_FindOwned(s16 id, s16 *out);
u8 ItemSlot_FindUnownedFlagged(u8 group, u16 content);
void ItemSlot_FreeType3200AndSendOp4(s32 slot);
s32 ItemSlot_MergePair(ItemSlot *a, ItemSlot *b);
s8 ItemSlot_PickUp(u8 i, u16 who);
void ItemSlot_RemoveActor(u8 i);
s32 Combine_ChangeLauncherRounds(ItemSlot *a, ItemSlot *b, s32 item);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
ItemObj * ItemSlot_ShowInHand(u8 i);
s32 ItemSlot_SwapContents(s32 item, s32 at);
s16 Item_FindTapeCombine(ItemSlot *a, ItemSlot *b, s16 *result);
s32 Item_FindComboByKind(ItemSlot *it, s16 id, s16 *out);
s32 Item_RegroupBankList(s8 bank);
s8 Item_RemoveFromBankList(s8 bank, u8 id);
void Item_SendOperation(u16 a, u8 b, u8 c);
s32 Item_SwapHeldWithRoomItem(u8 item, u8 held);
s8 Item_TypeOfId(s16 id);
s8 collect_unowned_flagged_item_positions(s32 room);
void ItemSlot_LetGoOfModel(s32 slot, void *vecA, void *vecB);
s32 ItemSlot_UseOnceByKind(void *o, s32 slot);
s32 Combine_UseJunkParts(ItemSlot *it, ItemSlot *target, s16 id);
s8 count_active_type3200_instances(void);
void Item_RunRemoteOperation(s32 slot, u8 who, u8 op, f32 *pos);
void TimeBomb_GoOff(u8 slot);
s32 Combine_FillFirst(ItemSlot *dst, ItemSlot *src);
s8 func_00584790(u8 i);
s32 func_005870D0(void);
s32 func_005870E0(void);
s32 func_005871D0(void);
s32 ItemSlot_ConvertTo(ItemSlot *it, s32 unused, s32 id);
s32 func_00587A50(ItemSlot *a, ItemSlot *b);
s32 Combine_UseJunkPartsF2(ItemSlot *a, ItemSlot *b, s32 c);
s32 ItemCombine_AddEight(ItemSlot *a, ItemSlot *b);
s32 ItemSlot_TransferCount(ItemSlot *dst, ItemSlot *src, s16 amount);
void RoomItem_PlaceOnOwner(u8 slot);
void RoomItem_SpendPile(u16 i);
void RoomItem_SendRemove(u8 i, u16 item, ItemSlot *slot);
void RoomItem_RemoveSingleUse(u16 i);
s8 RoomItem_CountInRoom(u8 room, u16 id);
f32 ItemType_GetMenuRaise(u16 id);
u16 ItemType_GetMenuTurnZ(u16 id);
u16 ItemType_GetMenuTurnX(u16 id);
f32 ItemType_GetScale(u16 id);
s32 ItemSlot_BreakGun(u8 id);
s32 Combine_UseMedicalSet(ItemSlot *item, ItemSlot *target, s16 id);
s32 resource_effect_mask40_returns_zero(void);
s32 resource_use_flag1_admission_returns_one(void);
s32 admit_use_flag40(void);
s32 resource_use_flag4_admission_returns_one(void);
void ItemSlot_SetModelShown(u8 i, s8 on);
void ItemSlot_PlaceAboveHolder(s32 index);
s32 Combine_SwapCounts(ItemSlot *a, ItemSlot *b);
s32 ItemSlot_SwapCounts(ItemSlot *a, ItemSlot *b);
s32 ItemSlot_MoveCount(ItemSlot *dst, ItemSlot *src, s16 amount);
s32 ItemSlot_MoveCountCopy(ItemSlot *dst, ItemSlot *src, s16 amount);
extern s16 D_006D6540[]; /* {item id it accepts, item id it becomes} pairs, per item `a` */
s8 Item_Combine(u8 ia, u8 ib);

extern u16 gOptionsVramBlock[];
#endif

/* BOTH GAMES | include > game_items_inventory_decls.h */
#ifndef GAME_ITEMS_INVENTORY_DECLS_H
#define GAME_ITEMS_INVENTORY_DECLS_H

#include "common.h"
#include "item.h"

s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg);
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s32 arg);
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b);
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b);
s8 ItemSlot_CanUseByTypeFlag(u8 slot);
s32 ItemSlot_ChangeItem(u8 i, s16 id);
s32 ItemSlot_ChangeWithFollowUp(ItemSlot *a, ItemSlot *b, s16 id);
s32 ItemSlot_CombinePair(u8 first, u8 second);
ItemSlot * ItemSlot_FindOwned(s16 id, s16 *out);
u8 ItemSlot_FindUnownedFlagged(u8 group, u16 content);
void ItemSlot_FreeType3200AndSendOp4(s32 slot);
s32 ItemSlot_MergePair(ItemSlot *a, ItemSlot *b);
s8 ItemSlot_PickUp(u8 i, u16 who);
void ItemSlot_RemoveActor(u8 i);
s32 ItemSlot_ReplaceAndSplitCount(ItemSlot *a, ItemSlot *b, s32 item);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
ItemObj * ItemSlot_ShowInHand(u8 i);
s32 ItemSlot_SwapContents(s32 item, s32 at);
s16 Item_ClassifyBank199Recipe(ItemSlot *a, ItemSlot *b, s16 *result);
s32 Item_LookUpCombination(ItemSlot *it, s16 id, s16 *out);
s32 Item_RegroupBankList(s8 bank);
s8 Item_RemoveFromBankList(s8 bank, u8 id);
void Item_SendOperation(u16 a, u8 b, u8 c);
s32 Item_SwapHeldWithRoomItem(u8 item, u8 held);
s8 Item_TypeOfId(s16 id);
s8 collect_unowned_flagged_item_positions(s32 room);
void configure_resource_instance_use_vectors(s32 slot, void *vecA, void *vecB);
s32 consume_item_by_type_flags(void *o, s32 slot);
s32 consume_type19a_quantity(ItemSlot *it, ItemSlot *target, s16 id);
s8 count_active_type3200_instances(void);
void dispatch_routed_resource_operation(s32 slot, u8 who, u8 op, f32 *pos);
void f2_func_0058A9A0(u8 slot);
s32 fill_first_quantity(ItemSlot *dst, ItemSlot *src);
s8 func_00584790(u8 i);
s32 func_005870D0(void);
s32 func_005870E0(void);
s32 func_005871D0(void);
s32 ItemSlot_ConvertTo(ItemSlot *it, s32 unused, s32 id);
s32 func_00587A50(ItemSlot *a, ItemSlot *b);
s32 func_00587DC0(ItemSlot *a, ItemSlot *b, s32 c);
s32 ItemCombine_AddEight(ItemSlot *a, ItemSlot *b);
s32 ItemSlot_TransferCount(ItemSlot *dst, ItemSlot *src, s16 amount);
void RoomItem_PlaceOnOwner(u8 slot);
void func_0058A460(u16 i);
void RoomItem_SendRemove(u8 i, u16 item, ItemSlot *slot);
void RoomItem_RemoveSingleUse(u16 i);
s8 RoomItem_CountInRoom(u8 room, u16 id);
f32 get_content_property_signed_half_six(u16 id);
u16 get_content_property_unsigned_half_four(u16 id);
u16 get_content_property_unsigned_half_two(u16 id);
f32 ItemType_GetScale(u16 id);
s32 remap_active_resource_content_zero_one_b(u8 id);
s32 replace_target_content(ItemSlot *item, ItemSlot *target, s16 id);
s32 resource_effect_mask40_returns_zero(void);
s32 resource_use_flag1_admission_returns_one(void);
s32 admit_use_flag40(void);
s32 resource_use_flag4_admission_returns_one(void);
void set_resource_instance_high_flag(u8 i, s8 on);
void start_item_action_nine(s32 index);
s32 swap_pair_quantities(ItemSlot *a, ItemSlot *b);
s32 swap_positive_resource_quantity(ItemSlot *a, ItemSlot *b);
s32 transfer_resource_quantity(ItemSlot *dst, ItemSlot *src, s16 amount);
s32 transfer_resource_quantity_to_capacity(ItemSlot *dst, ItemSlot *src, s16 amount);
extern s16 D_006D6540[]; /* {item id it accepts, item id it becomes} pairs, per item `a` */
s8 Item_Combine(u8 ia, u8 ib);

#endif

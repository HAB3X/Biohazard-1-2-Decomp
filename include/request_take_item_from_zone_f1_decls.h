/* FILE 1 ONLY | include > request_take_item_from_zone_f1_decls.h */
#ifndef REQUEST_TAKE_ITEM_FROM_ZONE_F1_DECLS_H
#define REQUEST_TAKE_ITEM_FROM_ZONE_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_items_room_items_types.h"


extern f32 D_006E76E0[];
s32 test_zone_who_matches(ItemSpotActor *z, DrawObjFull *o);
void TimedText_ShowMode0WithPriority(s32 text, s32 life, s32 prio);
s32 Item_CanTake(u16 who, u8 item);
#endif

/* FILE 2 ONLY | include > report_item_transfer_f2_decls.h */
#ifndef REPORT_ITEM_TRANSFER_F2_DECLS_H
#define REPORT_ITEM_TRANSFER_F2_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_00476890[];
extern u16 gItemsGivenCount[];
extern u16 gRoomItemId[];
extern u8 D_00476888[];
extern u8 gPlayers[];
extern u16 gItemsTakenCount[];
extern u8 D_0047B7F8[];
s32 is_locally_controlled_actor(DrawObjFull *o);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
#endif

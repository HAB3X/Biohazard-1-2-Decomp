/* BOTH GAMES | include > picking_up_items_decls.h */
#ifndef PICKING_UP_ITEMS_DECLS_H
#define PICKING_UP_ITEMS_DECLS_H

#include "common.h"
#include "item.h"

ItemSlot *ItemPlace_Take(s16 place);
#ifdef VERSION_F2
s32 can_partner_use_item_entry(DrawObjFull *obj, ItemSlot *it);
s8 func_007E74C0(DrawObjFull *o, u8 item, u8 *out);
#endif

#endif

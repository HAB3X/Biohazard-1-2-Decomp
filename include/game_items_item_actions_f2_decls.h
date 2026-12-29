/* BOTH GAMES | include > game_items_item_actions_f2_decls.h */
#ifndef GAME_ITEMS_ITEM_ACTIONS_F2_DECLS_H
#define GAME_ITEMS_ITEM_ACTIONS_F2_DECLS_H

#include "common.h"
#include "actord.h"
#include "effect.h"

s32 Item_UsePickedSlot();
#ifdef VERSION_F2
extern u16 gRoomItemId[][30];   /* per room item: its item id first */
char *func_005C5A20(u32 slot);   /* File 1: Item_CopyRejectionText */
void Effect_RunSparkStep(Obj250L *e);
#endif

#endif

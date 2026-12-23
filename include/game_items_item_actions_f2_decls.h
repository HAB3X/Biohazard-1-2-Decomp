/* BOTH GAMES | include > game_items_item_actions_f2_decls.h */
#ifndef GAME_ITEMS_ITEM_ACTIONS_F2_DECLS_H
#define GAME_ITEMS_ITEM_ACTIONS_F2_DECLS_H

#include "common.h"
#include "actord.h"
#include "effect.h"

s32 func_005C6DD0(ActorD *a, u8 *p);
#ifdef VERSION_F2
extern u16 gRoomItemId[][30];   /* per room item: its item id first */
char *func_005C5A20(u32 slot);   /* File 1: Item_CopyRejectionText */
void func_00563720(Obj250L *e);  /* the spark effect's step (File 1: func_0055F870) */
#endif

#endif

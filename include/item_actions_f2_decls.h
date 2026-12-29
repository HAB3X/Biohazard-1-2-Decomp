/* FILE 2 ONLY | include > item_actions_f2_decls.h */
#ifndef ITEM_ACTIONS_F2_DECLS_H
#define ITEM_ACTIONS_F2_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_00476890[];

extern u16 gItemsGivenCount[];

extern u8 D_00476888[];

extern u16 gItemsTakenCount[];

extern u8 D_0047B7F8[]; /* File 2: a player's npcModel, by player record */
extern DrawObjFull gPlayers[];
extern char D_00755C40[];   /* the "cannot use" message being shown */

s32 is_locally_controlled_actor(DrawObjFull *o);

#endif

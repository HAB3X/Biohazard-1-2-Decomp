/* FILE 1 ONLY | include > char_swap_item_with_player_f1.h */
#ifndef CHAR_SWAP_ITEM_WITH_PLAYER_F1_H
#define CHAR_SWAP_ITEM_WITH_PLAYER_F1_H

/* What swapping an item with another player uses in File 1. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "enums/actor_type.h"

#define OUT_OF_GAME 0x5E4           /* a character's status marks: down, dead or gone */

extern DrawObjFull gPlayers[];
extern u8 D_00476890[];             /* the players' status words, counted from player 1 */
extern u16 gRoomItemId[][30];       /* a room item's id first */
extern u16 gItemsTakenCount[];
extern u16 gItemsGivenCount[];

void ItemSlot_PutAway();
s32 ItemSlot_SwapContents(s32 item, s32 at);
/* match: these two take the item as a whole number here (a byte where they are defined), or it is cut to a byte before
   each call */
void ItemSlot_Release(s32 item, u8 who);
void ItemSlot_Reserve(s32 item, u8 who);
s32 is_session_up(void);
s32 is_session_offline(void);
s32 Item_RegroupBankList(s8 bank);
void Char_TidyItems(DrawObjFull *o);
void show_local_player_obtained_item_text(s32 item, u8 slot);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
void clear_answer_and_send_item_message();

s32 Char_SwapItemWithPlayer(DrawObjFull *o, u8 mode, s32 owner, s32 item, s32 other);

#endif

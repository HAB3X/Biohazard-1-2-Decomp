/* BOTH GAMES | include > item_hand_over_start_decls.h */
#ifndef ITEM_HAND_OVER_START_DECLS_H
#define ITEM_HAND_OVER_START_DECLS_H

#include "common.h"

/* Declared here with an s32 slot, as the game's code for item_hand_over_start.c was built (gamedecl.h has u8). */
void ItemSlot_PutAway(s32 slot);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
void Char_SaveStart(DrawObjFull *o);
void clear_answer_and_send_item_message(DrawObjFull *o, s32 kind, s32 item);
s32 admit_item_action_24_and_put_away_hand(DrawObjFull *o, s32 slot);

#endif

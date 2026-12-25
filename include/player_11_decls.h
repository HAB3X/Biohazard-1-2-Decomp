/* BOTH GAMES | include > player_11_decls.h */
#ifndef PLAYER_11_DECLS_H
#define PLAYER_11_DECLS_H

#include "common.h"
#include "npc.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s16 Char_GetTurnSpeed(DrawObjFull *o);
extern DrawObjFull gPlayers[8];
extern Npc gNpcPool[10];
extern Thing gEnemyPool[50];
s32 Coll_IsBlockedOnGrid0(f32*, f32*, s32, s32, s32*);
#ifdef NON_MATCHING
s32 admit_item_action_24_and_put_away_hand(DrawObjFull *o, s32 slot);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
#endif

#endif

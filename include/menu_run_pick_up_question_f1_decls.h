/* FILE 1 ONLY | include > menu_run_pick_up_question_f1_decls.h */
#ifndef MENU_RUN_PICK_UP_QUESTION_F1_DECLS_H
#define MENU_RUN_PICK_UP_QUESTION_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern DrawObjFull gPlayers[];
s32 is_session_submode_1_or_2(void);
s32 MenuPage_GetIndex(void);
void close_status_menu(void);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
DrawObjFull *Npc_FindByModel(s32 i);
void play_bank_sound_default(s32 id, s32 bank);
s32 Item_TakeConfirmed(DrawObjFull *o, u8 held);
void ItemPosition_Record();
void func_005C3950();
#endif

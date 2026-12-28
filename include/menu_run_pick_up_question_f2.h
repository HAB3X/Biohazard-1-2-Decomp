/* FILE 2 ONLY | include > menu_run_pick_up_question_f2.h */
#ifndef MENU_RUN_PICK_UP_QUESTION_F2_H
#define MENU_RUN_PICK_UP_QUESTION_F2_H

#include "common.h"
#include "object.h"
#include "npc.h"
#include "item.h"

/* The question: 0 asked once, 1 asked of an item someone holds out, 2 asked again; */
extern u8 D_0048C014[];
/* and the answer it is on: 1 puts the item together with the carried one, others swap them. */
extern u8 D_0048C015[];
extern u8 gItemCursor[];        /* which place the cursor is on: 0 to 3 a pocket, higher the extra places */
extern DrawObjFull gPlayers[];

void Menu_Open();
s32 func_006AC490();
void ItemPosition_Record();
void func_005C3950();
Npc *Npc_FindByModel();
void play_bank_sound_default();
s32 Item_TakeConfirmed();
void clear_answer_and_send_item_message();
void close_status_menu();

s32 Menu_RunPickUpQuestion(DrawObjFull *o);

#endif

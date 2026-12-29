/* FILE 2 ONLY | include > mail_questions_f2_decls.h */
#ifndef MAIL_QUESTIONS_F2_DECLS_H
#define MAIL_QUESTIONS_F2_DECLS_H

#include "common.h"
#include "netwk_front.h"

s32 add_name_to_first_free_slot();
void WriteMail_TakeSendAnswer(NetResult res);
s32 input_pressed(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void create_modal_for_tagged_text(u8, void*);
extern u8 gNetUsbKey[], gNetUsbMods[];
extern char D_005FD170[], D_005FD190[];

#endif

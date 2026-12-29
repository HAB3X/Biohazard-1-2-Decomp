/* FILE 2 ONLY | include > chat_line_f2_decls.h */
#ifndef CHAT_LINE_F2_DECLS_H
#define CHAT_LINE_F2_DECLS_H

#include "common.h"

s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);
s8 SoftKeyboard_move(char *out, s32 held, s32 pressed);
s32 Chat_CanSend(char *);
void request_bank12_sound_by_event(s32);
s32 input_pressed(s32);
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];

#endif

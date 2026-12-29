/* FILE 2 ONLY | include > write_mail_f2_externs.h */
#ifndef WRITE_MAIL_F2_EXTERNS_H
#define WRITE_MAIL_F2_EXTERNS_H

#include "common.h"
#include "netwk_f2.h"

extern u8 D_005FE670[];
char *strcat(char *, const char *);
extern u8 gRecipientDialog[];
s32 FriendPicker_Step();
void FriendCheck_Reset(void);
s32 MsgTarget_StepNameEntry();
extern NetF2Work gNetFront;
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void SoftKeyboard_pos_set(f32 x, s16 y);
void SoftKeyboard_set();
extern u8 gNetMenuPartsClose[];
s8 SoftKeyboard_move(char *, s32, s32);
void SoftKeyboard_exit(void);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32 x, s32 y, s8 layer, void *s);
extern u8 gMsgTarget[];
extern char D_006AE3E1[], D_006AE3E9[];
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];
extern char f2_D_005FD1E0[], D_005FD1F8[], D_005FD208[];
extern char **D_005DCDC8[], **D_005DCEDC[];
extern char **D_005DCEE4[], **D_005DCEE8[];

#endif

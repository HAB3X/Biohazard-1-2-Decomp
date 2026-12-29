/* FILE 2 ONLY | include > lobby_dialogs_f2_decls.h */
#ifndef LOBBY_DIALOGS_F2_DECLS_H
#define LOBBY_DIALOGS_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"

void create_modal_with_choice_cursor(s32, void*);
s32 Mailbox_ClampCursor(u8 idx, u8 cur);
void FriendCheck_SetNext(void *, s32);
void FriendCheck_Run(void);
void WriteMail_Open();
void UserSearch_Open();
extern NetF2Friend tmp_friend_data[];
extern u8 ClassInfo_by39[];
void create_modal_for_tagged_text(u8, void*);
void NetFront_ResetBackground();
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32 x, s32 y, s8 layer, void *s);
s32 input_pressed(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void *strncpy(void *dst, const void *src, u32 n);
extern s8 gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern char **D_005DCEC8[], **D_005DCECC[], **D_005DCED4[];
typedef struct { u8 unk0[NETF2_ID_LEN]; u8 on; u8 unk9; s16 frames; } F2Timer;
extern F2Timer gFriendTimers[];

#endif

/* FILE 2 ONLY | include > message_targets_f2_decls.h */
#ifndef MESSAGE_TARGETS_F2_DECLS_H
#define MESSAGE_TARGETS_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"

extern NetF2Friend tmp_friend_data[];
int strcmp(const char *, const char *);
void *strncpy(void *dst, const void *src, u32 n);
s32 input_pressed(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
extern u8 gNetUsbKey[], gNetUsbMods[];
typedef struct { u8 unk0[NETF2_ID_LEN]; u8 on; u8 unk9; s16 frames; } F2Timer;
extern F2Timer gFriendTimers[];

/* func_005CDE80's (the mail screens' texts) */
void draw_tagged_text_default_font(u8 *text, f32 x, f32 y, f32 z);
void draw_lobby_text(s32 x, s32 y, s8 layer, void *s);
u32 strlen(const char *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
extern char **D_005DCDC4[], **D_005DCDE8[], **D_005DCDEC[], **D_005DCE98[];
extern DrawItem *D_005DC254[];
extern s16 D_005EBDD8[3][2];        /* the mail page's places: the id, the name and the body */
extern s16 gMailListColumnX[2][3];        /* the list's columns: id, name, number; plain and chosen */
extern s16 f2_D_005EBE00[2][20];    /* the list's rows: plain and chosen */
extern char D_005FD0F0[], D_005FD0F8[], D_005FD108[], f2_D_005FD100[], D_005FD110[], D_005FD120[];

#endif

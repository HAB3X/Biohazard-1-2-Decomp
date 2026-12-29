/* FILE 2 ONLY | include > plaza_menu_f2_decls.h */
#ifndef PLAZA_MENU_F2_DECLS_H
#define PLAZA_MENU_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"

void Mailbox_Open(NetF2Work *);
void FriendPage_Open(NetF2Work *);
void PlayerList_Reset(NetF2Work *);
void UserSearch_OpenFromMenu(NetF2Work *);
extern s8 gChatFocus[];
extern u16 gLobbyCount[];
extern u8 ClassInfo_by39[];
extern NetListLine *D_005DC700[];
void release_overlay_callback_record(void*);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32 x, s32 y, s8 layer, void *s);
extern u8 gLobbyFloor[], gLobbyArea[];
extern u16 f2_D_005E8170[][2], f2_D_005E8172[][2];
extern u16 D_005E81D0[], D_005E81E8[], D_005E81F8[], D_005E8218[];
extern char f2_D_005F8E08[], f2_D_005F8E10[]; /* "%4d人" ("%4d people"), "???" */
typedef struct { s16 pic; s16 unk2; s16 unk4; } F2DetailDef;
typedef struct { char id[NETF2_ID_LEN]; s8 on; u8 unk9; s16 frames; } F2Mark;
extern F2DetailDef D_005E8150[3];
extern F2Mark gFriendTimers[50];

#endif

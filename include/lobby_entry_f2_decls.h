/* BOTH GAMES | include > lobby_entry_f2_decls.h */
#ifndef LOBBY_ENTRY_F2_DECLS_H
#define LOBBY_ENTRY_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"

extern u8 gLobbyArea[];
extern NetF2Work gNetFront;
extern u8 ClassInfo_by39[];
extern char f2_D_005EC130[];
void start_request_timeout(void);
s32 wait_request_or_leave(void);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_LobbyEntry(u16 id, void (*done)());
void create_modal_for_tagged_text(u8, void*);
void request_modal_close_by_id_or_all_marker(s8);
s32 input_pressed(s32);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
/* Declared without a parameter list, as in lbnet_proto.h: net_party.c defines it with no parameters, but this call
passes 1 (the original loads it), which only an unprototyped declaration allows. */
void cnLBS_AnswerAdminMessage();
typedef struct {
u32 size;
u32 unk4;
u8 *data;
} F2DownloadFile;
extern F2DownloadFile gDownloadFiles[];

#endif

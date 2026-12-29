/* FILE 2 ONLY | include > menu_screens_f2_decls.h */
#ifndef MENU_SCREENS_F2_DECLS_H
#define MENU_SCREENS_F2_DECLS_H

#include "common.h"
#include "online_game_session_decls.h"

/* One on-screen piece of a page's table: what its widget (NetWidget) starts with. */
typedef struct {
    s32 pic;            /* 0x00: its picture */
    s32 depth;          /* 0x04: how near the viewer it is drawn; 0 keeps the pool's own (-0x3A) */
    s32 layer;          /* 0x08: the drawing pass it is drawn in: 1 first, then 0, then 2 */
    void *task;         /* 0x0C: what runs it each frame */
    s32 x;              /* 0x10 */
    s32 y;              /* 0x14 */
} F2MenuDef;            /* 0x18 */

/* The same for a page with several views of one thing. */
typedef struct {
    s32 pic;            /* 0x00 */
    s32 depth;          /* 0x04 */
    s32 layer;          /* 0x08 */
    void *task;         /* 0x0C */
    s32 channel;        /* 0x10: the widget's channel */
    s32 x;              /* 0x14 */
    s32 y;              /* 0x18 */
} F2ChannelMenuDef;     /* 0x1C */

extern F2MenuDef D_005E8520[10];            /* the room's summary page */
extern F2ChannelMenuDef D_005E8610[12];     /* the member detail page */
extern F2ChannelMenuDef D_005E8760[12];     /* the match details page */
extern char D_00631CF4[], D_00631B04[];
extern char **D_005DE2D0[];
extern s16 gAnnexPlayerCount[];
extern char *D_005DE358[];
extern s16 D_0023C1C8;
void ChatWindow_DrawRowsF2(s32);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32, s32, s8, void *);
char *Character_GetCapitalName(s32);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(s32);
void release_overlay_callback_record();
void get_result_text_line(AQRESULT *r, u16 n, char *out);
extern char f2_D_005F9080[], f2_D_005F9088[], f2_D_005F9098[];

#endif

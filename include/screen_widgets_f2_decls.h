/* FILE 2 ONLY | include > screen_widgets_f2_decls.h */
#ifndef SCREEN_WIDGETS_F2_DECLS_H
#define SCREEN_WIDGETS_F2_DECLS_H

#include "common.h"
#include "netwk_widget.h"

extern s32 D_005EC1E8[];
extern char **D_005DCDE4[];
extern u8 f2_D_006354A0[];
extern s8 f2_D_0062E230[];
extern u8 f2_D_005F1370[];
extern s8 D_24AA2C;
extern s8 D_24AA30;
extern WidgetDef *D_005E8B98[];
extern NetMenuPos D_005E8BA8[];
extern s32 f2_D_005F94A8[];
extern u8 *D_005DC3AC[];
void func_005CDE80(NetWidget *o);
void draw_lobby_text(s32 x, s32 y, s8 layer, void *s);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void create_modal_for_tagged_text();
s32 input_pressed(s32);
void release_overlay_callback_record(void*);
void draw_text_items();
extern s8 gModalCloseId[];
extern s32 D_005DE070[][2], D_005DE090[][2];
extern u8 D_0062E66E[], D_0062E66F[];

#endif

/* FILE 1 ONLY | include > item_screen_icons_f1_decls.h */
#ifndef ITEM_SCREEN_ICONS_F1_DECLS_H
#define ITEM_SCREEN_ICONS_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[MENU_AT(0x3038)];
    u8 unk3038;
    u8 pad3039[0x3078 - 0x3039];
    s16 unk3078;
    u8 pad307A[0x307E - 0x307A];
    u8 unk307E;
    u8 unk307F;
    u8 pad3080[0x3100 - 0x3080];
    u8 *unk3100;
    u8 *unk3104;
    s8 unk3108;
} UiTail;

typedef struct {
    s16 on;
    s16 player;
    u8 pad4[4];
    InvCell *cell;
} CursorMark;

extern void func_0036CEB8(int dev, int *b, int *c, int *x);
extern CursorMark D_00723EC8;
extern CursorMark D_00723ED4;
extern u16 D_0023B220[4];
extern s16 D_006FF150[];
extern s16 D_0023B210[4];
extern u8 D_006FFC21[];
void set_active_font_palette_index(s32 clut);
void draw_local_extra_storage_icon(DrawObjFull *o);
#endif

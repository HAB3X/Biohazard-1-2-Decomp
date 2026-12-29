/* FILE 2 ONLY | include > own1_f2_externs.h */
#ifndef OWN1_F2_EXTERNS_H
#define OWN1_F2_EXTERNS_H

#include "common.h"
#include "sprite2d.h"

extern u8 *D_0031381C[];
extern u32 D_00312758[][0x964 / 4];
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
s32 stop_stream_channel(s32 n);
void set_active_font_draw_order(s32 z);
s32 rescache_lookup_current(s32 id);
void draw_filled_rectangle();

extern char **gShopTextByLanguage[];     /* PAL File 2: the shop's texts in each language */
#endif

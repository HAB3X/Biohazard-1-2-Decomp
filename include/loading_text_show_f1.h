/* FILE 1 ONLY | include > loading_text_show_f1.h */
#ifndef LOADING_TEXT_SHOW_F1_H
#define LOADING_TEXT_SHOW_F1_H

/* What showing a text on File 1's loading screen uses. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "menus_inventory_map_and_files_types.h"

extern TextWindowState D_007209B0;
extern s32 D_0023BFC8;              /* the load message file, or the map file */
extern s32 D_0023BFCC;
#ifdef VERSION_F1_PAL
extern s32 gLoadTextMemory[];       /* SLES_515.89: the word after gOptions (see load_loading_message) */
#endif

void load_loading_message(s32 mode);
s32 set_up_font_over_vram(s32 a, s32 b);
u8 *expand_glyph_pictures(char *text, u8 *glyphs);
void set_window_text_en();
void set_window_text_jp();
void String_CopyInverted();
void Frame_RunSystemFrames(s32 n);

void LoadingText_Show(u8 room, u8 kind, s32 unused, s32 mode);

#endif

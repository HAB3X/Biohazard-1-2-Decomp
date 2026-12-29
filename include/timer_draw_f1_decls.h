/* FILE 1 ONLY | include > timer_draw_f1_decls.h */
#ifndef TIMER_DRAW_F1_DECLS_H
#define TIMER_DRAW_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_scripts_types.h"


extern JobHook gJobHooks[];
extern s16 gScriptOptions[];
void flSetRenderState(s32 cmd, u32 arg);
void SetFilterMode(s32 mode);
void Hud_DrawSmallPic(s8 col, s8 pic, u32 color);
#endif

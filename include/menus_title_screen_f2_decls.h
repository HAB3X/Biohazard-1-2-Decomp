/* BOTH GAMES | include > menus_title_screen_f2_decls.h */
#ifndef MENUS_TITLE_SCREEN_F2_DECLS_H
#define MENUS_TITLE_SCREEN_F2_DECLS_H

#include "common.h"
#include "menus_title_screen_types.h"
#include "menus_collection_types.h"

extern PageWork *D_0023BE40; /* the demo screen's work (lists_f2.c) */
void Title_LeaveSelectScreen(void *task);
extern f32 kWheelTwoPi; /* a turn of 0x10000 in radians */
extern u8 gCharacterModelSlots[][0x1468];
extern f32 D_00568730[][5];
extern s32 D_0024B080;
extern s32 D_0024B08C; /* the title menu's work */
extern MenuFont gCollectionFonts[];
void draw_scenario_stepF2(void);
void ScenarioWheel_FadeArrowF2(UiElem *e, s32 n);
void Wheel_ShowEntries(SelectWork *w);
void Select_HideElem89(SelectWork *w);
void Select_ShowElem89(SelectWork *w);
void hide_scenario_wheel_arrows(SelectWork *s);
void step_scenario_wheel_turn(SelectWork *s, s32 dir);
void start_scenario_wheel_turn(SelectWork *s, s32 dir);
void setup_rank_elements(SelectWork *w);
void func_00552B70(void *w);
void flush_dma_and_frames(void);

extern u32 D_00568900[20];     /* the scrolling background strip's packet (Sprite_DrawScrollStrip) */

#endif

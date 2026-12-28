/* FILE 1 ONLY | include > menu_open_f1.h */
#ifndef MENU_OPEN_F1_H
#define MENU_OPEN_F1_H

/* What opening the menu uses in File 1. */

#include "common.h"
#include "object.h"
#include "options.h"
#include "uiscreen.h"
#include "map_view.h"

extern s16 D_0023BB98;          /* 1: a debugging switch keeps the menu shut */
extern u16 gShownMapLevels[];
extern s32 D_00723EC4[];
extern u8 D_00720BE1[];         /* the menu's part, step of the part and choice (Menu), by their own addresses */
extern u8 D_00720BE2[];
extern u8 D_00720BE3[];
extern u8 D_00723F9E[];         /* which tab is open */
extern s8 D_00720BA4[];
extern u8 gItemCursor[];
extern MapView *gMapDefinition;
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 D_0048BF7E[];
extern u8 D_0048BFC1[];
extern u8 D_0048C019[];
extern u8 D_0048C01C[];
extern u8 D_0048C01D[];
extern u8 D_0048C027[];
extern s8 D_0030659F[];         /* 1: the narrower screen */
extern f32 kPointEight;

void show_virus_meter(void);
void hide_virus_meter(void);
void close_status_menu(void);
void load_item_message_files(s32 a);
void Menu_LoadPlayerItems(UiScreen *s, s32 player, s32 a);
void reset_item_screen_marks(s32 a);
s32 open_file_by_number(s32 n);
s32 count_found_files(void);
void register_menu_draw(void);
void request_bank_zero_sound_event_four(void);
void reset_files_background_tint(void);
void clear_timed_messages(void);
void func_006AE3D0(u8 *map);
s32 disabled_feature_query_zero();
#ifdef VERSION_F1_PAL
s32 scenario_silences_map_close(void);
#endif

#endif

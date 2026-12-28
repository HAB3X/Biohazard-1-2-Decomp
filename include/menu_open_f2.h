/* FILE 2 ONLY | include > menu_open_f2.h */
#ifndef MENU_OPEN_F2_H
#define MENU_OPEN_F2_H

#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "inventory_ui_screen.h"
#include "uiscreen.h"
#include "map_view.h"

/* A player, as far as the items carried. */
typedef struct {
    u8 unk0[0x54B];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xC94 - 0x54C];
    u8 items[4];        /* 0xC94 */
} MenuPlayer;

extern s16 D_0023BB98;
extern u16 gShownMapLevels[];
extern s32 D_00723EC4[];
extern u8 D_00720BE1[];
extern u8 D_00720BE2[];
extern u8 D_00723F9E[];
extern s8 D_00720BA4[];
extern u8 gItemCursor[];
extern MapView *gMapDefinition;
extern DrawObjFull gPlayers[];

void show_virus_meter(void);
void hide_virus_meter(void);
void close_status_menu(void);
void load_item_message_files(s32 a);
void Menu_LoadPlayerItems();
void reset_item_screen_marks(s32 a);
s32 FileReader_Open(s32 n);
s32 count_found_files(void);
void register_menu_draw(void);
s32 scenario_silences_map_close(void);
void request_bank_zero_sound_event_four(void);
void reset_files_background_tint(void);
void clear_timed_messages(void);
void func_006BDE30();
s32 disabled_feature_query_zero();

void Menu_Open(u32 mode, u8 player);

#endif

// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_open_f2.c */
/* How File 2 opens the menu. */

#include "common.h"
#include "menu_open_f2.h"

/* Opens the menu on a page for a player: 0 the items, 1 the map, 2 a page that stays 150 frames, 3 the files, 4
   and 5 the options.
   File 2 only. */
void Menu_Open(u32 mode, u8 player) {
    Menu *menu;
    s32 i;
    u32 page;
    MenuPlayer *p;
    u32 kind;

    if (D_0023BB98 == 1) {
        return;
    }
    kind = mode & 0xFFFF;
    page = (mode & 0xFFFF0000) >> 16;
    p = (MenuPlayer *)&gPlayers[gGame.playerNo];
    menu = &gMenu;
    if (kind != 4) {
        if (menu->open == 2 && kind == 0) {
            close_status_menu();
        }
        if ((u8)gGame.unkBC == 0) {
            gGame.unk_1E = 0;
            return;
        }
        if ((gGame.unkB9 & 1) || gGame.unkBD != 0) {
            return;
        }
        if (menu->open != 0) {
            return;
        }
        clear_timed_messages();
        D_00723EC4[0] = gOptions.scenario * 100 + 10000;
        hide_virus_meter();
    }
    switch (kind) {
    case 0:
        if (p->motionKind == 9) {
            for (i = 0; i < 4; i++) {
                if (p->items[i] == 0) {
                    gItemCursor[0] = i;
                    break;
                }
            }
            if (i == 4) {
                gItemCursor[0] = 0;
            }
        }
        load_item_message_files(kind);
        gMenu.choice = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gMenu.step = 0;
        D_00723F9E[0] = 0;
        gUiScreen->unk0 = 0;
        gUiScreen->sel = player;
        gUiScreen->wordsWait = 0;
        Menu_LoadPlayerItems(&menu->ui, gUiScreen->sel, 1);
        reset_item_screen_marks(0);
        menu->open = 1;
        show_virus_meter();
        request_bank_zero_sound_event_four();
        reset_files_background_tint();
        break;
    case 1:
        if (disabled_feature_query_zero(0x5A)) {
            gGame.unk61 = 1;
            gShownMapLevels[0] = 0x3F;
        }
        gUiScreen->sel = player;
        func_006BDE30(gMapDefinition);
        load_item_message_files(kind);
        menu->open = 2;
        gMapDefinition->magnify = 1.0f;
        if (scenario_silences_map_close()) {
            close_status_menu();
            return;
        }
        request_bank_zero_sound_event_four();
        break;
    case 2:
        load_item_message_files(0);
        menu->open = 3;
        gUiScreen->messageTimer = 150;
        register_menu_draw();
        break;
    case 3:
        load_item_message_files(kind);
        gMenu.choice = 0;
        gMenu.step = 3;
        D_00723F9E[0] = 2;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gUiScreen->unk0 = 0;
        gUiScreen->sel = player;
        gUiScreen->wordsWait = 0;
        menu->open = 1;
        reset_files_background_tint();
        D_00720BA4[0] = 1;
        gUiScreen->unk3074 = 0;
        gUiScreen->unk3075 = 0;
        gUiScreen->row = 0;
        gUiScreen->entryCount = (u8)count_found_files();
        gUiScreen->scroll = 0;
        gUiScreen->page = 0;
        if (!FileReader_Open(page)) {
            close_status_menu();
            return;
        }
        request_bank_zero_sound_event_four();
        register_menu_draw();
        gGame.unk_1E = 1;
        break;
    case 4:
        if (menu->open == 5 || menu->open == 4) {
            return;
        }
        clear_timed_messages();
        load_item_message_files(0);
        gMenu.choice = 0;
        gGame.unk_1E = 1;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gMenu.step = 0;
        if (gGame.unk_C7 == 1) {
            menu->open = 5;
        } else {
            menu->open = 4;
        }
        request_bank_zero_sound_event_four();
        break;
    case 5:
        load_item_message_files(0);
        gMenu.choice = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gMenu.step = 0;
        menu->open = 5;
        register_menu_draw();
        break;
    }
    if (gOptions.unkF == 0) {
        menu->textWidth = 1.0f;
    } else {
        menu->textWidth = 0.8f;
    }
}

/* FILE 1 ONLY | menus > inventory map and files > menu_open_f1.c */
/* How File 1 opens the menu. File 2's copy is menu_open_f2.c. */

#include "common.h"
#include "menu_open_f1.h"
#include "enums/scenario.h"

/* Opens the menu in `mode` (the low half of a; the high half is the file to show in mode 3) for `player`: 0 the items,
   1 the map (only in the scenarios that have one), 2 a page that stays 150 frames, 3 a file, 4 the options, 5 the
   options again. Except in mode 4, it does nothing while the menu is closed for good or busy, and first clears the
   timed messages and hides the virus meter.
   Games: File 1 only.
   Versions: Japanese. */
void Menu_Open(s32 a, u8 player) {
    Menu *m;
    s32 file;
    DrawObjFull *o;
    s32 mode;
    s32 i;

    if (D_0023BB98 == 1) {
        return;
    }
    mode = a & 0xFFFF;
    file = (u32)(a & 0xFFFF0000) >> 16;
    o = &gPlayers[gGamePlayerNo[0]];
    m = &gMenu;
    if (mode != 4) {
        if (m->open == 2 && mode == 0) {
            close_status_menu();
        }
        if (D_0048C01C[0] == 0 || (D_0048C019[0] & 1) || D_0048C01D[0] != 0) {
            return;
        }
        if (m->open != 0) {
            return;
        }
        clear_timed_messages();
        D_00723EC4[0] = gOptions.scenario * 100 + 10000;
        hide_virus_meter();
    }
    switch (mode) {
    case 0:
        if (o->motionKind == 9) {
            for (i = 0; i < 4; i++) {
                if (o->items[i] == 0) {
                    gItemCursor[0] = i;
                    break;
                }
            }
            if (i == 4) {
                gItemCursor[0] = 0;
            }
        }
        load_item_message_files(mode);
        D_00720BE3[0] = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gMenu.step = 0;
        D_00723F9E[0] = 0;
        gUiScreen->unk0 = 0;
        gUiScreen->sel = player;
        gUiScreen->wordsWait = 0;
        Menu_LoadPlayerItems(&m->ui, gUiScreen->sel, 1);
        reset_item_screen_marks(0);
        m->open = 1;
        show_virus_meter();
        request_bank_zero_sound_event_four();
        reset_files_background_tint();
        break;
    case 1:
        if (disabled_feature_query_zero(0x5A)) {
            D_0048BFC1[0] = 1;
            gShownMapLevels[0] = 0x1F;
        }
        gUiScreen->sel = player;
        func_006AE3D0((u8 *)gMapDefinition);
        load_item_message_files(mode);
        m->open = 2;
        gMapDefinition->magnify = 1.0f;
#ifdef VERSION_F1_PAL
        /* SLES_515.89 has the test in a function of its own (scenario_silences_map_close). */
        if (scenario_silences_map_close() != 0) {
            close_status_menu();
            return;
        }
#else
        if (gOptions.scenario != SCENARIO_OUTBREAK && gOptions.scenario != SCENARIO_HELLFIRE &&
            gOptions.scenario != SCENARIO_THE_HIVE &&
            gOptions.scenario != SCENARIO_DECISIONS_DECISIONS && gOptions.scenario != SCENARIO_BELOW_FREEZING_POINT) {
            close_status_menu();
            return;
        }
#endif
        request_bank_zero_sound_event_four();
        break;
    case 2:
        load_item_message_files(0);
        m->open = 3;
        gUiScreen->messageTimer = 150;
        register_menu_draw();
        break;
    case 3:
        load_item_message_files(mode);
        D_00720BE3[0] = 0;
        gMenu.step = 3;
        D_00723F9E[0] = 2;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gUiScreen->unk0 = 0;
        gUiScreen->sel = player;
        gUiScreen->wordsWait = 0;
        m->open = 1;
        reset_files_background_tint();
        D_00720BA4[0] = 1;
        gUiScreen->unk3074 = 0;
        gUiScreen->unk3075 = 0;
        gUiScreen->row = 0;
        gUiScreen->entryCount = (u8)count_found_files();
        gUiScreen->scroll = 0;
        gUiScreen->page = 0;
        if (open_file_by_number(file) == 0) {
            close_status_menu();
            return;
        }
        request_bank_zero_sound_event_four();
        register_menu_draw();
        D_0048BF7E[0] = 1;
        break;
    case 4:
        if (m->open == 5 || m->open == 4) {
            return;
        }
        clear_timed_messages();
        load_item_message_files(0);
        D_00720BE3[0] = 0;
        D_0048BF7E[0] = 1;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gMenu.step = 0;
        if (D_0048C027[0] == 1) {
            m->open = 5;
        } else {
            m->open = 4;
        }
        request_bank_zero_sound_event_four();
        break;
    case 5:
        load_item_message_files(0);
        D_00720BE3[0] = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        gMenu.step = 0;
        m->open = 5;
        register_menu_draw();
        break;
    }
    if (D_0030659F[0] == 0) {
        m->textWidth = 1.0f;
    } else {
        m->textWidth = kPointEight;
    }
}

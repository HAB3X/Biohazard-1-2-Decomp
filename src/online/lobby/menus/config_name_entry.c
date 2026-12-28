/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > config_name_entry.c */
/* NETWK.BIN: choosing a saved network configuration (the settings the game connects with) and typing its name on the
   soft keyboard (the on-screen keyboard). Words: a "widget" is one thing drawn on the screen with its own small task; a
   "notice" is a message box shown until the player confirms it (show_notice_then_finish). Buttons: input_pressed(0x20)
   is confirm, 0x10 cancel. Times are in frames.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "menu_ver.h"
#include "keyboard_functions.h"
#include "online_lobby_menus_decls.h"
#include "cri/string_2.h"
#include "config_name_entry_decls.h"

/* The widget that runs the name editor. */
typedef struct NameEditor {
    s8 unk0;                    /* 0x00 */
    s8 step;                    /* 0x01: of the screen that owns it */
    s8 part;                    /* 0x02: of that step */
    s8 state;                   /* 0x03: the editor's own */
#ifdef VERSION_F2
    u8 pad4[3];
    s8 slot;                    /* 0x07: which saved configuration */
#else
    u8 pad4[2];
    s8 slot;                    /* 0x06: which saved configuration */
    u8 pad7;
#endif
    u8 pad8[0x18 - 8];
    s32 wait;                   /* 0x18: frames left before it reports done */
} NameEditor;

/* The saved configurations, as far as their names. */

void Text_CensorEntry(char *, s32);

/* The screen under the name editor. */
typedef struct NameScreen {
    u8 pad0[0x43C];
    s8 choice;                  /* 0x43C: 0 the name can be edited */
    u8 pad43D[0x443 - 0x43D];
    s8 unk443;                  /* 0x443 */
} NameScreen;

s32 cursor_nav_byte(s8 *, s32, s32);
s32 run_confirm_choice_box(NameScreen *, NameEditor *, u8, u8);

/* Runs the name editor for one configuration, a frame at a time: builds its page (layout page), shows the keyboard at x
   76, y 280 for up to 16 letters, and keeps the name typed after censoring it (bad words taken out). Answers 1 on the
   third frame after the keyboard closes (a wait of 2 counted down below 0), else 0. Name: worked out from what it
   does.

   How the games differ: File 2 keeps the name when the player cancels too; File 1 keeps it only when they finish.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 ConfigName_RunEditor(NameEditor *w, s32 page) {
    s8 answer;

    switch (w->state) {
    case 0:
        /* State 0: the page. */
        w->state++;
        clear_overlay_callback_pool();
        create_overlay_layout_lists((s8)page);
        spawn_room_header_widget(0x20);
        enable_special_black_overlay_pass();
        break;
    case 1:
        /* State 1: the keyboard. */
        w->state++;
        SoftKeyboard_pos_set(76.0f, 0x118);
        SoftKeyboard_set(1, 0, 0x10, gLoginUsers.names[w->slot]);
        break;
    case 2:
        /* State 2: follow the keyboard until it closes. */
        answer = SoftKeyboard_move(gLoginUsers.names[w->slot], gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0]);
        switch (answer) {
        case 0:
            break;
#ifdef VERSION_F2
        /* File 2 keeps a cancelled name too */
        case 1:
        case -1:
            Text_CensorEntry(gLoginUsers.names[w->slot], 0x14);
            w->state++;
            w->wait = 2;
            SoftKeyboard_exit();
            break;
#else
        case 1:
            Text_CensorEntry(gLoginUsers.names[w->slot], 0x14);
            w->state++;
            w->wait = 2;
            /* Runs on into -1: close the keyboard. */
        case -1:
            SoftKeyboard_exit();
            break;
#endif
        }
        break;
    case 3:
        /* State 3: count the wait (2) down below 0, three frames, then done. */
        if (--w->wait < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The question on a configuration the player chose: use it (yes) or rename it, or cancel back to the list. Runs every
   frame while the question is up. Answers 1 when the configuration has a name and is to be used as it is, else 0. Name:
   worked out from what it does.
     0      build the question's page
     1      wait a frame
     2      up and down move; confirm goes on; cancel goes back to the list of configurations
     3, 4   close the question
     5      yes goes to 6, the other answer to 7
     6      use it: answer 1, or show a notice when it has no name
     7      rename it (ConfigName_RunEditor)
     8      after renaming: a notice when the name was left empty (and the old name comes back)
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 ConfigName_ConfirmOrRename(NameScreen *screen, NameEditor *w) {
    switch (w->step) {
    case 0:
        clear_overlay_callback_pool();
        create_overlay_layout_lists(1);
        spawn_room_header_widget(0x20);
        spawn_menu_widgets_from_table(0, 0, &screen->choice, 3);
        enable_special_black_overlay_pass();
        screen->choice = 0;
        w->step++;
        break;
    case 1:
        w->step++;
        break;
    case 2:
        /* Step 2: the answer. */
        if (cursor_nav_byte(&screen->choice, 1, 2) != 0) {
            break;
        }
        if (input_pressed(PAD_OK)) {
            request_bank12_sound_by_event(1);
            w->step++;
        } else if (input_pressed(PAD_BACK)) {
            request_bank12_sound_by_event(2);
            clear_overlay_callback_pool();
            create_overlay_layout_lists(9);
            spawn_room_header_widget(0x20);
            spawn_menu_widgets_from_table(0xB, 0, &w->slot, 3);
            enable_special_black_overlay_pass();
            Caption_Spawn(2, 1, 0);
            w->unk0 = 1;
            w->step = 0;
        }
        break;
    case 3:
        screen->unk443 = 1;
        request_modal_close_by_id_or_all_marker(0x4C);
        w->step++;
        break;
    case 4:
        w->step++;
        break;
    case 5:
        /* Step 5: by the answer. */
        if (screen->choice == 0) {
            w->step = 6;
            w->part = 0;
            w->state = 0;
        } else {
            w->step = 7;
            w->part = 0;
            w->state = 0;
        }
        break;
    case 6:
        /* Step 6: use it. */
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
            } else {
                return 1;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 0;
        }
        break;
    case 7:
        /* Step 7: rename it. */
        if (ConfigName_RunEditor(w, 2)) {
            w->step++;
        }
        break;
    case 8:
        /* Step 8: an empty name gets a notice, then the old name back. */
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
                clear_overlay_callback_pool();
                enable_special_black_overlay_pass();
            } else {
                w->step = 0;
                w->part = 0;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 0;
            w->part = 0;
            strcpy(gLoginUsers.names[w->slot], D_0062E124);
        }
        break;
    }
    return 0;
}

/* Names a new configuration from scratch: the player types its name, then chooses to keep it or type it again; leaving
   it empty goes back to the list when some are already saved, or shows a notice when none are. Runs every frame while
   the naming screen is up. Answers 1 when
   the screen is done, else -1. Name: worked out from what it does.
     0      start
     1      type the name
     2      empty with none saved: a notice; empty with some saved: back to the list; a name: on to 3
     3      keep it (5) or not (back to the start)
     4      the question after an empty name: 0 goes to 6, a later answer types it again, cancel goes back
     5, 6   done (answer 1), or a notice for an empty name and back to 4
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 ConfigName_NameNew(NameScreen *screen, NameEditor *w) {
    switch (w->step) {
    case 0:
        w->step++;
        w->state = 0;
        w->part = 0;
        break;
    case 1:
        /* Step 1: type it. */
        if (ConfigName_RunEditor(w, 0xA)) {
            w->step++;
            w->state = 0;
            w->part = 0;
        }
        break;
    case 2:
        /* Step 2: check what was typed. */
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                if (gLoginUsers.used == 0) {
                    w->part++;
                    w->state = 0;
                    clear_overlay_callback_pool();
                    enable_special_black_overlay_pass();
                    break;
                }
                w->unk0 = 0;
                w->step = 0;
                w->part = 0;
            } else {
                w->step++;
                w->part = 0;
                w->state = 0;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 0;
            w->part = 0;
        }
        break;
    case 3:
        /* Step 3: keep it or not. */
        switch (w->part) {
        case 0:
            w->part++;
            w->state = 0;
            screen->choice = 1;
            clear_overlay_callback_pool();
            create_overlay_layout_lists(3);
            spawn_room_header_widget(0x20);
            spawn_menu_widgets_from_table(0x17, 1, &screen->choice, 2);
            enable_special_black_overlay_pass();
            break;
        case 1:
            if (run_confirm_choice_box(screen, w, 2, gLoginUsers.used ? 0 : 2)) {
                w->part++;
            }
            break;
        case 2:
            switch (screen->choice) {
            case 0:
                w->step = 5;
                w->part = 0;
                strcpy(D_0062E124, gLoginUsers.names[w->slot]);
                break;
            case 1:
            case -1:
                if (gLoginUsers.used == 0) {
                    w->step = 0;
                    w->part = 0;
                } else {
                    w->unk0 = 0;
                    w->step = 0;
                    w->part = 0;
                }
                break;
            }
            break;
        }
        break;
    case 4:
        /* Step 4: the question after an empty name. */
        switch (w->part) {
        case 0:
            w->part++;
            w->state = 0;
            clear_overlay_callback_pool();
            create_overlay_layout_lists(3);
            spawn_room_header_widget(0x20);
            screen->choice = 1;
            spawn_menu_widgets_from_table(0x16, 1, &screen->choice, 2);
            enable_special_black_overlay_pass();
            break;
        case 1:
            if (run_confirm_choice_box(screen, w, 2, gLoginUsers.used ? 0 : 2)) {
                w->part++;
            }
            break;
        case 2:
            {
                /* Code note: the choice is kept as a whole number, then tested as one byte, as the original does. */
                s32 choice = screen->choice;

                if (choice == 0) {
                    w->step = 6;
                    w->part = 0;
                    w->state = 0;
                } else if ((s8)choice > 0) {
                    w->part = 3;
                    w->state = 0;
                } else {
                    w->unk0 = 0;
                    w->step = 0;
                }
            }
            break;
        case 3:
            if (ConfigName_RunEditor(w, 0xA)) {
                w->part = 0;
                w->state = 0;
            }
            break;
        }
        break;
    case 5:
        /* Steps 5 and 6: done, or a notice for an empty name. */
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
            } else {
                return 1;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 4;
            w->part = 0;
        }
        break;
    case 6:
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
            } else {
                return 1;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 4;
            w->part = 0;
        }
        break;
    }
    return -1;
}

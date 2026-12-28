/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > network_screens.c */
/* NETWK.BIN: the network screens' common layer ("Ncm"), shared by connecting, the DNAS check and the save dialog.

   net_common_w holds the screens' state. Its word at 0x2C has a bit for each part of the screen that is drawn (the
   background, the title, the dialog windows, the menus, the connecting window, the progress bar, the DNAS window); the
   Ncm_spr_* functions set and clear those bits, and the Ncm_*_disp_req functions queue the messages and menu items
   drawn this frame. The rest reads the pad (confirm, cancel, the yes/no cursor), plays the menu sounds and runs the
   full-screen fades. The names and order follow Monster Hunter's net/netwk04.c to netwk06.c and net/ncmreq01.c,
   whose code is the same; Outbreak has one more screen part, so its part bits are one higher. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "task.h"
#include "pad.h"
#include "engine_starting_up_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "network_screens_decls.h"

void reset_net_screens(s32 unused);
void Net_work_init_all(void);
void Net_demo_camera_set(void);
void Ncm_spr_kill_all(void);

void Ncm_mssage_disp_req(u8);
void Net_fade_kill(void);
void Net_setBGcolor();
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_D_MENU_set(s8, s8);
s32 read_pad_presses(void);
void play_cursor_sound(void);
s32 is_confirm_pressed(void);
void Ncm_spr_kill(u32);
s32 is_cancel_pressed(void);
void Ncm_spr_kill_all_ex_BG(void);
s32 Net_fade_execute(s16, s32, s16);
int Net_fade_check(void);
#define NETWORK_UP_ONCE BY_GAME(0xC7E, 0xC81)    /* its flag: the network has been brought up */
void Ncm_spr_BG_set(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_MESS_SET(void);
void Ncm_spr_MENU_SET(s8 a, s8 b);

/* The two lists of messages to draw, up to 8 in each: a message's number and its kind. */

void *memset(void *, int, int);

/* Once the network screens are set up, stops drawing all their parts and returns 1; returns 2 before that. Every caller
   tests the answer with "!= 0", so 2 counts as ready too and nothing ever waits on it. The network screens' modes
   call it as they start (NetMenu_ChooseConnection, NetMenu_Run and others, File 2's NetFront_ModeStart). It also
   clears two marks of the screens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 close_net_screens_when_ready(void) {
    if (!(gNetReadyFlag[0] & 1)) {
        return 2;
    }
    reset_net_screens(0);
    Net_work_init_all();
    Net_demo_camera_set();
    gNetCommonFlags[0] = 0;
    D_0023C0CC = 0;
    return 1;
}

/* 1 once the screens are ready, 2 before that. Every caller tests the answer with "!= 0", so 2 ("not ready") passes
   too. The network screens' modes ask it as they start.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Net_ReadyFlagGet(void) {
    return (gNetReadyFlag[0] & 1) == 0 ? 2 : 1;
}

#ifdef VERSION_F1
/* File 1's first network menu, once a frame: four items, BROADBAND, DIAL-UP, a third connection item (closed until the
   network has been brought up once) and the pilot name (a name kept for online play; the word "pilot" is the code's
   own). Mode 3 of File 1's network front end; the player sees this menu first. Each connection item shows a notice and
   returns; when the PlayStation 2 has already loaded the other kind of
   connection, a message says to press reset or turn the power off and on first, and the menu stays. The pilot name item
   edits the name with the on-screen keyboard and offers to save it to the memory card. Out: the chosen item plus 1 (1
   to 3), -1 on cancel, 0 while the menu is open.

   The steps are numbered in tens: 0xA is 10, 0x14 is 20, 0x1E is 30.
   The on-screen keyboard is a stand-in here: the call that should open it (func_0058E200) is empty and the one that
   answers it (func_0058E1E0) always says a name was typed. The typed name is then written from the text at memory
   address 0 (no text is ever given), so it is whatever lies there; Chat_CanSend checks it.
   Steps (net_common_w.step):
     0, 1        set the screens up and open the menu
     2           the player chooses                                    -> 3, 0xA, 0x14 or 0x1E
     3, 4, 5     the chosen connection's notice (90 frames, 3 seconds, or the circle button), then return the item
     0xA         "cannot use broadband (dial-up) now: press reset or turn the power off and on" -> back to 2
     0x14, 0x15  type the pilot name, then confirm it, type again, or go back
     0x16-0x18   "Register this pilot name?" Yes / No, then save the settings to the card
     0x19, 0x1A  "The pilot name is empty: please enter one" (150 frames, 5 seconds)
     0x1E, 0x1F  cancelled: fade out, return -1
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetMenu_ChooseConnection(void) {
    u8 *settings = CNFile;
    s32 r = 0;
    s32 pad;

    switch (net_common_w.step) {
    case 0:
        /* Step 0: wait for the screens, then clear them. */
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
            Net_setBGcolor(0);
            Net_fade_kill();
            net_common_w.parts = 0;
        }
        break;
    case 1:
        /* Step 1: open the menu with its title, its words and its window. */
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk10 = 0;
            net_common_w.timer = 0xA;
            net_common_w.cursor = 0;
            net_common_w.step++;
            Ncm_spr_BG_set();
            Ncm_spr_TITLE_set();
            Ncm_spr_MESS_SET();
            Ncm_spr_MENU_SET(1, 0);
            set_unused_net_part();
            if (net_common_w.unk11 != 0) {
                Net_fade_execute(0, 0xA, 0);
            }
            empty_network_screen_step();
        }
        break;
    case 2:
        /* Step 2: the player chooses. Up and down go round the four items, skipping the third until the network has
           been up once. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                play_cursor_sound();
                net_common_w.cursor++;
                net_common_w.cursor %= 4;
                if (net_common_w.cursor == 2 && (s8)settings[NETWORK_UP_ONCE] == 0) {
                    net_common_w.cursor++;
                    net_common_w.cursor %= 4;
                }
            } else if (pad & 1) {
                play_cursor_sound();
                net_common_w.cursor += 3;
                net_common_w.cursor %= 4;
                if (net_common_w.cursor == 2 && (s8)settings[NETWORK_UP_ONCE] == 0) {
                    net_common_w.cursor += 3;
                    net_common_w.cursor %= 4;
                }
            }
            Ncm_mssage_disp_req(net_common_w.cursor + 0x29);
            if (is_confirm_pressed() != 0) {
                gBrowserKeepAccount = 0;
                Ncm_spr_kill(0x200);
                /* Confirm: each item. */
                switch (net_common_w.cursor) {
                case 0:
                    if (LoadedDeviceType == 2) {
                        net_common_w.sub = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        net_common_w.unkA = 0;
                        net_common_w.wait = 0x5A;
                        net_common_w.timer = 0x1E;
                        break;
                    }
                    goto notice;
                case 1:
                    if (LoadedDeviceType == 1) {
                        net_common_w.sub = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        net_common_w.wait = 0x5A;
                        net_common_w.timer = 0x1E;
                        net_common_w.unkA = 1;
                        break;
                    }
                notice:
                    net_common_w.sub = 0;
                    net_common_w.step++;
                    Ncm_spr_set_diarog_s();
                    net_common_w.wait = 0x5A;
                    net_common_w.timer = 0x1E;
                    break;
                case 2:
                    if ((s8)settings[NETWORK_UP_ONCE] == 1) {
                        if (LoadedDeviceType == 2) {
                            net_common_w.sub = 0;
                            net_common_w.step = 0xA;
                            Ncm_spr_set_diarog_s();
                            net_common_w.unkA = 0;
                            net_common_w.wait = 0x5A;
                            net_common_w.timer = 0x1E;
                            break;
                        }
                    } else if (LoadedDeviceType == 1) {
                        net_common_w.sub = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        net_common_w.wait = 0x5A;
                        net_common_w.timer = 0x1E;
                        net_common_w.unkA = 1;
                        break;
                    }
                    net_common_w.sub = 0;
                    net_common_w.step++;
                    Ncm_spr_set_diarog_s();
                    net_common_w.wait = 0x5A;
                    net_common_w.timer = 0x1E;
                    break;
                case 3:
                    /* Item 4, the pilot name: start the keyboard with the name kept in the settings work. */
                    net_common_w.step = 0x14;
                    net_common_w.timer = 0xA;
                    memset(net_common_w.unk64, 0, 0x15);
                    memcpy(net_common_w.unk64, D_0023B618->unk88, 0x80);
                    break;
                }
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 0x1E;
                Net_fade_execute(0, 0x14, 1);
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        /* Step 3: the chosen connection's notice, until its 90 frames end or O is pressed. */
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
            Ncm_spr_kill(0x80);
            Ncm_spr_kill(0x100);
        } else {
            switch (net_common_w.cursor) {
            case 0:
                Ncm_mssage_disp_req(0x11);
                break;
            case 1:
                Ncm_mssage_disp_req(0x1C);
                break;
            case 2:
                if ((s8)settings[NETWORK_UP_ONCE] == 1) {
                    Ncm_mssage_disp_req(0x11);
                } else {
                    Ncm_mssage_disp_req(0x1C);
                }
                break;
            }
            if (net_common_w.timer == 0) {
                if (is_confirm_pressed() != 0) {
                    net_common_w.step++;
                    Ncm_spr_kill(0x400);
                    Ncm_spr_kill(0x80);
                    Ncm_spr_kill(0x100);
                } else {
                    Ncm_menu_disp_req(0);
                }
            } else {
                net_common_w.timer--;
                Ncm_menu_disp_req(0);
            }
        }
        break;
    case 4:
        /* Step 4: after the fade, return the item. Runs on into step 5. */
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill(0x20);
    case 5:
        r = net_common_w.cursor + 1;
        break;
    case 0xA:
        /* Step 0xA: the "cannot connect this way now" message; O goes back to the menu. */
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.unkA == 0) {
            Ncm_mssage_disp_req(0x12);
        } else {
            Ncm_mssage_disp_req(0x1D);
        }
        if (net_common_w.timer == 0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.step = 2;
                Ncm_spr_kill(0x400);
                open_first_window();
            } else {
                Ncm_menu_disp_req(0);
            }
        } else {
            net_common_w.timer--;
            Ncm_menu_disp_req(0);
        }
        break;
    case 0x14:
        /* Step 0x14: the on-screen keyboard for the pilot name. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (net_common_w.timer == 0) {
            /* The keyboard's answer (a stand-in that always says "typed"). Then build the typed name in a buffer of
               40 bytes (from address 0, see the opening), check it and copy it into the name being edited. */
            pad = func_0058E1E0();
            if (pad != 0) {
                if (pad != -1) {
                    net_common_w.step++;
                    net_common_w.timer = 0xA;
                    net_common_w.unkA = 1;
                    memset(D_0068C5A0, 0, 0x28);
                    sprintf(D_0068C5A0, D_005F4B80, 0);
                    Chat_CanSend(D_0068C5A0);
                    memset(net_common_w.unk64, 0, 0x15);
                    sprintf(net_common_w.unk64, D_005F4B80, D_0068C5A0);
                    Ncm_spr_set_diarog_m();
                    Ncm_spr_D_MENU_set(0xC, 0);
                } else {
                    net_common_w.step = 2;
                    open_first_window();
                }
                func_0058E1F0();
            }
        } else if (--net_common_w.timer == 0) {
            func_0058E200(0x4C, 0x12A, net_common_w.unk64, 0x14, 2);
        }
        break;
    case 0x15:
        /* Step 0x15: the name typed: up and down pick OK, type again, or back; O takes the choice. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(NET_MSG(0x6C));
        queue_net_item_kind2(7);
        Ncm_menu_disp_req(0xC);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 1) {
                if (net_common_w.unkA != 0) {
                    play_cursor_sound();
                    net_common_w.unkA--;
                }
            } else if ((pad & 2) && net_common_w.unkA != 2) {
                play_cursor_sound();
                net_common_w.unkA++;
            }
            net_common_w.unkA %= 3;
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x400);
                switch (net_common_w.unkA) {
                case 0:
                    if (net_common_w.unk64[0] == 0) {
                        net_common_w.step = 0x19;
                        net_common_w.timer = 0xA;
                    } else {
                        net_common_w.timer = 0xA;
                        net_common_w.step++;
                        memset(D_0023B618->unk88, 0, 0x80);
                        memcpy(D_0023B618->unk88, net_common_w.unk64, strlen(net_common_w.unk64));
                    }
                    break;
                case 1:
                    net_common_w.step = 0x14;
                    net_common_w.timer = 0xA;
                    break;
                case 2:
                    net_common_w.step = 2;
                    open_first_window();
                    break;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                Ncm_spr_kill(0x400);
                net_common_w.step = 2;
                open_first_window();
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x16:
        /* Step 0x16: open the "register this name?" question. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            net_common_w.timer = 0xA;
            Ncm_spr_set_diarog_m();
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x17:
        /* Step 0x17: the question: Yes saves, No or X goes back to the menu. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(NET_MSG(0x74));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub = 0;
                net_common_w.unk3 = 0;
                net_common_w.timer = 0;
                net_common_w.step++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.step = 2;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                Ncm_spr_kill(0x400);
                open_first_window();
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x18:
        /* Step 0x18: save the settings file to the memory card, then back to the menu. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        switch (NetFile_SaveToCard()) {
        case 1:
            Ncm_spr_kill(0x400);
            net_common_w.timer = 0;
            net_common_w.step = 2;
            open_first_window();
            break;
        case -1:
            Ncm_spr_kill(0x400);
            net_common_w.timer = 0;
            net_common_w.step = 2;
            open_first_window();
            break;
        }
        break;
    case 0x19:
        /* Step 0x19: open the "the name is empty" message. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            net_common_w.timer = 0x96;
            Ncm_spr_set_diarog_m();
        }
        break;
    case 0x1A:
        /* Step 0x1A: the message, 150 frames (O ends it after 30), then type again. */
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(NET_MSG(0x77));
        if (net_common_w.timer == 0) {
            Ncm_spr_kill(0x400);
            net_common_w.step = 0x14;
            net_common_w.timer = 0xA;
            memset(net_common_w.unk64, 0, 0x15);
            memcpy(net_common_w.unk64, D_0023B618->unk88, strlen(D_0023B618->unk88));
        } else if (--net_common_w.timer < 0x78 && is_confirm_pressed() != 0) {
            Ncm_spr_kill(0x400);
            net_common_w.step = 0x14;
            net_common_w.timer = 0xA;
            memset(net_common_w.unk64, 0, 0x15);
            memcpy(net_common_w.unk64, D_0023B618->unk88, strlen(D_0023B618->unk88));
        }
        break;
    case 0x1E:
        /* Step 0x1E: cancelled: after the fade, clear the screens. Runs on into 0x1F. */
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 0x1F:
        r = -1;
        break;
    }
    return r;
}
#endif

/* The network menu (both games), once a frame: three items: 0 connect to the Multi-Matching BB server (Capcom's online
   service) and play online; 1 the second item, closed until the network has been brought up once (choosing it sends
   File 1's front end to its start-up flags mode, set_network_start_flags, and then to "join?"); 2 erase the
   Multi-Matching BB login id and password from the NET file (the network settings file), closed until a login is saved.
   The cursor skips closed items. Mode 4 of File 1's network front end (File 2: NetFront_RunModes). Message 54 is the
   menu's own text; each item shows its own line of help, messages 45 on. Out: the chosen item plus 1, -1 on cancel, 0
   while the menu is open.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 NetMenu_Run(void) {
    u8 *settings = CNFile;
    s32 r = 0;
    s32 pad;
    s32 cursor;

    switch (net_common_w.step) {
    case 0:
        /* Step 0: wait for the screens, then clear them. */
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk10 = 0;
            net_common_w.step++;
            Net_fade_kill();
            Net_setBGcolor(0);
        }
        break;
    case 1:
        /* Step 1: open the menu with its title, its words and its window. */
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.step++;
            net_common_w.timer = 0xA;
            Ncm_spr_BG_set();
            Ncm_spr_TITLE_set();
            Ncm_spr_MESS_SET();
            Ncm_spr_MENU_SET(2, 0);
            empty_network_screen_step();
        }
        break;
    case 2:
        /* Step 2: the player chooses; each item shows its own line of help (messages 45 on). */
        Ncm_mssage_disp_req(0x36);
        Ncm_menu_disp_req(1);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                cursor = net_common_w.cursor;
                for (;;) {
                    cursor++;
                    switch (cursor) {
                    case 1:
                        if ((s8)settings[NETWORK_UP_ONCE] == 0) {
                            continue;
                        }
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    case 2:
                        if ((s8)settings[F1_US(0x960, 0xAF0)] == 0) {
                            continue;
                        }
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    }
                    break;
                }
            } else if (pad & 1) {
                cursor = net_common_w.cursor;
                for (;;) {
                    cursor--;
                    switch (cursor) {
                    case 0:
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    case 1:
                        if ((s8)settings[NETWORK_UP_ONCE] == 0) {
                            continue;
                        }
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    }
                    break;
                }
            }
            Ncm_mssage_disp_req(net_common_w.cursor + 0x2D);
            if (is_confirm_pressed() != 0) {
#ifdef VERSION_F1_US    /* US File 1 fades the music out unless the third entry is chosen */
                if (net_common_w.cursor != 2) {
                    configure_stream_channel_level_ramp(0, 0, 0xA);
                }
#endif
                gBrowserKeepAccount = 0;
                Ncm_spr_kill(0x200);
                Ncm_spr_kill(2);
                Ncm_spr_kill(4);
                switch (net_common_w.cursor) {
                case 0:
                case 1:
                case 2:
                    net_common_w.step++;
                    break;
                }
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 0x1E;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        /* Steps 3 and 4: return the chosen item. */
        net_common_w.step++;
    case 4:
        r = net_common_w.cursor + 1;
        Ncm_spr_kill(0x80);
        Ncm_spr_kill(0x100);
        break;
    case 5:
        /* Steps 5 and 6: return -1. */
        net_common_w.step++;
        Ncm_spr_kill(0x80);
        Ncm_spr_kill(0x100);
    case 6:
        r = -1;
        break;
    case 0x1E:
        /* Steps 0x1E and 0x1F: cancelled: clear the screens, return -1. */
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 0x1F:
        r = -1;
        break;
    }
    return r;
}

/* Asks whether to erase the Multi-Matching BB login id and password kept in the NET file, the cursor on No. Yes clears
   them and saves the file to the memory card (putting them back if the save fails), then shows the done message for up
   to 90 frames (3 seconds). Mode 8 of File 1's network front end (File 2: NetFront_RunModes), from the network menu's
   third item. The ID is 11 bytes of the settings file (2,400 bytes in) and the password 9 bytes (from 2,411); the
   lobby's record of the player (156 bytes in File 1, 164 in File 2) is cleared too. Out: 1 once erased, -1 on No,
   cancel or a failed save, 0 while working.
   Name: worked out from what it does.

   How the games differ: File 2 has one more step (0x14), the done message again, that nothing here leads to.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 NetMenu_EraseLogin(void) {
    u8 *settings = CNFile;
    s32 r = 0;
    s32 pad;

    switch (net_common_w.step) {
    case 0:
        /* Step 0: wait for the screens, then clear them. */
        Ncm_spr_TITLE_set();
        Ncm_mssage_disp_req(0x36);
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
            Net_fade_kill();
        }
        break;
    case 1:
        /* Step 1: open the question's window. */
        if (Net_ReadyFlagGet() != 0) {
            Ncm_mssage_disp_req(0x36);
            net_common_w.step++;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 1;
            Ncm_spr_set_diarog_m();
            Ncm_spr_D_MENU_set(4, 2);
            empty_network_screen_step();
        }
        break;
    case 2:
        /* Step 2: the question (the login id and password lines); up and down, O, X. */
        Ncm_mssage_disp_req(0x36);
        Ncm_mssage_disp_req(0x17);
        Ncm_mssage_disp_req(0x18);
        Ncm_mssage_disp_req(0x19);
        queue_net_item_kind2(1);
        queue_net_item_kind2(2);
        Ncm_menu_disp_req(5);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 1) {
                if (net_common_w.unkA != 0) {
                    play_cursor_sound();
                    net_common_w.unkA = 0;
                }
            } else if ((pad & 2) && net_common_w.unkA != 1) {
                play_cursor_sound();
                net_common_w.unkA = 1;
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.step++;
                } else {
                    net_common_w.step = 0x64;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                Ncm_spr_kill(2);
                net_common_w.step = 0x64;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        /* Step 3: keep a copy of the ID and password, then clear them and the lobby's record of the player. */
        Ncm_mssage_disp_req(0x36);
        Net_McWorkInit();
#ifdef VERSION_F1_US    /* US File 1 keeps one 0x10-byte login at 0xAF0 and no password */
        memcpy(keep_mmbb_id, settings + 0xAF0, 0xB);
        memset(settings + 0xAF0, 0, 0x10);
#else
        memcpy(keep_mmbb_id, settings + 0x960, 0xB);
        memcpy(keep_mmbb_password, settings + 0x96B, 9);
        memset(settings + 0x960, 0, 0xB);
        memset(settings + 0x96B, 0, 9);
#endif
        memset(gLobbyRecord, 0, BY_GAME(F1_US(0x9C, 0xA0), 0xA4));
        net_common_w.sub = 0;
        net_common_w.step++;
        Ncm_spr_set_diarog_m();
        break;
    case 4:
        /* Step 4: save the file; on failure put the id and password back. */
        Ncm_mssage_disp_req(0x36);
        switch (SaveNetFile()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            Ncm_spr_set_diarog_s();
            net_common_w.timer = 0x5A;
            break;
        case -1:
            net_common_w.step = 0x64;
#ifdef VERSION_F1_US
            memcpy(settings + 0xAF0, keep_mmbb_id, 0x10);
#else
            memcpy(settings + 0x960, keep_mmbb_id, 0xB);
            memcpy(settings + 0x96B, keep_mmbb_password, 9);
#endif
            break;
        }
        break;
    case 5:
        /* Step 5: the done message, 90 frames (O ends it after 30). */
        Ncm_mssage_disp_req(0x36);
        Ncm_mssage_disp_req(0x1A);
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
        } else if (net_common_w.timer < 0x3C && is_confirm_pressed() != 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
        }
        break;
    case 6:
        r = 1;
        break;
#ifdef VERSION_F2
    case 0x14:
        Ncm_mssage_disp_req(0x36);
        Ncm_mssage_disp_req(0x1A);
        if (--net_common_w.timer <= 0) {
            net_common_w.step = 6;
            Ncm_spr_kill(0x400);
        } else if (net_common_w.timer < 0x3C && is_confirm_pressed() != 0) {
            net_common_w.step = 6;
            Ncm_spr_kill(0x400);
        }
        break;
#endif
    case 0x64:
        /* Steps 0x64 and 0x65: No, cancel or a failed save: return -1. */
        net_common_w.step++;
    case 0x65:
        r = -1;
        break;
    }
    return r;
}

/* The terms screen before going online with broadband: it shows the notice ("the network connection starts with
   broadband"), names the two sets of terms (Multi-Matching BB's and Capcom's online game terms) and offers Proceed or
   Back, the cursor on Back. Proceed fades out the screen and the music. Despite the function's name it is this terms
   screen, the "join?" question of the network front end (its mode 5; File 2: NetFront_RunModes). Its texts are
   messages 19 to 22; the wait after a choice is 15 frames (half a second). Out: 1 for Proceed, -1 for Back or X, 0
   while it is open.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 run_join_yes_no(void) {
    s32 r = 0;
    s32 pad;

    switch (net_common_w.step) {
    case 0:
        /* Step 0: wait for the screens, then clear them. */
        Ncm_mssage_disp_req(0x36);
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
            Net_fade_kill();
            Net_setBGcolor(0);
        }
        break;
    case 1:
        /* Step 1: open the window with the cursor on Back. */
        Ncm_mssage_disp_req(0x36);
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.step++;
            net_common_w.timer = 0xA;
            net_common_w.cursor = 1;
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(3, 2);
            empty_network_screen_step();
        }
        break;
    case 2:
        /* Step 2: up and down move between Proceed and Back; O takes it, X goes back. */
        Ncm_mssage_disp_req(0x13);
        Ncm_mssage_disp_req(0x14);
        Ncm_mssage_disp_req(0x16);
        Ncm_mssage_disp_req(0x15);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                if (net_common_w.cursor != 1) {
                    play_cursor_sound();
                    net_common_w.cursor = 1;
                }
            } else if ((pad & 1) && net_common_w.cursor != 0) {
                play_cursor_sound();
                net_common_w.cursor = 0;
            }
            if (is_confirm_pressed() != 0) {
                net_common_w.step++;
                net_common_w.wait = 0xF;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 6;
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        /* Step 3: after 15 frames: Proceed fades out; Back goes to step 6. */
        Ncm_mssage_disp_req(0x13);
        Ncm_mssage_disp_req(0x14);
        Ncm_mssage_disp_req(0x16);
        if (--net_common_w.wait <= 0) {
            if (net_common_w.cursor == 0) {
                Ncm_spr_kill_all_ex_BG();
                net_common_w.step++;
                configure_stream_channel_level_ramp(0, 0, 0xA);
                Net_fade_execute(0, 0x14, 1);
            } else {
                Ncm_spr_kill(0x400);
                net_common_w.step = 6;
            }
        }
        break;
    case 4:
        /* Steps 4 and 5: after the fade, stop the music and return 1. */
        if (Net_fade_check() != 0) {
            break;
        }
        stop_three_stream_channels();
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 5:
        r = 1;
        break;
    case 6:
        /* Steps 6 and 7: after any fade, return -1. */
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
    case 7:
        r = -1;
        break;
    }
    return r;
}

/* Gets the network ready before its screens. The first time (or while a network settings session is open), it marks the
   network as brought up once and saves the NET file to the memory card, with the big window and fades in and out
   (20 frames each). Otherwise it goes straight to the end. Mode 0x1F of File 1's network front end, after connecting
   (File 2: NetFront_RunModes); the player sees the "saving" messages the first time. Out: 1 when done, 0 while
   working.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 run_network_start_steps(void) {
    u8 *settings = CNFile;
    s32 done = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        /* Step 0: already up and no session open: straight to the end. Else note that the network is up. */
        if ((s8)settings[NETWORK_UP_ONCE] == 1 && gNetcnfSessionOpen[0] == 0) {
            gNetCommonStep[0] = 6;
            break;
        }
        settings[NETWORK_UP_ONCE] = 1;
        gNetCommonStep[0]++;
        /* fallthrough */
    case 1:
        /* Step 1: wait for the screens, then clear them. */
        if (close_net_screens_when_ready() != 0) {
            gNetCommonCursor[0] = 0;
            gNetCommonStep[0]++;
            Net_setBGcolor(0);
            Net_fade_kill();
        }
        break;
    case 2:
        /* Step 2: open the big window and fade in. */
        if (Net_ReadyFlagGet() != 0) {
            gNetCommonStep[0]++;
            gNetCommonTimer[0] = 10;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Net_fade_execute(0, 0x14, 0);
            gNetCommonSub[0] = 0;
        }
        break;
    case 3:
        /* Steps 3 and 4 do nothing but move on, a frame each. */
        gNetCommonStep[0]++;
        break;
    case 4:
        gNetCommonStep[0]++;
        break;
    case 5:
        /* Step 5: save the NET file; then fade out. */
        switch (SaveNetFile()) {
        case 0:
            break;
        case 1:
            gNetcnfSessionOpen[0] = 0;
            /* fallthrough */
        case -1:
            gNetCommonStep[0]++;
            Net_fade_execute(0, 0x14, 1);
            break;
        }
        break;
    case 6:
        /* Step 6: after the fade, clear the screens and finish. */
        if (Net_fade_check() != 0) {
            break;
        }
        gNetCommonStep[0]++;
        Ncm_spr_kill_all();
        /* fallthrough */
    case 7:
        done = 1;
        break;
    }
    return done;
}

/* Gets the update steps (ms_net_patch_set) ready: clears their step and sub-step and marks the network screens as
   ready. The lobby's update screen (LobbyPatch_RunStep) calls it before the update steps start.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ms_net_patch_set_init(void) {
    D_0068C749[0] = 0;
    D_0068C74A[0] = 0;
    gNetReadyFlag[0] = 1;
}

#ifdef VERSION_F2
/* File 2's game update check at the network start, one step a frame (Monster Hunter's ms_net_patch_set). It asks
   whether to look for an update, loads the DNAS program (Sony's disc check, which also downloads), downloads the update
   ("patch") into memory, saves it to the memory card and applies it to the game's code; each failure shows its message.
   The step and its sub-step are net_common_w.unk158[1] and [2]. Out: 0 while it runs; 1 when the update is in; -1 when
   the player stops. The lobby's update screen (LobbyPatch_RunStep) runs it every frame; the player sees the update's
   questions and messages. Times are frames at 30 a second.

   Steps (the numbers in the code are hex: 0x14 is 20, 0x22 is 34, 0x32 is 50, 0x46 is 70):
     0         set up (sub-steps 0 to 2: clear, then the two "ready" tests, which never wait), open the big window
     1, 2      the question "look for an update?" (message 82): it closes on its own after 3,600 frames (2 minutes)
               as a no; no, cancel or the time running out go to 50
     3 to 6    load the DNAS program and start; a failure goes to 34
     20 to 25  download the update and save it to the memory card (McActResult is the card's answer); done -> 70
     34 to 38  a DNAS error, then 50
     50 to 55  "stop connecting and go back to the menu?" (message 84, also closing on its own after 2 minutes): Yes
               stops (answer -1), No goes back to the question
     70 to 73  apply the update to the game's code (patches 0, 4, 10 and 9) and finish (answer 1)
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 ms_net_patch_set (mh1-xbox, MIT), as File 1's
s32 ms_net_patch_set(void) {
    s32 r;
    s32 result;
    UpdatePatchRecord *info;

    info = (UpdatePatchRecord *)gCurrentUpdatePatchInfo[0];
    result = 0;
    switch (net_common_w.unk158[1]) {
    case 0:
        /* Step 0: start. */
        switch (net_common_w.unk158[2]) {
        case 0:
            net_common_w.unk158[2]++;
            net_common_w.unk15 = 0;
            net_common_w.message = 0;
            net_common_w.unk80 = 0;
            reset_net_screens(0);
            Net_work_init_all();
            Net_setBGcolor(0);
            Net_fade_kill();
            break;
        case 1:
            /* Sub-steps 1 and 2: the "ready" tests (neither waits), then open the window for the question. */
            if (close_net_screens_when_ready() != 0) {
                net_common_w.unk158[2]++;
            }
            break;
        case 2:
            if (Net_ReadyFlagGet() != 0) {
                net_common_w.unk158[1]++;
                net_common_w.unk158[2] = 0;
                Ncm_spr_BG_set();
                Ncm_spr_set_diarog_b();
                net_common_w.unkA = 1;
                Ncm_spr_D_MENU_set(0xB, 2);
                net_common_w.timer = 0xA;
            }
            break;
        }
        break;
    case 1:
        /* Steps 1 and 2: the question (message 82, yes/no), after a 10-frame pause; then 3,600 frames (2 minutes) to
           answer before it counts as no. Yes goes on (step 3); no, cancel or the time running out go to 50. */
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.timer = 0xE10;
            net_common_w.unkA = 1;
            net_common_w.unk158[3] = 0;
            net_common_w.sub = 0;
            net_common_w.unk158[1]++;
            net_common_w.unk3 = 0;
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                    Ncm_spr_kill_all_ex_BG();
                } else {
                    net_common_w.unk158[1] = 0x32;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x32;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 3:
        /* Steps 3 to 6: load the DNAS program and start the download; a failure goes to 34 (0x22). */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_set_diarog_b();
            Net_ScreensStartStop(1);
        }
        break;
    case 4:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.wait = 0x18;
            net_common_w.unk15 = 1;
            net_common_w.unk158[3] = 0;
            net_common_w.timer = 0;
            net_common_w.unkA = 0;
            net_common_w.unk80 = 0;
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 5:
        if (--net_common_w.wait <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.wait = 0;
        }
        break;
    case 6:
        if (count_held_button(&net_common_w.unkA) != 0) {
            net_common_w.wait = 0x1F;
        }
        r = InetDNAS2ConnectInstall((s8 *)&net_common_w.unk158[3], &net_common_w.wait, &net_common_w.timer);
        if (r < 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 0x22;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[3] = 0;
            net_common_w.timer = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        } else if (r > 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 0x14;
            net_common_w.unk158[3] = 0;
            net_common_w.wait = 0;
            *(s32 *)net_common_w.unk84 = D_006357C8[0];
            gCurrentUpdatePatch[0] = gOptionsWorkMemory[0];
            gCurrentUpdatePatchWork[0] = gCurrentUpdatePatch[0] + 0x8000;
            gCurrentUpdatePatchInfo[0] = gCurrentUpdatePatchWork[0] + 0x8000;
            memcpy((void *)gCurrentUpdatePatch[0], D_00672AB0, 0x8000);
        }
        break;
    case 0x14:
        /* Steps 20 to 25 (0x14 to 0x19): download the update and save it to the memory card; the card's answer picks
           70 (0x46, apply) or 25 (0x19, back to the question). */
        Net_ScreensStartStop(2);
        net_common_w.unk158[1]++;
        net_common_w.unk158[2] = 0;
        break;
    case 0x15:
        r = InetDNAS2ConnectNetStart((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                gCurrentUpdatePatch[0], *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            net_common_w.timer = r;
            net_common_w.unk158[1] = 0x16;
            net_common_w.wait = 0x72;
            net_common_w.unk15 = 3;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            info->size = r;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x22;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        }
        break;
    case 0x16:
        if (--net_common_w.wait <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        } else if (net_common_w.wait < 0x3D && is_confirm_pressed() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x17:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.sub = 0;
            net_common_w.unk3 = 0;
            Ncm_spr_set_diarog_b();
            strncpy(info->id, D_006357CC, 0xA);
            strncpy(info->unkA, D_006357DC, 4);
            Card_SetUpScreenF2(4, 1);
        }
        break;
    case 0x18:
        if (SaveScreen_RunF2(0x18) == 0) {
            result = McActResult();
            if (result == 0) {
                memcpy(gUpdatePatch, (void *)gCurrentUpdatePatch[0], 0x8000);
                memset(gUpdatePatchInfo, 0, 0x40);
                memcpy(gUpdatePatchInfo, (void *)gCurrentUpdatePatchInfo[0], 0x18);
                gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
                gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
                gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
                memcpy((void *)gCurrentUpdatePatchWork[0], (void *)gCurrentUpdatePatch[0], 0x8000);
                net_common_w.unk158[3] = 0;
                net_common_w.unk158[1] = 0x46;
                *(s32 *)net_common_w.unk84 = info->size;
                net_common_w.unk15 = 1;
                net_common_w.wait = 0;
                net_common_w.unk80 = 0;
            } else {
                net_common_w.unk158[1] = 0x19;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x19:
        if (--net_common_w.timer <= 0) {
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(0xB, 2);
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 1;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 1;
        }
        break;
    case 0x22:
        /* Steps 34 to 38 (0x22 to 0x26): a DNAS error, then 50 (0x32). */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk15 = 3;
            net_common_w.timer = 0x2D;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 0x23:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x24:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 5;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 0x25:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x13B;
            net_common_w.wait = 0xD2;
        }
        break;
    case 0x26:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 0;
            Ncm_spr_kill(0x04000000);
        } else if (net_common_w.timer <= net_common_w.wait && is_confirm_pressed() != 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x04000000);
        }
        break;
    case 0x32:
        /* Steps 50 to 55 (0x32 to 0x37): "stop connecting and go back to the menu?": Yes stops (result -1), No goes
           back to the
           question. */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xF;
            net_common_w.unkA = 1;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x33:
        /* Step 51: after the pause, 3,600 frames (2 minutes) to answer. */
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x34:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1 && net_common_w.unkA != 0) {
                net_common_w.unkA = 0;
                play_cursor_sound();
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            } else if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    Ncm_spr_kill(0x400);
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                } else {
                    net_common_w.unk158[1] = 0x37;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x37;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x35:
        if (--net_common_w.timer <= 0) {
            Ncm_spr_kill_all();
            memset(D_00672AB0, 0, 0x8000);
            gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
            gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
            gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
            result = -1;
        }
        break;
    case 0x36:
        gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
        gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
        gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
        result = -1;
        break;
    case 0x37:
        if (--net_common_w.timer <= 0) {
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(0xB, 2);
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 1;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 1;
        }
        break;
    case 0x46:
        /* Steps 70 to 73 (0x46 to 0x49): apply the update to the game's code, then finish (result 1). */
        r = func_006AF1D0((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                gCurrentUpdatePatchWork[0], *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            memcpy(gVersionStamp, info->id, 0xA);
            apply_overlay_patch(0);
            apply_overlay_patch(4);
            if (is_overlay_loaded(9, 1) != 0) {
                apply_overlay_patch(0xA);
            } else if (is_overlay_loaded(8, 1) != 0) {
                apply_overlay_patch(9);
            }
            net_common_w.unk158[2] = 0;
            net_common_w.timer = 0x18;
            net_common_w.unk15 = 3;
            net_common_w.unk158[3] = 0;
            net_common_w.unk158[1]++;
            net_common_w.wait = 0;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x22;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        }
        break;
    case 0x47:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            Net_fade_execute(0, 0x14, 1);
        }
        break;
    case 0x48:
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
        }
        break;
    case 0x49:
        gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
        gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
        gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
        result = 1;
        break;
    }
    return result;
}
#else
/* File 1's game version check at the network start, one step a frame (Monster Hunter's ms_net_patch_set). It reads the
   system data from the memory card and compares its game version with the one the game runs. Same version: it reads the
   saved update ("main data") from the card and applies it to the game's code. A newer version: it says so ("to play
   online you need the main data of version ..."), checks the version through the DNAS program (Sony's online disc
   check), downloads and saves the main data, and applies it. Each failure shows its message. The step, the sub-step and
   the DNAS step are net_common_w.unk158[1], [2] and [3]. Out: 0 while it runs; 1 when the game is up to date; -1 when
   the player stops.

   Steps (unk158[1]):
     0-3        set up, open the big window
     4          read the system data (the game's save) from the card (NetAutoLoad): same version -> 5, newer -> 0x14,
                none -> 0x32
     5-10       load the DNAS program, "the system data of version ... was found on the memory card"
     11-14      read the main data from the card and apply it; done (result 1); a failure -> 0x2C
     0x14-0x19  a newer version: load the DNAS program, "the game version has been updated" with a question
     0x1D-0x1E  "checking the game version, please wait"
     0x20-0x22  the DNAS version check
     0x23-0x26  download the main data and save it; 0x25 goes on to 11 (apply) or back to the question
     0x28-0x2B  messages, then 0x32
     0x2C-0x30  a DNAS error
     0x32-0x37  "the main data was not found ...": stop (result -1) or try again (step 3)
     0x46-0x4B  "stop connecting and go back to the menu?": Yes (result -1) or No (back to 0x19)
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 ms_net_patch_set (mh1-xbox, MIT), by its place after ms_net_patch_set_init and the same steps
s32 ms_net_patch_set(void) {
    s32 r;
    s32 result;
    UpdatePatchRecord *info;

    result = 0;
    info = (UpdatePatchRecord *)gUpdatePatchInfo;
    switch (net_common_w.unk158[1]) {
    case 0:
        /* Steps 0 to 3: clear the screens, open the big window. */
        switch (net_common_w.unk158[2]) {
        case 0:
            net_common_w.unk158[2]++;
            break;
        default:
            net_common_w.unk158[1]++;
            net_common_w.unk158[2] = 0;
            net_common_w.unk15 = 0;
            net_common_w.message = 0;
            net_common_w.unk80 = 0;
            reset_net_screens(0);
            Net_work_init_all();
            Net_setBGcolor(0);
            Net_fade_kill();
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
            break;
        }
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 2:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            net_common_w.timer = 0xA;
        }
        break;
    case 3:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.sub = 0;
            net_common_w.unk3 = 0;
            net_common_w.timer = 0;
        }
        break;
    case 4:
        /* Step 4: read the system data (the game's save, NetAutoLoad) and compare the versions. */
        r = NetAutoLoad();
        switch (r) {
        case 0:
            break;
        case 1:
            if (strncmp(D_00639ACC, info->id, 0xA) == 0) {
                net_common_w.unk158[1]++;
                net_common_w.unk7F = 0;
            } else {
                net_common_w.unk158[1] = 0x14;
                net_common_w.unk7F = 1;
            }
            D_0023C0D0 = D_0023C0E4;
            net_common_w.timer = 0xA;
            net_common_w.unk11 = 1;
            Net_fade_execute(0, 0x14, 1);
            break;
        case -1:
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
        }
        break;
    case 5:
        /* Steps 5 to 9: fade, load the DNAS program, open the screens again. */
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk11 = 1;
            Ncm_spr_kill_all();
        }
        break;
    case 6:
        if (Net_LoadOverlay(1) != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x1E;
        }
        break;
    case 7:
        if (--net_common_w.timer == 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 8:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 9:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Net_fade_execute(0, 0x14, 0);
        }
        break;
    case 10:
        /* Step 10: "found on the memory card"; get ready to read the main data. */
        Ncm_mssage_disp_req(0x51);
        queue_net_item_kind2(9);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            *(s32 *)net_common_w.unk84 = info->size;
            net_common_w.unk15 = 1;
            net_common_w.wait = 0;
            net_common_w.unk80 = 0;
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
        }
        break;
    case 11:
        /* Step 11: read the main data from the card a piece a frame; when it is in, apply it to the game's code. */
        if ((s8)net_common_w.unk7F == 0) {
            Ncm_mssage_disp_req(0x51);
            queue_net_item_kind2(9);
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x5B));
        }
        r = func_00743F50((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                          gUpdatePatchWork, *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            apply_overlay_patch(0);
            net_common_w.unk158[2] = 0;
            net_common_w.timer = 0x5A;
            net_common_w.unk15 = 3;
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            net_common_w.wait = 0;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x2C;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = D_0023C244;
        }
        break;
    case 12:
        /* Step 12: show the message (90 frames, O after 30), then fade. */
        if ((s8)net_common_w.unk7F == 0) {
            Ncm_mssage_disp_req(0x51);
            queue_net_item_kind2(9);
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x5B));
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            Net_fade_execute(0, 0x14, 1);
        } else if (net_common_w.timer < 0x3C && is_confirm_pressed() != 0) {
            net_common_w.unk158[1]++;
            Net_fade_execute(0, 0x14, 1);
        }
        break;
    case 13:
        /* Steps 13 and 14: done: result 1. */
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
        case 14:
            result = 1;
        }
        break;
    case 0x14:
        /* Steps 0x14 to 0x18: a newer version: fade, load the DNAS program, open the question. */
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk11 = 1;
            Ncm_spr_kill_all();
        }
        break;
    case 0x15:
        if (Net_LoadOverlay(1) != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x1E;
        }
        break;
    case 0x16:
        if (--net_common_w.timer == 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 0x17:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 0x18:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xF;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(0xB, 2);
            Net_fade_execute(0, 0x14, 0);
        }
        break;
    case 0x19:
        /* Step 0x19 on: "the game version has been updated": the question. */
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x1A:
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x46;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                } else {
                    net_common_w.unk158[1] = 0x46;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x46;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x1B:
        Ncm_mssage_disp_req(0x52);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
        }
        break;
    case 0x1C:
        Ncm_mssage_disp_req(0x53);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            Net_McWorkInit();
            McActInit(0);
        }
        break;
    case 0x1D:
        /* Steps 0x1D and 0x1E: checking the version. */
        Ncm_mssage_disp_req(0x53);
        if (func_00593730(1) != 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk79 = D_0023C0D0;
            McActSave0Set(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000, 0);
        }
        break;
    case 0x1E:
        Ncm_mssage_disp_req(0x53);
        McActMain();
        r = McActResult();
        switch (r) {
        case -251:
        case 0:
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill_all_ex_BG();
            break;
        case -254:
        case -256:
        case -253:
        case -252:
            net_common_w.unk158[1] = 0x2A;
            net_common_w.timer = 0xA;
            net_common_w.message = 6;
            break;
        case -255:
            net_common_w.unk158[1] = 0x28;
            net_common_w.timer = 0xA;
            net_common_w.message = 5;
            break;
        }
        break;
    case 0x1F:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 0x20:
        /* Steps 0x20 to 0x22: the DNAS version check. */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            net_common_w.unk15 = 1;
            net_common_w.timer = 0;
            net_common_w.wait = 0;
            net_common_w.unkA = 0;
            net_common_w.unk80 = 0;
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 0x21:
        if (start_cancel_check(&net_common_w.unkA) != 0) {
            net_common_w.wait = 0x1E;
        }
        r = func_007437E0((s8 *)&net_common_w.unk158[3], &net_common_w.wait, &net_common_w.timer, 1);
        if (r < 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 0x2C;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[3] = 0;
            net_common_w.timer = 0;
            net_common_w.unk80 = D_0023C244;
        } else if (r > 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            net_common_w.wait = 0;
            *(s32 *)net_common_w.unk84 = D_00639AC8[0];
            memcpy(gUpdatePatch, gUpdatePatchWork, 0x8000);
        }
        break;
    case 0x22:
        r = func_00743E10((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                          gUpdatePatch, *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            net_common_w.timer = r;
            net_common_w.unk158[1] = 0x23;
            net_common_w.wait = 0x72;
            net_common_w.unk15 = 3;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            info->size = r;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x2C;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = D_0023C244;
        }
        break;
    case 0x23:
        /* Steps 0x23 to 0x26: download and save the main data. */
        if (--net_common_w.wait <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        } else if (net_common_w.wait < 0x3D && is_confirm_pressed() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x24:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.sub = 0;
            net_common_w.unk3 = 0;
            Ncm_spr_set_diarog_b();
            strncpy(info->id, D_00639ACC, 0xA);
            strncpy(info->unkA, D_00639ADC, 4);
        }
        break;
    case 0x25:
        r = run_card_screen();
        switch (r) {
        case 1:
            net_common_w.unk158[3] = 0;
            net_common_w.unk158[1] = 0xB;
            *(s32 *)net_common_w.unk84 = info->size;
            net_common_w.wait = 0;
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
            net_common_w.unk80 = 0;
            net_common_w.unk15 = 1;
            break;
        case -1:
            net_common_w.unk158[1] = 0x26;
            net_common_w.timer = 0xA;
        }
        break;
    case 0x26:
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x19;
            net_common_w.timer = 0xA;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x28:
        /* Steps 0x28 to 0x2B: show a message, then go on. */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x96;
            net_common_w.message = 5;
        }
        break;
    case 0x29:
        Ncm_mssage_disp_req((net_common_w.message + 0x51) & 0xFF);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
        } else if (net_common_w.timer < 0x5B && is_confirm_pressed() != 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
        }
        break;
    case 0x2A:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x29;
            net_common_w.timer = 0x96;
            net_common_w.message = 6;
        }
        break;
    case 0x2B:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x29;
            net_common_w.timer = 0x96;
            net_common_w.message = 7;
        }
        break;
    case 0x2C:
        /* Steps 0x2C to 0x30: a DNAS error. */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk15 = 3;
            net_common_w.timer = 0x2D;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 0x2D:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x2E:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 5;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 0x2F:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x13B;
            net_common_w.wait = 0xD2;
        }
        break;
    case 0x30:
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x46;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x04000000);
        } else if (net_common_w.timer <= net_common_w.wait && is_confirm_pressed() != 0) {
            net_common_w.unk158[1] = 0x46;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x04000000);
        }
        break;
    case 0x46:
        /* Steps 0x46 to 0x4B: "stop and go back to the menu?" */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xF;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x47:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x48:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    Ncm_spr_kill(0x400);
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                } else {
                    net_common_w.unk158[1] = 0x4B;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x4B;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x49:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
            PatchInitCS();
        }
        break;
    case 0x4A:
        result = -1;
        break;
    case 0x4B:
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x19;
            net_common_w.timer = 0xA;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x32:
        /* Steps 0x32 to 0x37: "the main data was not found". */
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xA;
            Ncm_spr_D_MENU_set(0xB, 1);
        }
        break;
    case 0x33:
        Ncm_mssage_disp_req(0x55);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x34:
        Ncm_mssage_disp_req(0x55);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xA;
            Net_fade_execute(0, 0x14, 1);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                    Net_fade_execute(0, 0x14, 1);
                } else {
                    net_common_w.unk158[1] = 0x37;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x37;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x35:
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
            PatchInitCS();
        }
        break;
    case 0x36:
        result = -1;
        break;
    case 0x37:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 3;
            net_common_w.timer = 0xF;
        }
        break;
    }
    return result;
}
#endif

/* Always 1: end_net_fade asks it every frame while a fade runs, so the fade always counts as done.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 is_fade_step_done(s32 unused) {
    return 1;
}

/* Plays the sound of a moved cursor.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void play_cursor_sound(void) {
    request_bank12_sound_by_event(0);
}

/* Plays the sound of confirm.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void play_confirm_sound(void) {
    request_bank12_sound_by_event(1);
}

/* read_pad_presses: every button pressed this frame, with the repeats of held ones (pad: controller).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_pad_presses(void) {
    return gMenuPad.pressed | gMenuPad.repeat;
}

/* LoginPad_Held: the buttons pressed this frame on controller 1 (both of its pressed words), or 0 for another
   controller (Pad: controller). The name is Monster Hunter 2's and says held, but the words read are the pressed ones.
   Name: from Monster Hunter 2's decomp.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u32 LoginPad_Held(s8 pad) {
    if (pad != 0) {
        return 0;
    }
#ifdef VERSION_F1_US    /* US File 1 goes by the buttons held */
    return gPadInputPorts->cur | gPadInputPorts->pressed2;
#else
    return gPadInputPorts->pressed | gPadInputPorts->pressed2;
#endif
}

/* net_shot_ok_ck: whether confirm (circle) was pressed this frame; plays the confirm sound when it was (ck: check).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 net_shot_ok_ck(s32 unused) {
    if (gPadInputPorts->pressed & PAD_OK) {
        play_confirm_sound();
        return 1;
    }
    return 0;
}

/* Whether cancel (cross) was pressed this frame; plays the cancel sound when it was.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 net_shot_ng_ck(s32 unused) {
    if (gPadInputPorts->pressed & NET_PAD_BACK) {
        Lobby_PlayCancelSound();
        return 1;
    }
    return 0;
}

/* Whether confirm was pressed, with its sound.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 is_confirm_pressed(void) {
    return net_shot_ok_ck(0);
}

/* Whether cancel was pressed, with its sound.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 is_cancel_pressed(void) {
    return net_shot_ng_ck(0);
}

/* The cursor after this frame's presses: up moves it back one and down on one, from 0 to max. (pad holds one on/off
   switch per button: 1 is up, 2 is down.) net_yesno_operation_move asks it every frame of a yes/no question.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static s32 cursor_index_step(u16 pad, s32 cur, s32 max) {
    if ((pad & 1) && cur != 0) {
        return cur - 1;
    }
    if ((pad & 2) && cur != max) {
        return cur + 1;
    }
    return cur;
}

/* Moves the cursor of a yes or no list with up and down. Returns 1 when the first entry was confirmed, -1 when the
   second was confirmed or cancel was pressed, and 0 otherwise.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 net_yesno_operation_move(void) {
    u16 pad = read_pad_presses();
    s32 old = gNetCommonYesNo[0];

    gNetCommonYesNo[0] = cursor_index_step(pad, old, 1);
    if (old != gNetCommonYesNo[0]) {
        play_cursor_sound();
        return 0;
    }
    if (is_confirm_pressed()) {
        return gNetCommonYesNo[0] ? -1 : 1;
    }
    return -(is_cancel_pressed() != 0);
}

/* Does nothing: the network front end (ms_network_sub, File 2's NetFront_RunModes) calls it every frame to "move
   the screens' pictures", but in this game the moving is left out.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_work_move(void) {
}

/* The network screens' draw step for one frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_trans_set(void) {
    draw_net_screens();
}

/* Whether the full-screen fade is still going on (not 0 while it runs). The network screens ask it every frame while
   they wait for a fade. Code note: declared as an int to rebuild run_join_yes_no's instructions.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int Net_fade_check(void) {
    gNetFadeRunning = FullFade_IsRunning();
    return (s8) gNetFadeRunning;
}

/* Ends any full-screen fade at once and clears the screens' note of it. The network screens call it as they start,
   so a fade left from before does not cover them.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_fade_kill(void) {
    gNetFadeRunning = 0;
    clear_fullscreen_fade();
}

/* Starts a full-screen fade of one of two colours (a table of two packed colours), picked by id: `in` 1 fades towards
   the colour and 0 away from it, over half of `frames`. The network screens call it to fade in and out between their
   pages; always answers 1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Net_fade_execute(s16 id, s32 frames, s16 in) {
    s32 color = D_0023B620[id];
    s32 half = frames / 2;

    FullFade_Start(in, color, half);
    return 1;
}

/* Goes back to the title menu's front end: releases the scene, loads font 6 (the menus' letters) and starts its list of
   texts to draw, then go_to_front_end. run_net_screens (and File 2's CnfWork_Start) call it every frame once the
   network screens have ended; the player sees the title menu again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_ReturnToFrontEnd(void) {
    release_scene_subsystems();
    load_font_and_start_text_list(6);
    go_to_front_end();
}

/* Draws no part of the network screens any more.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_all_reset(void) {
    Ncm_spr_kill_all();
}

/* Clears everything the network screens draw with (Net_all_reset).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reset_net_screens(s32 unused) {
    Net_all_reset();
}

/* Does nothing: many steps of the network screens call it to reset the screens' work, but in this game it is empty.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_work_init_all(void) {
}

/* Does nothing: the network screens call it to set the background colour (for example black, 0, as their pages open),
   but in this game it is empty, so the colour is never changed here.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_setBGcolor(void) {
}

/* Gets the memory card jobs ready (McActInit with 1, the save layout the network settings use). The network
   settings' card screens call it before their first card job.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_McWorkInit(void) {
    McActInit(1);
}

/* Does nothing: an empty function File 1's network settings file screen (NetFile_RunScreen) still calls.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_0058D760(void) {
}

/* Does nothing: close_net_screens_when_ready still calls it. By its name it once set a camera for a demo scene behind
   the screens; that was left out.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_demo_camera_set(void) {
}

/* Draws nothing more.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C3E0
void Ncm_spr_kill_all(void) {
    net_common_w.parts = 0;
}

/* Draws nothing but the background.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C3F0
void Ncm_spr_kill_all_ex_BG(void) {
    net_common_w.parts = 1;
}

/* Stops drawing the parts in flag (each part of the screens is one on/off switch in the parts word). The two menu
   windows (parts 0x200 and 0x200000) each have a closing animation, which this starts: its own part, and the
   animation's two counters set back to their start (the drawing counts them up to 10 for the width and 6 for the
   height). The network screens call it as they take a window down.
   Unlike Ncm_spr_kill2, it plays the windows' closing animation.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_kill(u32 flag) {
    gNetCommonFlags[0] &= ~flag;
    if (flag == 0x200) {
        D_0068C62E[0] = 0;
        gNetCommonFlags[0] |= 0x800000;
        D_0068C62F[0] = 1;
    } else if (flag == 0x200000) {
        D_0068C62E[0] = 0;
        gNetCommonFlags[0] |= 0x1000000;
        D_0068C62F[0] = 1;
    }
}

/* Stops drawing the parts in mask at once, with no closing animation (Ncm_spr_kill plays the windows' one). The card
   screens use it when a window should vanish, for example after cancel.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C490
void Ncm_spr_kill2(s32 mask) {
    net_common_w.parts &= ~mask;
}

/* Does nothing: by its name it shows the screens' background, but in this game it is empty (the network screens still
   call it as their pages open).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_BG_set(void) {
}

/* Draws the title.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C4D0
void Ncm_spr_TITLE_set(void) {
    net_common_w.parts |= 2;
}

/* Draws the large dialog.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C4F0
void Ncm_spr_set_diarog_b(void) {
    net_common_w.dialogSize = 0;
    net_common_w.parts |= 0x400;
}

/* Draws the middle dialog.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C510
void Ncm_spr_set_diarog_m(void) {
    net_common_w.parts |= 0x400;
    net_common_w.dialogSize = 1;
}

/* Draws the small dialog.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C540
void Ncm_spr_set_diarog_s(void) {
    net_common_w.parts |= 0x400;
    net_common_w.dialogSize = 2;
}

/* Draws the messages.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C570
void Ncm_spr_MESS_SET(void) {
    net_common_w.parts |= 4;
}

/* Opens the first menu's window from the start of its opening animation (parts 0x80, 0x100 and 0x200). b and a are
   kept for the drawing: disp_spr_sub picks the window's rows from a table by b, and the rows' layout by a. The
   choose-connection screen and the network menu call it as their menus open.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_MENU_SET(s8 a, s8 b) {
    D_0068C624[0] = b;
    D_0068C625[0] = a;
    gNetCommonBlink[0] = 0;
    gNetCommonCursorFrame[0] = 0;
    gNetCommonFlags[0] |= 0x80;
    gNetCommonFlags[0] |= 0x100;
    gNetCommonFlags[0] |= 0x200;
}

/* Draws part 0x200, the first window, from the start of its opening animation. The choose-connection screen calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void open_first_window(void) {
    gNetCommonBlink[0] = 0;
    gNetCommonCursorFrame[0] = 0;
    gNetCommonFlags[0] |= 0x200;
}

/* Opens the second menu's window (the one the yes/no questions use) from the start of its opening animation (parts
   0x80000, 0x100000 and 0x200000), keeping b and a in two marks of their own (the C's drawing does not read these two;
   it draws the second menu by the first menu's pair). The card
   screens call it before each yes/no question.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_D_MENU_set(s8 a, s8 b) {
    D_0068C626[0] = b;
    D_0068C627[0] = a;
    gNetCommonBlink[0] = 0;
    gNetCommonCursorFrame[0] = 0;
    gNetCommonFlags[0] |= 0x80000;
    gNetCommonFlags[0] |= 0x100000;
    gNetCommonFlags[0] |= 0x200000;
}

/* Draws the connecting window from its start.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0026C640
void Ncm_spr_CON_AN_set(s32 unused) {
    net_common_w.unk38[0] = 0;
    net_common_w.unk38[1] = 0;
    net_common_w.unk38[2] = 0;
    net_common_w.unk38[3] = 0;
    net_common_w.unk38[4] = 0;
    net_common_w.unk38[5] = 0;
    net_common_w.parts |= 0x1000;
}

/* Shows the progress bar.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_PRG_BAR_set(void) {
    gNetCommonFlags[0] |= 0x2000;
}

/* Shows the DNAS disc check's screen, with its animations restarted.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_DNAS_set(void) {
    D_0068C628[0] = 0;
    D_0068C629[0] = 0;
    D_0068C62A[0] = 0;
    D_0068C62B[0] = 0;
    D_0068C62C[0] = 0;
    D_0068C62D[0] = 0;
    gNetCommonFlags[0] |= 0x4000;
    gNetCommonFlags[0] |= 0x8000;
    gNetCommonFlags[0] |= 0x02000000;
}

/* Shows the DNAS disc check's error.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_DNAS_ERR_set(void) {
    gNetCommonFlags[0] |= 0x04000000;
}

/* Shows the screen's save-game part (Capcom spells it SVAE).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_spr_SVAE_GAME_set(void) {
    gNetCommonFlags[0] |= 0x10000;
}

/* Sets a part bit (0x20) that the draw routine never tests, so it shows nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_unused_net_part(void) {
    gNetCommonFlags[0] |= 0x20;
}

/* Has message id drawn this frame, as kind 0 (a help page): messages 31 and 41 to 56 go to the first list (drawn
   under the windows), the others up to 152 (File 2: 153) to the second (drawn over them). The network screens and
   their card screens call it every frame for the message the player reads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_mssage_disp_req(u8 id) {
    switch (id) {
    case 0:
        break;
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08:
    case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
    case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x20: case 0x21:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x39:
    case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F: case 0x40: case 0x41:
    case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
    case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51:
    case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
    case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61:
    case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: case 0x68: case 0x69:
    case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: case 0x70: case 0x71:
    case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: case 0x78: case 0x79:
    case 0x7A: case 0x7B: case 0x7C: case 0x7D: case 0x7E: case 0x7F: case 0x80: case 0x81:
    case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: case 0x88: case 0x89:
    case 0x8A: case 0x8B: case 0x8C: case 0x8D: case 0x8E: case 0x8F: case 0x90: case 0x91:
    case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x97: case 0x98:
#if defined(VERSION_F2) || defined(VERSION_F1_US)
    case 0x99:
#endif
#ifdef VERSION_F1_US
    case 0x9A: case 0x9B: case 0x9C: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7:
    case 0xA8: case 0xA9: case 0xAA:
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 0;
            gNetMsgQueues.countB++;
        }
        break;
    case 0x1F: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
    case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
    case 0x38:
#ifdef VERSION_F1_US
    case 0x9D: case 0x9E: case 0x9F: case 0xA0:
#endif
        if (gNetMsgQueues.countA < 8) {
            gNetMsgQueues.idA[gNetMsgQueues.countA] = id;
            gNetMsgQueues.kindA[gNetMsgQueues.countA] = 0;
            gNetMsgQueues.countA++;
        }
        break;
    }
}

/* Has error message id, 1 to 13, drawn this frame: kind 3 (short help) in the second list, over the windows. The
   connection error screens (ConnError_Show, File 2's CnfWork_ShowConnectError) call it every frame.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_err_mssage_disp_req(u8 id) {
    switch (id) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
    case 14:
    case 15:
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 3;
            gNetMsgQueues.countB++;
        }
        break;
    }
}

/* Ncm_menu_disp_req: has item id drawn this frame as kind 1 (menu lines): 0 to 2 go to the first list, 3 to 12 to the
   second (Ncm: layer shared by the network screens; disp: draw; req: request). The network screens and their card
   screens call it every frame for the menu the player sees (4 is the yes/no answers).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Ncm_menu_disp_req(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
#if defined(VERSION_F1_US) || defined(VERSION_F2_PAL)
    case 13:
    case 14:
#endif
        if (gNetMsgQueues.countA < 8) {
            gNetMsgQueues.idA[gNetMsgQueues.countA] = id;
            gNetMsgQueues.kindA[gNetMsgQueues.countA] = 1;
            gNetMsgQueues.countA++;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
    case 15:
    case 16:
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 1;
            gNetMsgQueues.countB++;
        }
        break;
    }
}

/* Queues menu item id to be drawn this frame as kind 2 (text): items 3, 4 and 6 go in the first list, the others up
   to 11 in the second. The network screens call it every frame for their text items (the names and numbers
   Net_disp_net_name draws).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void queue_net_item_kind2(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
#ifdef VERSION_F1_US    /* five more messages */
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
#endif
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 2;
            gNetMsgQueues.countB++;
        }
        break;
    case 3:
    case 4:
    case 6:
        if (gNetMsgQueues.countA < 8) {
            gNetMsgQueues.idA[gNetMsgQueues.countA] = id;
            gNetMsgQueues.kindA[gNetMsgQueues.countA] = 2;
            gNetMsgQueues.countA++;
        }
        break;
    }
}

/* Always 0: a stand-in Net_LoadOverlay asks before it loads a program part.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_0058E1D0(void) {
    return 0;
}

/* Always 1: NetMenu_ChooseConnection reads it as the on-screen keyboard's answer, so the keyboard counts as closed at
   once, as if a name was typed (a stand-in left in place of a keyboard).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_0058E1E0(void) {
    return 1;
}

/* Does nothing: NetMenu_ChooseConnection still calls it when the keyboard closes.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_0058E1F0(void) {
}

/* Does nothing: NetMenu_ChooseConnection calls it to open the keyboard on the name being typed (its place, text and
   size), but it is empty, so no keyboard opens.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_0058E200(s32 x, s32 y, char *text, s32 size, s32 mode) {
}

/* Clears the load buffer's copy of the saved network settings, 7,148 bytes. NetFile_Create calls it as it starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void clear_settings_load_buffer(void) {
    memset((void *)(gOptionsWorkMemory[0] + 0x40000), 0, 0x1BEC);
}

/* Ends the screens' fade at once: the test it asks, is_fade_step_done, always says the fade is done.
   draw_net_screens calls it every frame, last.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void end_net_fade(void) {
    if (gNetFadeRunning != 0) {
        if (gNetFadeRunning == 1) {
            if (is_fade_step_done(0) != 0) {
                gNetFadeRunning = 0;
            }
        } else if (is_fade_step_done(1) != 0) {
            gNetFadeRunning = 0;
        }
    }
}

#pragma push
/* match: draw_net_screens is built at the compiler's optimisation level 4, as the original was. */
#pragma optimization_level 4
#ifdef VERSION_F1_US
s32 SoftKeyboard_alive_check(void);
void DispSoftkeyboard(s32);
#endif
/* Draws the network screens for one frame (Monster Hunter's net_connect_draw): moves the blink and the cursor's frame
   on, then draws each part whose bit is set in net_common_w.parts, back to front: the title, frames and menus, then the
   first list of queued messages, the dialog window, the connecting animation, the progress bar, the DNAS screens, the
   save picture, the second menu and its window, and the second list of messages; last the fade. Parts 0x8, 0x10, 0x20,
   0x40, 0x800, 0x20000 and 0x40000 are never drawn here: disp_spr_sub still has their code from Monster Hunter.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_net_screens(void) {
    s32 i;

    /* The blink moves on 2 a frame; each time it passes 4, the cursor's picture moves to its next frame (8 frames, 2
       apart). */
    if ((NET_WORK.blink += 2) > 4) {
        NET_WORK.blink = 0;
        if ((NET_WORK.cursorFrame += 2) >= 0x10) {
            NET_WORK.cursorFrame = 0;
        }
    }
    /* The drawing settings for the flat pictures: among them, the usual see-through mix (0x5E, 0x32), skipping the
       almost fully see-through dots (the alpha test, 0x5F), smoothing on (0x63 at 0) and the depth not written (0x6C
       at 0), so the pictures never hide what is drawn after them. Further down, 0x63 at 0x10000 turns smoothing off
       (sharp dots) for the parts that need it, and 0 turns it back on. */
    Render_ApplyState(0xE, -1);
    Render_ApplyState(0xC, 0);
    Render_ApplyState(0x62, 0);
    Render_ApplyState(0xD, 0);
    Render_ApplyState(0x5F, 4);
    Render_ApplyState(0x60, 0);
    Render_ApplyState(0x5E, 0x32);
    Render_ApplyState(0x63, 0);
    Render_ApplyState(0x6C, 0);
    /* The back layer: background, title, messages' frame, the first menu and its window. */
    if (NET_WORK.parts & 1) {
        disp_spr_sub(1);
    }
    Render_ApplyState(0x63, 0x10000);
    if (NET_WORK.parts & 2) {
        disp_spr_sub(2);
    }
    if (NET_WORK.parts & 4) {
        disp_spr_sub(4);
    }
#ifdef VERSION_F1_US    /* US File 1 has two more parts */
    if (NET_WORK.parts & 0x8000000) {
        disp_spr_sub(0x8000000);
    }
#endif
    if (NET_WORK.parts & 0x80) {
        disp_spr_sub(0x80);
    }
    if (NET_WORK.parts & 0x100) {
        disp_spr_sub(0x100);
    }
    if (NET_WORK.parts & 0x200) {
        disp_spr_sub(0x200);
    }
    if (NET_WORK.parts & 0x800000) {
        disp_spr_sub(0x800000);
    }
    set_active_font_draw_order_second_entry(-2);
    /* The first list of words queued this frame (help pages, menu lines, names, short help), then emptied. */
    for (i = 0; i < NET_WORK.msgCountA; i++) {
        switch (NET_WORK.msgKindA[i]) {
        case 0:
            draw_help_page(NET_WORK.msgIdA[i]);
            break;
        case 1:
            draw_menu_page_lines(NET_WORK.msgIdA[i]);
            break;
        case 2:
            Net_disp_net_name(NET_WORK.msgIdA[i]);
            break;
        case 3:
            draw_short_help_page(NET_WORK.msgIdA[i]);
            break;
        }
    }
    NET_WORK.msgCountA = 0;
    Render_ApplyState(0x6C, 0);
    /* func_1B5EE0 is the main program's empty text function at that address: it does nothing (here and below). */
    func_1B5EE0(2);
    Render_ApplyState(0x6C, 0);
    /* The front layer: the dialog window, the connecting animation, the progress bar, the DNAS screens, the save
       picture, the second menu and its window. */
    if (NET_WORK.parts & 0x400) {
        disp_spr_sub(0x400);
    }
    Render_ApplyState(0x63, 0);
    if (NET_WORK.parts & 0x1000) {
        disp_spr_sub(0x1000);
    }
#ifdef VERSION_F1_US
    if (NET_WORK.parts & 0x10000000) {
        disp_spr_sub(0x10000000);
    }
#endif
    Render_ApplyState(0x63, 0x10000);
    if (NET_WORK.parts & 0x2000) {
        disp_spr_sub(0x2000);
    }
    Render_ApplyState(0x63, 0);
    if (NET_WORK.parts & 0x4000) {
        disp_spr_sub(0x4000);
    }
    if (NET_WORK.parts & 0x8000) {
        disp_spr_sub(0x8000);
    }
    if (NET_WORK.parts & 0x2000000) {
        disp_spr_sub(0x2000000);
    }
    if (NET_WORK.parts & 0x4000000) {
        disp_spr_sub(0x4000000);
    }
    if (NET_WORK.parts & 0x10000) {
        disp_spr_sub(0x10000);
    }
    Render_ApplyState(0x63, 0x10000);
    if (NET_WORK.parts & 0x80000) {
        disp_spr_sub(0x80000);
    }
    if (NET_WORK.parts & 0x100000) {
        disp_spr_sub(0x100000);
    }
    if (NET_WORK.parts & 0x200000) {
        disp_spr_sub(0x200000);
    }
    if (NET_WORK.parts & 0x1000000) {
        disp_spr_sub(0x1000000);
    }
    set_active_font_draw_order_second_entry(-0x12);
    /* The second list of words, drawn over the windows, then emptied. */
    for (i = 0; i < NET_WORK.msgCountB; i++) {
        switch (NET_WORK.msgKindB[i]) {
        case 0:
            draw_help_page(NET_WORK.msgIdB[i]);
            break;
        case 1:
            draw_menu_page_lines(NET_WORK.msgIdB[i]);
            break;
        case 2:
            Net_disp_net_name(NET_WORK.msgIdB[i]);
            break;
        case 3:
            draw_short_help_page(NET_WORK.msgIdB[i]);
            break;
        }
    }
    NET_WORK.msgCountB = 0;
    Render_ApplyState(0x6C, 0);
    func_1B5EE0(1);
    set_active_font_draw_order_second_entry(-0x32);
    func_1B5EE0(0);
#ifdef VERSION_F1_US    /* US File 1 draws the soft keyboard here */
    if (SoftKeyboard_alive_check() != 0) {
        DispSoftkeyboard(0);
    }
#endif
    /* Last the fade, then the drawing settings back as they were. */
    end_net_fade();
    Render_ApplyState(0x5F, 4);
    Render_ApplyState(0x60, 0);
    Render_ApplyState(0x5E, 0x32);
    Render_ApplyState(0x6C, 1);
    Render_ApplyState(0x63, 0);
}
#pragma pop

/* Makes picture i of the network screens the one the next parts are drawn from (its "texture": the picture held in
   the graphics chip's memory, ready to draw); returns 0 when it is not loaded. File 2 keeps the pictures in the
   settings screens' work. disp_spr_sub calls it before each part.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 use_net_picture(s32 i) {
    s32 tex;

#ifdef VERSION_F2
    tex = gNetCnfWork->tex[i];
#else
    tex = D_0068C700[i];
#endif
    if (tex == 0) {
        return 0;
    }
    flReloadTexture(1, &tex);
    Render_ApplyState(4, tex);
    return 1;
}

#pragma push
#pragma optimization_level 4
/* Draws one part of the network screens, picked by its bit (draw_net_screens calls it for each part that is on).

   Parts:
     0x1          the background (picture 0; Ncm_spr_kill_all_ex_BG turns it on, which run_join_yes_no and the
                  update steps call)
     0x2          the title
     0x4          the messages' frame
     0x80, 0x100  the first menu: its rows around the cursor, and the lit row under it
     0x200        the first menu's window, opening
     0x800000     the first menu's window, closing (Ncm_spr_kill turns it on)
     0x400        the dialog window, at one of three sizes (net_common_w.dialogSize)
     0x1000       the connecting animation
     0x2000       the progress bar
     0x4000, 0x8000, 0x2000000   the DNAS check's screen and its animations
     0x4000000    the DNAS error's message
     0x10000      the save picture
     0x80000, 0x100000   the second menu: its rows and its lit row
     0x200000     the second menu's window, opening
     0x1000000    the second menu's window, closing
     0x8, 0x10, 0x20, 0x40, 0x800, 0x20000, 0x40000   Monster Hunter's parts, never drawn in this game

   Probably a slip in the original: the cursor's "no row" mark is -0x8000, but the tests compare with 0x8000, which a
   16-bit value never equals, so the cursor is drawn (far off the screen) when no row is chosen.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: each menu layout has its own rows; File 2 steps the status fades by two.

   match: built at the compiler's optimisation level 4, as the original was.
   The tables named D_005E4B90, D_005E4BB0 and so on hold each part's pictures (place, size and image area); which
   picture each row is has been checked only where a step's comment names it.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: mh1-xbox src/main/net/f_disp.c disp_spr_sub (MIT): the same function with Monster Hunter's rows and pictures
void disp_spr_sub(s32 part) {
    s16 buf[90];
    s16 w;
    s16 h;
    s8 idx;
    s32 c;

    switch (part) {
    case 0x1:
        /* The background. */
        if (use_net_picture(0) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4B90, f2_D_005E3670), 1, 0);
        }
        break;
    case 0x2:
        /* The title. */
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4BB0, D_005E3690), 2, 0);
        }
        break;
    case 0x4:
        /* The messages' frame. */
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4C80, D_005E3760), 3, 0);
        }
        break;
    case 0x8:
        /* Parts 0x8 to 0x40: never drawn in this game. */
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4E70, f2_D_005E3950), 3, 0);
        }
        break;
    case 0x10:
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4EB0, D_005E3990), 3, 0);
        }
        break;
    case 0x20:
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E5030, D_005E3B10), 3, 0);
        }
        break;
    case 0x40:
        if (use_net_picture(7) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E5010, D_005E3AF0), 1, 0);
        }
        break;
    case 0x80:
        /* The first menu's rows around the cursor. */
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4C40, D_005E3720), 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][2];
            switch (NET_WORK.unk34[1]) {
            case 0:
                if (NET_WORK.yesNo != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor != 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x100:
        /* The first menu's lit row under the cursor. */
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4C00, f2_D_005E36E0), 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][2];
            switch (NET_WORK.unk34[1]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor == 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x200:
        /* The first menu's window, opening. */
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            NET_WORK.unk60 = -0x8000;
            switch (NET_WORK.unk34[1]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.yesNo == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk60 = 20;
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = -16;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = 56;
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk60 = 20;
                }
                if (NET_WORK.cursor == 4) {
                    NET_WORK.unk60 = 56;
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = -66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = -22;
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 22;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk60 = 110;
                }
                break;
            }
            if (NET_WORK.unk60 != 0x8000) {
                Sprites_DrawShifted(buf, 1, NET_WORK.unk60);
            }
        }
        break;
    case 0x800000:
        /* The first menu's window, closing. */
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            if (++NET_WORK.unk3E[0] > 10) {
                NET_WORK.parts &= ~0x800000;
                break;
            }
            w = buf[2];
            w = (w + NET_WORK.unk3E[0] * (0x230 - w) / 10) / 2;
            buf[0] = 0x140 - w;
            buf[2] = w * 2;
            if (++NET_WORK.unk3E[1] > 6) {
                NET_WORK.unk3E[1] = 6;
            }
            h = (0x20 - NET_WORK.unk3E[1] * 30 / 6) / 2;
            if (h <= 0) {
                h = 1;
            }
            buf[1] = 0xE0 - h;
            buf[3] = h * 2;
            Sprites_DrawShifted(buf, 1, NET_WORK.unk60);
        }
        break;
    case 0x400:
        /* The dialog window. */
        if (use_net_picture(3) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4CC0, D_005E37A0), 0xB4);
            buf[1] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][0];
            buf[11] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][0];
            buf[21] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][0];
            buf[31] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][1];
            buf[41] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][1];
            buf[51] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][1];
            buf[33] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][2];
            buf[43] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][2];
            buf[53] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][2];
            buf[61] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][3];
            buf[71] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][3];
            buf[81] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][3];
            Sprites_DrawShifted(buf, 9, 0);
        }
        break;
    case 0x800:
        /* Never drawn in this game. */
        if (use_net_picture(7) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4F10, D_005E39F0), 9, 0);
        }
        break;
    case 0x1000:
        /* The connecting animation. */
        memset(buf, 0, 0xB4);
        memcpy(buf, BY_GAME(D_005E4D80, D_005E3860), 0x14);
        if (use_net_picture(4) != 0) {
            if (++NET_WORK.unk38[0] > 60) {
                NET_WORK.unk38[0] = 0;
                if (NET_WORK.unk38[1] == 0) {
                    NET_WORK.unk38[1] = 1;
                } else {
                    NET_WORK.unk38[1] = 0;
                }
            }
            if (NET_WORK.unk38[1] != 0) {
                buf[5] = 0x80;
                buf[7] = 0xFF;
            }
            Sprites_DrawShifted(buf, 1, 0);
            if (++NET_WORK.unk38[2] > 90) {
                NET_WORK.unk38[2] = 0;
                if (NET_WORK.unk38[3] == 0) {
                    NET_WORK.unk38[3] = 1;
                } else {
                    NET_WORK.unk38[3] = 0;
                }
            }
            if (++NET_WORK.unk38[4] > 120) {
                NET_WORK.unk38[4] = 0;
                if (BY_GAME(D_0023C0B0, NET_WORK.unkC) == 1) {
                    if (++NET_WORK.unk38[5] >= 5) {
                        NET_WORK.unk38[5] = 0;
                    }
                } else {
                    if (++NET_WORK.unk38[5] >= 7) {
                        NET_WORK.unk38[5] = 0;
                    }
                }
            }
            Ncm_mssage_disp_req(NET_WORK.unk38[3] + 0x39);
            Ncm_mssage_disp_req(NET_WORK.unk38[5] + 0x3B);
        }
        break;
    case 0x2000:
        /* The progress bar. */
        if (use_net_picture(3) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4DA0, D_005E3880), 0x50);
            if (NET_WORK.timer > 100) {
                NET_WORK.timer = 100;
            }
            buf[32] = (u32)(buf[32] * NET_WORK.timer) / 100;
            Sprites_DrawShifted(buf, 4, 0);
            queue_net_item_kind2(5);
        }
        break;
    case 0x4000:
        /* The DNAS check's screen. */
        if (use_net_picture(6) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4DF0, D_005E38D0), 1, 0);
            if (NET_WORK.unk15 == 1) {
                if (++NET_WORK.unk38[2] >= 60) {
                    NET_WORK.unk38[2] = 0;
                    NET_WORK.unk38[3]++;
                    NET_WORK.unk38[3] &= 1;
                }
            } else if (NET_WORK.unk15 != 0) {
                NET_WORK.unk38[3] = 0;
            }
            if (NET_WORK.unk38[3] == 0) {
                Ncm_mssage_disp_req(0x1B);
            } else {
                Ncm_mssage_disp_req(NET_MSG(0x89));
            }
        }
        break;
    case 0x8000:
        /* The DNAS check's animations. */
        if (use_net_picture(6) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4E10, f2_D_005E38F0), 0x28);
            switch (NET_WORK.unk38[0]) {
            case 0:
                if (NET_WORK.unk15 == 1) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                }
                buf[8] = 0xFF;
                buf[18] = 0xFF;
                break;
            case 1:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 48) {
                    NET_WORK.unk38[0]++;
                    buf[8] = -1;
                    buf[18] = 0xFF;
                    break;
                }
                buf[8] = (buf[8] & 0xFF) | ((u8)(NET_WORK.unk38[1] * 255 / 48) << 8);
                buf[18] = 0xFF;
                break;
            case 2:
                switch (NET_WORK.unk15) {
                case 2:
                    NET_WORK.unk38[0] = 5;
                    NET_WORK.unk38[1] = 0;
                    break;
                case 3:
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    break;
                }
                buf[8] = -1;
                buf[18] = 0xFF;
                break;
            case 3:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 48) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    buf[8] = 0xFF;
                } else {
                    buf[8] = (buf[8] & 0xFF) | ((u8)((48 - NET_WORK.unk38[1]) * 255 / 48) << 8);
                }
                buf[18] = 0xFF;
                break;
            case 4:
                buf[8] = 0xFF;
                buf[18] = 0xFF;
                break;
            case 5:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 16) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    buf[8] = 0xFF;
                    buf[18] = -1;
                    break;
                }
                buf[8] = (buf[8] & 0xFF) | ((u8)((16 - NET_WORK.unk38[1]) * 255 / 16) << 8);
                buf[18] = (buf[18] & 0xFF) | ((u8)(NET_WORK.unk38[1] * 255 / 16) << 8);
                break;
            case 6:
                if (NET_WORK.unk15 != 2) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                }
                buf[8] = 0xFF;
                buf[18] = -1;
                break;
            case 7:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 48) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    buf[18] = 0xFF;
                } else {
                    buf[18] = (buf[18] & 0xFF) | ((u8)((48 - NET_WORK.unk38[1]) * 255 / 48) << 8);
                }
                buf[8] = 0xFF;
                break;
            case 8:
                buf[8] = 0xFF;
                buf[18] = 0xFF;
                break;
            }
            Sprites_DrawShifted(buf, 2, 0);
        }
        break;
    case 0x2000000:
        /* The DNAS check's last picture. */
        if (use_net_picture(6) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E5070, D_005E3B50), 1, 0);
            Ncm_mssage_disp_req(NET_MSG(0x79));
            Ncm_mssage_disp_req(NET_MSG(0x7A));
        }
        break;
    case 0x4000000:
        /* The DNAS error's message. */
        c = NET_WORK.unk80;
        if (c == -101) {
            idx = 0;
        } else if (c == -102) {
            idx = 1;
        } else if (c == -103) {
            idx = 2;
        } else if (c == -104) {
            idx = 3;
        } else if (c == -105) {
            idx = 4;
        } else if (c == -106) {
            idx = 5;
        } else if (c == -107) {
            idx = 6;
        } else if (c == -108) {
            idx = 7;
        } else if (c < -200 && c >= -204) {
            idx = 8;
        } else if (c < -400 && c >= -404) {
            idx = 9;
        } else if (c < -600 && c >= -626) {
            idx = 10;
        } else if (c < -700 && c >= -703) {
            idx = 11;
        } else if (c < -805 && c >= -1055) {
            idx = 12;
        } else if (c <= -1 && c >= -99) {
            idx = 12;
        } else if (c == 127) {
            idx = 14;
        } else {
            idx = 13;
        }
        Ncm_mssage_disp_req(idx + 0x42);
        if (idx != 14) {
            queue_net_item_kind2(8);
        }
        break;
    case 0x10000:
        /* The save picture. */
        if (use_net_picture(3) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4E40, D_005E3920), 2, 0);
        }
        break;
    case 0x20000:
        /* Parts 0x20000 and 0x40000: never drawn in this game. */
        if (use_net_picture(7) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4FD0, f2_D_005E3AB0), 3, 0);
        }
        break;
    case 0x40000:
        if (use_net_picture(3) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4EF0, f2_D_005E39D0), 1, 0);
        }
        break;
    case 0x80000:
        /* The second menu's rows around the cursor. */
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4C40, D_005E3720), 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][2];
            switch (NET_WORK.unk34[3]) {
            case 0:
                if (NET_WORK.yesNo != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor != 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x100000:
        /* The second menu's lit row under the cursor. */
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4C00, f2_D_005E36E0), 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][2];
            switch (NET_WORK.unk34[3]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor == 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x200000:
        /* The second menu's window, opening. */
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[2]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[2]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            NET_WORK.unk62 = -0x8000;
            switch (NET_WORK.unk34[3]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.yesNo == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk62 = 20;
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = -16;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = 56;
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk62 = 20;
                }
                if (NET_WORK.cursor == 4) {
                    NET_WORK.unk62 = 56;
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = -66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = -22;
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 22;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk62 = 110;
                }
                break;
            }
            if (NET_WORK.unk62 != 0x8000) {
                Sprites_DrawShifted(buf, 1, NET_WORK.unk62);
            }
        }
        break;
    case 0x1000000:
        /* The second menu's window, closing. */
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            if (++NET_WORK.unk3E[0] > 10) {
                NET_WORK.parts &= ~0x1000000;
                break;
            }
            w = buf[2];
            w = (w + NET_WORK.unk3E[0] * (0x230 - w) / 10) / 2;
            buf[0] = 0x140 - w;
            buf[2] = w * 2;
            if (++NET_WORK.unk3E[1] > 6) {
                NET_WORK.unk3E[1] = 6;
            }
            h = (0x20 - NET_WORK.unk3E[1] * 30 / 6) / 2;
            if (h <= 0) {
                h = 1;
            }
            buf[1] = 0xE0 - h;
            buf[3] = h * 2;
            Sprites_DrawShifted(buf, 1, NET_WORK.unk62);
        }
        break;
    }
}
#pragma pop

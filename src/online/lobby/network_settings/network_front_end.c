/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > network_front_end.c */
/* NETWK.BIN: File 1's network front end, the screens between choosing "network" on the title menu and the lobby. They
   run as modes (net_common_w.mode), each mode a task in the table D_005E6AC0 that runs a frame at a time:
     0 closes the settings screens, 1 the title notice, 2 the network settings file, 3 choosing a connection,
     4 the network menu, 5 the "join?" question, 6 the settings session, 7 connecting (connect_to_network),
     8 erasing the login, 0x1A the start-up flags, 0x1F the network start steps, 0x21 the DNAS check (Sony's check
     that the disc is genuine), 0x23 the portal page, 0x25 the lobby, 0x28 to 0x2A disconnecting, 0x2B leaving.
     The other modes do nothing (func_00596D80).
   Also here: the memory card calls for the settings file, loading the screens' pictures, starting the game from the
   lobby, and the small movie that plays behind the menus.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"
#include "task.h"
#include "keyboard_functions.h"
#include "engine_movies_decls.h"
#include "engine_text_decls.h"
#include "menus_character_select_decls.h"
#include "online_connection_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "shared_decls.h"
#include "web_pages.h"
#include "network_front_end_externs.h"
#include "capcom/browser.h"
#include "netwk_cnfwork.h"

typedef struct { u8 unk0[0xC7E]; s8 unkC7E; } NetSaveFlag;
void *memset(void *, int, int);
char *strcpy(char *, const char *);
void clr_set_work(void);
void stop_frontend_movie(void);
void *memcpy(void *, const void *, int);
void McActSaveSet(int, void *);
void load_nested_archive_partition(u8 *, u8 *, s32, s32);
void run_front_end_frame();
void init_front_end_task(); /* the task */
void set_callback_slot_cleanup(s32, u8 *);
void LobbyRecord_Clear(void);
void pause_frontend_movie(void);
void restart_frontend_movie(void);
void init_net_frontend_reentry(); /* the task */
void Lobby_RunTaskFrame(Task *t);
s32 gfx_decode_image_dispatch(char *, s32, s32, s32);
void rescache_alloc_load_variantA();
s32 LobbyDialog_GetGrow(void);
s32 func_005BE130(void);

/* Answers 1: the task of the network front end's modes that do nothing.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_00596D80(void) {
    return 1;
}

/* Runs one frame of the network front end: the task of the current mode, then, when that task has finished, the next
   mode from its result (1 is "yes" or "done", other values "back" or "failed"). Returns 1 when the player reached the
   lobby and left it for a game, -1 when they left the network screens, 0 otherwise. The way through: title notice (1),
   settings file (2), network menu (4), "join?" (5), settings session (6), connecting (7), network start (0x1F), DNAS
   check (0x21), portal page (0x23), lobby (0x25), done (0x27).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 ms_network_sub (mh1-xbox src/main/net/netwk_nm.c, MIT): the same task table, mode switch and ending
s32 ms_network_sub(void) {
    s32 ret = 0;
    s32 r;

    /* Run this mode's task; a result other than 0 ends the mode. */
    r = D_005E6AC0[net_common_w.mode]();
    if (r != 0) {
        switch (net_common_w.mode) {
        case 0:
            /* The settings screens closed: on to the title notice. */
            gNetReadyFlag[0] = 1;
            net_common_w.mode = 1;
            break;
        case 1:
            /* The title notice: on to the settings file, or leave. */
            if (r == 1) {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 2;
                gNetReadyFlag[0] = 0;
            } else {
                configure_stream_channel_level_ramp(0, 0, 8);
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x2B;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 2:
            /* The settings file: on to the network menu (the cursor on its second line when D_0035EEEE is set), or
               leave. */
            if (r == 1) {
                net_common_w.mode = 4;
                D_0023C0B0 = 1;
                gNetCommonStep[0] = 0;
                gNetReadyFlag[0] = 0;
                if (D_0035EEEE[0] == 0) {
                    gNetCommonCursor[0] = 0;
                } else {
                    gNetCommonCursor[0] = 1;
                }
            } else {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x2B;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 3:
            /* Choosing a connection: 1 the network menu, 2 mode 9, 3 the start-up flags, else leave (-1). */
            switch (r) {
            case 1:
                net_common_w.mode = 4;
                D_0023C0B0 = 1;
                gNetCommonStep[0] = 0;
                gNetReadyFlag[0] = 0;
                break;
            case 2:
                gNetCommonStep[0] = 0;
                D_0023C0B0 = 0;
                net_common_w.mode = 9;
                gNetReadyFlag[0] = 0;
                break;
            case 3:
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x1A;
                gNetReadyFlag[0] = 0;
                break;
            default:
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x2A;
                ret = -1;
                gNetReadyFlag[0] = 0;
                break;
            }
            break;
        case 4:
            /* The network menu: 1 "join?", 3 erase the login, 2 the start-up flags, else leave. */
            switch (r) {
            case 1:
                gNetCommonStep[0] = 0;
                net_common_w.mode = 5;
                gNetReadyFlag[0] = 0;
                break;
            case 3:
                gNetCommonStep[0] = 0;
                net_common_w.mode = 8;
                gNetReadyFlag[0] = 0;
                break;
            case 2:
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x1A;
                gNetReadyFlag[0] = 0;
                break;
            default:
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x2A;
                gNetReadyFlag[0] = 0;
                break;
            }
            break;
        case 5:
            /* "Join?": yes stops the small movie and starts the settings session; no goes back to the menu. */
            switch (r) {
            case 1:
                stop_frontend_movie();
                gNetCommonStep[0] = 0;
                net_common_w.mode = 6;
                D_0068C5FE[0] = 3;
                gNetReadyFlag[0] = 0;
                Movie_Destroy();
                break;
            default:
                if (D_0068C600[0] == 0) {
                    gNetCommonStep[0] = 0;
                    net_common_w.mode = 4;
                    gNetReadyFlag[0] = 0;
                    gNetCommonCursor[0] = 0;
                } else {
                    gNetCommonCursor[0] = 1;
                    net_common_w.mode = 4;
                    gNetCommonStep[0] = 0;
                    gNetReadyFlag[0] = 0;
                }
                break;
            }
            break;
        case 6:
            /* The settings session: on to connecting, or back to the menu with the movie playing again. */
            if (r == 1) {
                set_active_font_render_flag(0);
                gNetCommonStep[0] = 0;
                net_common_w.mode = 7;
                gNetReadyFlag[0] = 1;
                D_0068C5FE[0] = 0;
            } else {
                set_active_font_render_flag(0);
                start_frontend_movie();
                gNetCommonStep[0] = 0;
                net_common_w.mode = 4;
                gNetReadyFlag[0] = 1;
                D_0068C5FE[0] = 0;
                request_stream_or_prior_transition(0, 0x3B, 0);
            }
            break;
        case 7:
            /* Connecting: on to the network start, or back to the menu. */
            if (r == 1) {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x1F;
                gNetReadyFlag[0] = 0;
            } else {
                start_frontend_movie();
                gNetCommonStep[0] = 0;
                net_common_w.mode = 4;
                gNetReadyFlag[0] = 1;
                request_stream_or_prior_transition(0, 0x3B, 0);
            }
            break;
        case 8:
            /* Erasing the login: back to the menu (cursor on line 3 when it was not erased). */
            if (r == 1) {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 4;
                gNetReadyFlag[0] = 0;
                if (D_0068C600[0] == 0) {
                    gNetCommonCursor[0] = 0;
                } else {
                    gNetCommonCursor[0] = 1;
                }
            } else {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 4;
                gNetCommonCursor[0] = 2;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 0x1A:
            /* The start-up flags: 1 goes to "join?", else mode 0x10. */
            if (r == 1) {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 5;
                gNetReadyFlag[0] = 0;
            } else {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x10;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 0x1F:
            /* The network start: stop the movie and run the DNAS check. */
            stop_frontend_movie();
            gNetCommonStep[0] = 0;
            net_common_w.mode = 0x21;
            gNetReadyFlag[0] = 1;
            break;
        case 0x21:
            /* The DNAS check: on to the portal page, or disconnect (0x28). */
            if (r == 1) {
                gNetReadyFlag[0] = 1;
                net_common_w.mode = 0x23;
                gNetCommonStep[0] = 0;
            } else {
                gNetReadyFlag[0] = 1;
                net_common_w.mode = 0x28;
                gNetCommonStep[0] = 0;
            }
            break;
        case 0x23:
            /* The portal page: on to the lobby, or disconnect. */
            if (r == 1) {
                gNetReadyFlag[0] = 1;
                net_common_w.mode = 0x25;
                gNetCommonStep[0] = 0;
            } else {
                gNetReadyFlag[0] = 1;
                net_common_w.mode = 0x28;
                gNetCommonStep[0] = 0;
            }
            break;
        case 0x25:
            /* The lobby: when it ends for a game, stop the three sound streams; else disconnect. */
            if (r == 1) {
                stop_three_stream_channels();
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x27;
            } else {
                gNetCommonStep[0] = 0;
                net_common_w.mode = 0x28;
            }
            break;
        case 0x27:
            /* Done: tell the caller. */
            ret = 1;
            break;
        case 0x28:
            /* Disconnected: leave next frame. */
            gNetCommonStep[0] = 0;
            net_common_w.mode = 0x2A;
            return 0;
        case 0x29:
            gNetCommonStep[0] = 0;
            net_common_w.mode = 0x2A;
            return 0;
        case 0x2A:
        case 0x2B:
            return -1;
        /* the modes whose task is func_00596D80: nothing to do */
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x20:
        case 0x22:
        case 0x24:
        case 0x26:
            break;
        }
    }
    /* Move and draw the screens' sprites unless the mode has stopped them (bits 1 and 2 of D_0068C5FE). */
    if ((D_0068C5FE[0] & 1) == 0) {
        Net_work_move(0);
    }
    if ((D_0068C5FE[0] & 2) == 0) {
        Net_trans_set(0);
    }
    return ret;
}

/* Brings the network up: shows the "connecting" window with its progress bar, then tries until the connection is up or
   has failed. Returns 1 when up, -1 after the failure message, 0 while it works.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 connect_to_network(void) {
    s32 result = 0;
    s32 state;

    switch (gNetCommonStep[0]) {
    case 0:
        /* Step 0: start connecting and show the window. */
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        Ncm_spr_PRG_BAR_set();
        Ncm_spr_set_diarog_b();
        gNetCommonTimer[0] = 0;
        gNetCommonStep[0]++;
        break;
    case 1:
        /* Step 1: try each frame (holding button 0x8000 counts D_0031F866 up); 2 is up, 4 failed. */
        if (*(u32 *)gMenuPadHeld & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        state = InetConnectAll();
        gNetCommonTimer[0] = D_0031F86D[0];
        switch (state) {
        case 2:
            gNetCommonStep[0]++;
            break;
        case 4:
            gNetCommonSub[0] = 0;
            gNetCommonStep[0] = 3;
            break;
        }
        result = 0;
        break;
    case 2:
        /* Step 2: up: close the window. */
        Ncm_spr_kill_all();
        result = 1;
        break;
    case 3:
        /* Step 3: failed: show the error until the player closes it. */
        if (ConnError_Show() != 0) {
            gNetCommonStep[0]++;
        }
        break;
    case 4:
        /* Step 4: close the window and say it failed. */
        Ncm_spr_kill_all();
        result = -1;
        break;
    }
    return result;
}

/* Sets the network screens' start-up flags from the saved byte at 0xC7E of the settings file (CNFile) and returns it. 2
   is a second state, not yet known, that clears two of the flags and sets a third. Returning 1 sends the front end on
   to "join?".
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in cnf_work_f2.c, on its own byte.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 set_network_start_flags(void) {
    NetSaveFlag *p = (NetSaveFlag *)CNFile;

    if (((NetSaveFlag *)CNFile)->unkC7E == 2) {
        D_0068C5FC[0] = 0;
        D_0023C0B0 = 0;
        D_0068C602[0] = 1;
    } else {
        D_0068C5FC[0] = 1;
        D_0023C0B0 = 1;
    }
    D_0068C600[0] = 1;
    return p->unkC7E;
}

/* Opens the portal's top page in the built-in web browser and runs the browser until the player leaves it. Returns 1
   when they left from a page (the account is kept), 2 when they left from the top page, -1 when it failed, 0 while it
   runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 open_portal_page(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        /* Step 0: wait 10 frames, */
        gNetCommonStep[0]++;
        gNetCommonTimer[0] = 0xA;
    case 1:
        /* step 1: then end the fade. */
        if (--gNetCommonTimer[0] == 0) {
            Net_fade_kill();
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        /* Step 2: start the browser on the portal's address. */
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, D_005F80B0);
        gBrowserKeepAccount = 0;
        gBrowserTopMode = 0;
        Browser_Start(0);
        gNetCommonStep[0]++;
        break;
    case 3:
        /* Step 3: run the browser until it ends. */
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            if (gBrowserState->page == 0) {
                gBrowserKeepAccount = 0;
                close_browser_and_restore_font();
                result = 2;
            } else {
                gBrowserKeepAccount = 1;
                close_browser_and_restore_font();
                result = 1;
            }
            break;
        case -1:
            gBrowserKeepAccount = 0;
            close_browser_and_restore_font();
            result = -1;
            break;
        }
        break;
    }
    return result;
}

/* Goes on to the lobby: waits the frames its caller set (gNetCommonSub), releases the network screens' pictures and
   starts the lobby, then runs the lobby a frame each call and returns what that returns.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 go_to_lobby(void) {
    s32 r = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        gNetCommonStep[0]++;
        empty_adjacent_archive_startup_hook();
        break;
    case 1:
        if (--gNetCommonSub[0] == 0) {
            clr_set_work();
            gNetCommonStep[0]++;
            FrontEnd_Reset();
        }
        break;
    case 2:
        r = Lobby_RunFrame();
        break;
    }
    return r;
}

/* Answers 1 (the task of mode 0x27: done).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_00598800(void) {
    return 1;
}

/* Leaves the network screens and disconnects: fades out (20 frames), stops the small movie (10 frames more), then
   disconnects. Returns 1 once the disconnection has finished, else 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 disconnect_from_network(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        AreaFade_Start(7);
        gNetCountdown[0] = 0x14;
        gNetCommonStep[0]++;
        break;
    case 1:
        if (--gNetCountdown[0] == 0) {
            stop_frontend_movie();
            gNetCountdown[0] = 0xA;
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        if (--gNetCountdown[0] == 0) {
            Fade_ResetAll();
            Net_work_init_all();
            InetDisconnect_ClearState();
            gNetCommonStep[0]++;
        }
        break;
    case 3:
        /* Step 3: wait until the line is closed. */
        if (InetDisconnect_Poll() == 1) {
            gNetCommonStep[0]++;
        }
        break;
    case 4:
        result = 1;
        break;
    }
    return result;
}

/* Leaves the network screens without disconnecting: fades out (20 frames), stops the small movie and ends the fade 10
   frames later. Returns 1 once done, else 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 leave_net_menus(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        AreaFade_Start(7);
        gNetCountdown[0] = 0x14;
        gNetCommonStep[0]++;
        break;
    case 1:
        if (--gNetCountdown[0] == 0) {
            stop_frontend_movie();
            gNetCountdown[0] = 0xA;
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        if (--gNetCountdown[0] == 0) {
            Fade_ResetAll();
            result = 1;
        }
        break;
    }
    return result;
}

/* Sets the memory card code up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void init_card_work(void) {
    McActInit(1);
}

/* Starts saving data to the memory card in slot 1 as a new save.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_card_save(int data) {
    McActSave0Set(0, data, 0);
}

/* Runs the memory card job for a frame and returns its result (-1 while it runs).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 run_card_job(void) {
    McActMain();
    return McActResult();
}

/* Starts loading the save from the memory card in slot 1 into data.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void start_card_load(s32 data) {
    McActLoadSet(0, data);
}

/* Copies the network settings file to dst, puts its option bytes right (check_sum_set_cn_file) and starts saving it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void save_net_settings(void *dst) {
    memcpy(dst, CNFile, 0x1BEC);
    check_sum_set_cn_file(dst);
    McActSaveSet(0, dst);
}

/* Starts checking the memory card.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_card_check(void) {
    McActCheckSet();
}

/* Runs the memory card job for a frame and returns the check's result for slot 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 step_card_check(void) {
    McActMain();
    return McActConChk(0);
}

/* Starts formatting the memory card in slot 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void start_card_format(void) {
    McActFormatSet(0);
}

/* Works out how much room on the memory card the save needs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void measure_save_size(void) {
    compute_card_clusters_needed();
}

/* Opens the lobby's archive, lobby.afs (one file on the disc holding many).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void open_lobby_afs(void) {
    load_nested_archive_partition(D_005F80E0, D_0035C580, 2, 1);
}

/* The network front end's task: its set-up on the first frame, then one frame of the screens each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_front_end_task(Task *t) {
    switch (t->step) {
    case 0:
        init_front_end_task(t);
        break;
    case 1:
        run_front_end_frame(t);
        break;
    }
}

/* Sets the network front end up: fonts, pictures, the network module (once), the lobby archive, the USB keyboard, the
   dictionary for typing, the browser's work area, and empty account list and settings file.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_front_end_task(Task *t) {
    set_session_byte_3243CD();
    t->step++;
    set_callback_slot_cleanup(4, Lobby_ClearFrameCallbacks);
    load_font_and_start_text_list(7);
    begin_immediate_text_list();
    load_named_assets_pair();
    if (D_0023C270 == 0) {
        configure_network_backend();
        D_0023C270 = 1;
    }
    open_lobby_afs();
    Lobby_InitKeyboard();
    LobbyRecord_Clear();
    load_lobby_dictionary_into_workspace();
    memset(gAccountList, 0, 0xA28);
    memset(CNFile, 0, 0x1BEC);
    Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
    D_00306659[0] = 1;
}

/* Runs a frame of the network front end: reads the USB keyboard and runs the screens. After 108,000 frames (half an
   hour) the small movie behind them is stopped and started again 10 frames later.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_front_end_frame(void *a) {
    if (gFrontMovieOn == 1) {
        gFrontMovieFrames++;
        if (gFrontMovieFrames == 108000) {
            pause_frontend_movie();
        }
        if (gFrontMovieFrames == 108000 + 10) {
            restart_frontend_movie();
        }
    }
    kbdExecServer_flag_clear();
    kbdExecServer();
    run_net_screens(a);
}

/* The task for coming back to the network front end after a game: its set-up, then the lobby's frames.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void dispatch_net_frontend_reentry(Task *t) {
    switch (t->step) {
    case 0:
        init_net_frontend_reentry(t);
        break;
    case 1:
        Lobby_RunTaskFrame(t);
        break;
    }
}

/* Sets up coming back to the lobby after a game: loads the fonts and the lobby archive, leaves the game's session,
   closes its connection, then starts the lobby.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_net_frontend_reentry(Task *t) {
    s32 r;

    switch (t->sub) {
    case 0:
        /* Step 0: no scenario chosen and an empty account list (runs on into step 1). */
        t->sub++;
        gOptionsScenario[0] = 0xFFFF;
        memset(gAccountList, 0, 0xA28);
    case 1:
        /* Step 1: fonts, network module, lobby archive; leave the game's session. */
        set_callback_slot_cleanup(4, Lobby_ClearFrameCallbacks);
        load_font_and_start_text_list(7);
        if (D_0023C270 == 0) {
            configure_network_backend();
            D_0023C270 = 1;
        }
        open_lobby_afs();
        leave_online_session();
        t->sub++;
        break;
    case 2:
        /* Step 2: once the connection is closed, go to the lobby with the answer. */
        if ((r = close_lobby_socket()) != 0) {
            t->step++;
            t->sub = 0;
            D_0031F866[0] = 0x64;
            D_0031F868[0] = r;
            FrontEnd_Reset();
        }
        break;
    }
}

/* Loads the eight pictures of the network screens from one packed file: six into first and two into second, reusing any
   already loaded.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void load_net_pictures(s32 *first, s32 *second) {
    char path[256];
    s32 id;
    s32 i;
    u16 saved;
    s32 handle;
    s32 base;
    s32 packed;

    base = gOptionsWorkMemory[0];
    id = 0x4000;
    packed = base + 0x100000;
    saved = gOptionsScenario[0];
    gOptionsScenario[0] = 0xFFFF;
    /* Load and unpack the packed file; give up when it cannot be read. */
    strcpy(path, D_005F8110);
    if (gfx_decode_image_dispatch(path, base, 0x10001, 0) == 0) {
        gOptionsScenario[0] = saved;
        return;
    }
    lz_decompress_halfwords(base, packed);
    /* The first six pictures. */
    for (i = 0; i < 6; i++, packed += 0x10500, id++) {
        handle = rescache_lookup_current(id);
        if (handle != 0) {
            *first++ = handle;
        } else {
            rescache_alloc_load_variantA(id, packed);
            *first++ = rescache_lookup_current(id);
        }
    }
    /* The last two. */
    for (; i < 8; id++, i++, packed += 0x10500) {
        handle = rescache_lookup_current(id);
        if (handle != 0) {
            *second++ = handle;
        } else {
            rescache_alloc_load_variantA(id, packed);
            *second++ = rescache_lookup_current(id);
        }
    }
    load_single_resource();
}

/* clr_set_work: clr stands for clear.
   Releases the network screens' pictures.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void clr_set_work(void) {
    release_assets_by_key_range(0x4000, BY_GAME(8, 9));
    release_assets_by_key_range(0x4100, 1);
    flCompact();
}

#ifdef VERSION_F2
/* Starts the game from the lobby: copies the room's scenario and settings into gBootInfo, the record the game is
   started from, releases the lobby's pictures and switches to the game.
   Name: worked out from what it does.

   How the games differ: File 2's record is longer, and it applies the option flags itself.

   Games: File 2 only.
   Versions: Japanese. */
void start_game_from_lobby(void) {
    Fade_ResetAll();
    memset(&gBootInfo, 0, 0x36);
    D_002F88B6[0] = LobbyDialog_GetGrow();
    D_002F88B3[0] = func_34E4F0(LobbyDialog_GetGrow());
    D_002F88B8[0] = get_selected_room_field(0);
    D_002F88C0[0] = get_selected_room_field(1);
    D_002F88BC[0] = get_selected_room_field(2);
    D_002F88B2[0] = func_005BE100();
    apply_option_flags();
    use_one_try();
    clr_set_work();
    clear_frame_callbacks();
    D_003065C2[0] = 1;
    D_0023BB98 = 0;
    go_to_game();
}
#else
/* Starts the game from the lobby: copies the room's scenario and settings into gBootInfo, the record the game is
   started from, releases the lobby's pictures and switches to the game.
   Name: worked out from what it does.

   How the games differ: File 2's record is longer, and it applies the option flags itself.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void start_game_from_lobby(void) {
    BootInfo *p;

    Fade_ResetAll();
    p = &gBootInfo;
    memset(p, 0, 0x30);
    D_002F88B6[0] = LobbyDialog_GetGrow();
    D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
    D_002F88B8[0] = get_selected_room_field(0);
    D_002F88C0[0] = get_selected_room_field(1);
    D_002F88BC[0] = get_selected_room_field(2);
    D_002F88B2[0] = func_005BE100();
    if (func_005BE130() != 0) {
        p->flags |= 2;
    } else {
        p->flags &= ~2;
    }
    clr_set_work();
    clear_frame_callbacks();
    D_003065C2[0] = 1;
    D_0023BB98 = 0;
    go_to_game();
}
#endif

/* Starts the small movie behind the menus, unless it is on already.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void start_frontend_movie(void) {
    if (gFrontMovieOn == 0) {
        Movie_PlaySmallLoop();
        gFrontMovieOn = 1;
        gFrontMovieFrames = 1;
    }
}

/* Starts the small movie behind the menus again, with its frame count from 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void restart_frontend_movie(void) {
    Movie_PlaySmallLoop();
    gFrontMovieOn = 1;
    gFrontMovieFrames = 1;
}

/* Stops the small movie behind the menus, if it is on.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void stop_frontend_movie(void) {
    if (gFrontMovieOn != 0) {
        Movie_Destroy();
        gFrontMovieOn = 0;
        gFrontMovieFrames = 0;
    }
}

/* Stops the small movie but leaves it marked as on, so run_front_end_frame starts it again; with none on, it clears its
   frame count.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void pause_frontend_movie(void) {
    if (gFrontMovieOn == 0) {
        gFrontMovieFrames = 0;
        return;
    }
    Movie_Destroy();
}

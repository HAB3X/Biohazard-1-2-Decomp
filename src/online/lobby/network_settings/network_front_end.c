/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > network_front_end.c */
/* NETWK.BIN: the network front end's tasks: connecting to and disconnecting from the
   network, the portal page, going on to the lobby, saving the settings to the memory card, loading the screens'
   pictures, and the small movie that plays behind the menus. */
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

/* Always 1.
   File 1 JP/US only. */
s32 func_00596D80(void) {
    return 1;
}

/* One frame of the network menus: runs the task of the current mode (D_005E6AC0) and, when it has finished, picks
   the next mode from its result. Returns 1 when the menus are done, -1 when they were left, 0 otherwise.
   File 1 JP/US only. */
// src: MH1 ms_network_sub (mh1-xbox src/main/net/netwk_nm.c, MIT): the same task table, mode switch and ending
s32 ms_network_sub(void) {
    s32 ret = 0;
    s32 r;

    r = D_005E6AC0[net_common_w.mode]();
    if (r != 0) {
        switch (net_common_w.mode) {
        case 0:
            gNetReadyFlag[0] = 1;
            net_common_w.mode = 1;
            break;
        case 1:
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
            stop_frontend_movie();
            gNetCommonStep[0] = 0;
            net_common_w.mode = 0x21;
            gNetReadyFlag[0] = 1;
            break;
        case 0x21:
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
            ret = 1;
            break;
        case 0x28:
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
    if ((D_0068C5FE[0] & 1) == 0) {
        Net_work_move(0);
    }
    if ((D_0068C5FE[0] & 2) == 0) {
        Net_trans_set(0);
    }
    return ret;
}

/* Brings the network up: shows the connecting window, then connects until it is up or has failed.
   File 1 JP/US only. */
s32 connect_to_network(void) {
    s32 result = 0;
    s32 state;

    switch (gNetCommonStep[0]) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        Ncm_spr_PRG_BAR_set();
        Ncm_spr_set_diarog_b();
        gNetCommonTimer[0] = 0;
        gNetCommonStep[0]++;
        break;
    case 1:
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
        Ncm_spr_kill_all();
        result = 1;
        break;
    case 3:
        if (ConnError_Show() != 0) {
            gNetCommonStep[0]++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        result = -1;
        break;
    }
    return result;
}

/* Sets the network screens' start-up flags from the saved network byte, and returns it. 1 there means the network
   has been brought up (network_screens.c); 2 is a second state, not yet known, that clears two of the flags and sets
   a third. The settings screens then start in mode 1. File 2 has its own copy in cnf_work_f2.c,
   on its byte.
   File 1 JP/US only. */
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

/* Opens the portal's top page in the browser and runs the browser until it ends: 1 or 2 when it was left with or
   without a reason in page, -1 when it failed.
   File 1 JP/US only. */
s32 open_portal_page(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        gNetCommonStep[0]++;
        gNetCommonTimer[0] = 0xA;
    case 1:
        if (--gNetCommonTimer[0] == 0) {
            Net_fade_kill();
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, D_005F80B0);
        gBrowserKeepAccount = 0;
        gBrowserTopMode = 0;
        Browser_Start(0);
        gNetCommonStep[0]++;
        break;
    case 3:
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

/* Goes on to the lobby: after the wait its caller set, in frames, releases the network screens' pictures and starts
   the lobby, then runs the lobby's frame each call and returns what that returns.
   File 1 JP/US only. */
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

/* Always 1.
   File 1 JP/US only. */
s32 func_00598800(void) {
    return 1;
}

/* Leaves the menus (a fade, the small movie behind them stopped), then disconnects from the network; 1 once the
   disconnection has finished.
   File 1 JP/US only. */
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

/* Leaves the menus: starts fade 7, stops the small movie after 20 frames and ends the fade 10 frames later; 1 once
   done.
   File 1 JP/US only. */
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

/* Sets the memory card work up, with 1.
   File 1 JP/US + File 2 only. */
void init_card_work(void) {
    McActInit(1);
}

/* Starts saving `data` to the memory card in slot 1, as a new save (libmc's McActSave0Set).
   File 1 JP/US + File 2 only. */
void start_card_save(int data) {
    McActSave0Set(0, data, 0);
}

/* Runs the memory card job for a frame and returns its result (-1 while it runs).
   File 1 JP/US + File 2 only. */
s32 run_card_job(void) {
    McActMain();
    return McActResult();
}

/* Starts loading from the memory card in slot 1 into `data` (McActLoadSet).
   File 1 JP/US only. */
void start_card_load(s32 data) {
    McActLoadSet(0, data);
}

/* Copies the network settings to dst, puts their flags right and starts saving them.
   File 1 JP/US + File 2 only. */
void save_net_settings(void *dst) {
    memcpy(dst, CNFile, 0x1BEC);
    check_sum_set_cn_file(dst);
    McActSaveSet(0, dst);
}

/* Starts the check of the memory card.
   File 1 JP/US + File 2 only. */
void start_card_check(void) {
    McActCheckSet();
}

/* Runs one step of the memory card job and returns the card check's result for slot 1.
   File 1 JP/US + File 2 only. */
s32 step_card_check(void) {
    McActMain();
    return McActConChk(0);
}

/* Starts formatting the memory card in slot 1.
   File 1 JP/US only. */
void start_card_format(void) {
    McActFormatSet(0);
}

/* Works out how much room the save needs.
   File 1 JP/US only. */
void measure_save_size(void) {
    compute_card_clusters_needed();
}

/* Opens the archive lobby.afs.
   File 1 JP/US + File 2 only. */
void open_lobby_afs(void) {
    load_nested_archive_partition(D_005F80E0, D_0035C580, 2, 1);
}

/* The front end's task: its set-up, then its frames.
   File 1 JP/US only. */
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

/* The front end task's set-up: fonts, textures, network, sound archive, dictionary and the browser's work, with the
   network settings cleared.
   File 1 JP/US only. */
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

/* The front end task's frame: reads the USB keyboard and runs the network screens. The small movie behind them is
   paused after 108000 frames (half an hour) and started again ten frames later.
   File 1 JP/US only. */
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

/* The task for coming back to the front end: its set-up, then its frames.
   File 1 JP/US only. */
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

/* The set-up of coming back to the front end: loads what it needs, closes the connection, then starts the lobby.
   File 1 JP/US only. */
void init_net_frontend_reentry(Task *t) {
    s32 r;

    switch (t->sub) {
    case 0:
        t->sub++;
        gOptionsScenario[0] = 0xFFFF;
        memset(gAccountList, 0, 0xA28);
    case 1:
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

/* Loads the eight pictures of the network screens from one packed file, six into the first cache and two into the
   second, reusing any already cached.
   File 1 JP/US only. */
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
    strcpy(path, D_005F8110);
    if (gfx_decode_image_dispatch(path, base, 0x10001, 0) == 0) {
        gOptionsScenario[0] = saved;
        return;
    }
    lz_decompress_halfwords(base, packed);
    for (i = 0; i < 6; i++, packed += 0x10500, id++) {
        handle = rescache_lookup_current(id);
        if (handle != 0) {
            *first++ = handle;
        } else {
            rescache_alloc_load_variantA(id, packed);
            *first++ = rescache_lookup_current(id);
        }
    }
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

/* clr_set_work: clear set work.
   Releases the network screens' pictures.
   File 1 JP/US + File 2 only. */
void clr_set_work(void) {
    release_assets_by_key_range(0x4000, BY_GAME(8, 9));
    release_assets_by_key_range(0x4100, 1);
    flCompact();
}

/* Goes from the lobby back to the offline game's front end, keeping what the room's fields say
   for it. File 2's record is longer, and it applies the option flags itself. */
#ifdef VERSION_F2
/* Starts the game from the online lobby: copies the room's scenario and settings into the start-up cache the offline
   game reads, releases the lobby's pictures and effects, and switches to the game's task. File 2's record is longer,
   and it applies the option flags itself.
   File 2 only. */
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
/* Starts the game from the online lobby: copies the room's scenario and settings into the start-up cache the offline
   game reads, releases the lobby's pictures and effects, and switches to the game's task. File 2's record is longer,
   and it applies the option flags itself.
   File 1 JP/US only. */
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

/* Starts the small movie behind the menus, unless it is on.
   File 1 JP/US only. */
void start_frontend_movie(void) {
    if (gFrontMovieOn == 0) {
        Movie_PlaySmallLoop();
        gFrontMovieOn = 1;
        gFrontMovieFrames = 1;
    }
}

/* Starts the small movie behind the menus and its frame count.
   File 1 JP/US only. */
void restart_frontend_movie(void) {
    Movie_PlaySmallLoop();
    gFrontMovieOn = 1;
    gFrontMovieFrames = 1;
}

/* Stops the small movie, if it is on.
   File 1 JP/US only. */
void stop_frontend_movie(void) {
    if (gFrontMovieOn != 0) {
        Movie_Destroy();
        gFrontMovieOn = 0;
        gFrontMovieFrames = 0;
    }
}

/* Stops the small movie but leaves it marked as on, so that run_front_end_frame starts it again; with none on,
   clears its frame count.
   File 1 JP/US only. */
void pause_frontend_movie(void) {
    if (gFrontMovieOn == 0) {
        gFrontMovieFrames = 0;
        return;
    }
    Movie_Destroy();
}

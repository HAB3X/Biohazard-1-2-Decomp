/* FILE 2 ONLY | online > lobby > talking to the server > cnf_work_f2.c */
/* NETWK.BIN, File 2: the network front end, the screens between choosing Network Play and the lobby. In order: it reads
   the network settings from the memory card, shows the network menu, asks before joining, connects, passes the DNAS
   check (Sony's check that the disc is genuine), opens KDDI's start page in the web browser, then runs the lobby. Its
   work is net_common_w, reached through gNetCnfWork; work.mode is the screen (a "mode"), work.step the step inside it.
   Start at CnfWork_Start; the mode runner (NetFront_RunModes) runs one mode a frame and moves to the next. Modes: 0
   start, 1 first question, 2 read the card, 4 network menu, 5 join question, 6 the settings screens, 7 connect, 8 erase
   the login, 0x1A a settings choice, 0x1F network start, 0x21 DNAS, 0x23 start page, 0x25 lobby, 0x27 done, 0x28, 0x2A
   and 0x2B leave.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/render_state.h"
#include "netwk_cnfwork.h"
#include "actor_step.h"
#include "mcjob.h"
#include "online_connection_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "capcom/lobby_f.h"
#include "collection_f2.h"
#include "cri/string_2.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "web_pages.h"
#include "cnf_work_f2_externs.h"
#include "cnf_work_f2_decls.h"
#include "capcom/browser.h"

#define NET_CNF_FILE_SIZE 0x1BEC

void CnfWork_SetupCardJob(s32);
s32 CnfWork_RunCardJob(void);
void CnfWork_Draw(void);
s32 load_network_card_icon_asset(void *buf);
void CnfWork_DrawBackground(void);
s32 CnfWork_ShowConnectError(void);
void CnfWork_CopyOutSettings(void);
s32 CnfWork_TakeReadSettings(void);

/* Runs File 2's network front end. When the game runs it: each frame after the player picks Network Play. Step 0 sets
   up the network screens; step 1 runs the modes until they end; step 2 goes back to the title's front end.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CnfWork_Start(void) {
    gNetCnfWork = &net_common_w;
    switch (gNetCnfWork->screensStep) {
    case 0:
        start_net_screens();
        gNetCnfWork->screensStep++;
        break;
    case 1:
        if (NetFront_RunModes() != 0) {
            gNetCnfWork->screensStep++;
        }
        break;
    case 2:
        Net_ReturnToFrontEnd();
        break;
    }
}

/* Switches the front end to a new mode (screen), at its step 0. The mode runner (NetFront_RunModes) calls it each time
   one screen hands over to the next. Code note: it is static (private to this file), as the original's mode runner
   needs to come out the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void CnfWork_SetMode(u8 mode) {
    gNetCnfWork->mode = mode;
    gNetCnfWork->step = 0;
}

#pragma push
#pragma optimization_level 4
/* Draws the front end's background: two layers of one picture, each scrolling sideways at its own speed and starting
   over after 512 dots. Runs every frame while the background is on (CnfWork_Draw).
   Name: worked out from what it does.

   match: the #pragma line above builds it at a lower setting (optimization level 4), as the original's code needs.

   Games: File 2 only.
   Versions: Japanese. */
void CnfWork_DrawBackground(void) {
    s32 tex = gNetCnfWork->tex[0];

    /* Move each layer on, wrapping at 512. */
    if (tex != 0) {
        gNetCnfWork->scroll0 += D_00249198;
        if (gNetCnfWork->scroll0 >= 512.0f) {
            gNetCnfWork->scroll0 -= 512.0f;
        }
        gNetCnfWork->scroll1 += D_002491EC;
        if (gNetCnfWork->scroll1 >= 512.0f) {
            gNetCnfWork->scroll1 -= 512.0f;
        }
        /* Draw both layers with the picture: first set how it is drawn (no depth, no smoothing of the picture, the
           see-through parts left out, blended over what is behind), then draw each layer at its scroll place. */
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Prim_ScrollSprite((Sprite *)f2_D_005E5730, gNetCnfWork->scroll0);
        Prim_ScrollSprite((Sprite *)f2_D_005E5730, gNetCnfWork->scroll1);
    }
}
#pragma pop

/* The front end's drawing each frame: the scrolling background (while scrollBgOn is set) and the menu text, unless the
   front end has turned the menu's drawing off (a mark in its work, w->unkE bit 1, which the join question sets).
   CnfWork_AskFirstPage and the mode runner register it to run every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CnfWork_Draw(void) {
    if (F2_WEST(gNetCnfWork->scrollBgOn, *(s32 *)gNetCnfWork->unk158) != 0) {
        CnfWork_DrawBackground();
    }
    if (!(gNetCnfWork->unkE & 2)) {
        Net_trans_set(0);
    }
}

/* Runs the front end's current mode, one a frame, and picks the next mode from its answer. When the game runs it: each
   frame of the front end. Out: 1 once a leaving mode (0x28, 0x2A or 0x2B) has finished, else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 NetFront_RunModes(void) {
    switch (gNetCnfWork->mode) {
    case 0:
        /* 0 start, then the first question. Every mode up to the DNAS check also sets a mark (D_006AE378 = 1; it is
           0 on the start page and in the lobby). */
        if (NetFront_ModeStart() != 0) {
            CnfWork_SetMode(1);
            D_006AE378[0] = 1;
        }
        break;
    case 1:
        /* 1 first question: yes reads the card, else leave. */
        D_006AE378[0] = 1;
        switch (CnfWork_AskFirstPage()) {
        case 0:
            break;
        case 1:
            CnfWork_SetMode(2);
            break;
        default:
            CnfWork_SetMode(0x2B);
            break;
        }
        break;
    case 2:
        /* 2 read the card: done goes to the menu (cursor on its first or second entry), else leave. */
        D_006AE378[0] = 1;
        switch (CnfWork_ReadCard()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unkC = 1;
            gNetCnfWork->unk11 = 0;
            if (D_00360701[0] == 0) {
                gNetCnfWork->cursor = 0;
            } else {
                gNetCnfWork->cursor = 1;
            }
            CnfWork_SetMode(4);
            break;
        default:
            CnfWork_SetMode(0x2B);
            break;
        }
        break;
    case 3:
        /* 3: nothing. */
        goto quit;
    case 4:
        /* 4 network menu: 1 join, 2 a settings choice (0x1A), 3 erase the login (8), else leave (0x2A). */
        D_006AE378[0] = 1;
        switch (NetMenu_Run()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(5);
            break;
        case 2:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(0x1A);
            break;
        case 3:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(8);
            break;
        default:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(0x2A);
            break;
        }
        break;
    case 5:
        /* 5 join question: yes goes on to the settings screens, no back to the menu. */
        D_006AE378[0] = 1;
        switch (run_join_yes_no()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unkE = 3;
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(6);
            break;
        default:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(4);
            if (gNetCnfWork->unk10 == 0) {
                gNetCnfWork->cursor = 0;
            } else {
                gNetCnfWork->cursor = 1;
            }
            break;
        }
        break;
    case 6:
        /* 6 the settings screens: done connects, else back to the menu. */
        D_006AE378[0] = 1;
        switch (func_005CA3D0()) {
        case 0:
            break;
        case 1:
            set_active_font_render_flag(0);
            gNetCnfWork->unk11 = 1;
            gNetCnfWork->unkE = 0;
            CnfWork_SetMode(7);
            break;
        default:
            set_active_font_render_flag(0);
            gNetCnfWork->unk11 = 1;
            gNetCnfWork->unkE = 0;
            CnfWork_SetMode(4);
            break;
        }
        break;
    case 7:
        /* 7 connect: done starts the network, else back to the menu. */
        D_006AE378[0] = 1;
        switch (CnfWork_Connect()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(0x1F);
            break;
        default:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(4);
            break;
        }
        break;
    case 8:
        /* 8 erase the login: back to the menu (cursor on entry 2 when it was not done). */
        D_006AE378[0] = 1;
        switch (NetMenu_EraseLogin()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(4);
            if (gNetCnfWork->unk10 == 0) {
                gNetCnfWork->cursor = 0;
            } else {
                gNetCnfWork->cursor = 1;
            }
            break;
        default:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(4);
            gNetCnfWork->cursor = 2;
            break;
        }
        break;
    case 0x1A:
        /* 0x1A a settings choice: 1 goes to the join question. */
        D_006AE378[0] = 1;
        switch (func_005CA660()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(5);
            break;
        default:
            goto quit;
        }
        break;
    case 0x1F:
        /* 0x1F network start, then DNAS. */
        D_006AE378[0] = 1;
        if (run_network_start_steps() != 0) {
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x21);
        }
        break;
    case 0x21:
        /* 0x21 DNAS: passed opens the start page; failed leaves (unless debug switch 0xD, always off). */
        D_006AE378[0] = 1;
        switch (NetSetup_DnasF2()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x23);
            break;
        default:
            gNetCnfWork->unk11 = 1;
            if (disabled_feature_query_zero(0xD) != 0) {
                CnfWork_SetMode(0x23);
            } else {
                CnfWork_SetMode(0x28);
            }
            break;
        }
        break;
    case 0x23:
        /* 0x23 start page: done runs the lobby, else leave. */
        D_006AE378[0] = 0;
        switch (CnfWork_OpenStartPage()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x25);
            break;
        default:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x28);
            break;
        }
        break;
    case 0x25:
        /* 0x25 lobby: 1 ends (0x27), else leave. */
        D_006AE378[0] = 0;
        switch (CnfWork_RunLobby()) {
        case 0:
            break;
        case 1:
            unregister_render_callback(CnfWork_Draw);
            stop_three_stream_channels();
            CnfWork_SetMode(0x27);
            break;
        default:
            CnfWork_SetMode(0x28);
            break;
        }
        break;
    case 0x28:
        /* The leaving modes: done ends the front end. */
    case 0x2A:
    case 0x2B:
        if (NetFront_ModeLeave() != 0) {
            return 1;
        }
        break;
    }
    /* Move the screens' parts, unless the front end has stopped them (a mark in its work, w->unkE bit 0). */
    if (!(gNetCnfWork->unkE & 1)) {
        Net_work_move(0);
    }
    return 0;
/* Mode 3 and a failed mode 0x1A end here. */
quit:
    /* match: mode 3 and a failed mode 0x1A leave through their own return, after the main one */
    return 0;
}

/* Mode 0, the start: waits for the network screens to be ready, clears the front end's notes of the last run (its
   answers and states), puts in the default name (the Japanese text "Camille Bidan") when the name is empty, and starts
   the lobby music. Out: 1 when done, else 0. Runs every frame of mode 0 (NetFront_RunModes).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 NetFront_ModeStart(void) {
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        gNetCnfWork->unk11 = 1;
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCnfWork->step++;
        }
        break;
    case 2:
        gNetCnfWork->sub = 0;
        gNetCnfWork->unk3 = 0;
        gNetCnfWork->unk12 = 0;
        gNetCnfWork->unk28 = 0;
        gNetCnfWork->unk15 = 0;
        gNetCnfWork->unkC = 0;
        gNetCnfWork->unkC = 0;
#if defined(NETFRONT_REGIONAL)
        {
            /* a word the US and PAL discs keep after gNetCnfWork; what it holds is not known */
            extern s32 D_us_006E9458;

            D_us_006E9458 = 0;
        }
#endif
        if (gNetCnfWork->unk88[0] == 0) {
            memset(gNetCnfWork->unk88, 0, sizeof(gNetCnfWork->unk88));
            sprintf(gNetCnfWork->unk88, D_005FCFC0);
        }
        Net_work_init_all();
        Net_setBGcolor(0);
        Lobby_PlayMusic();
        return 1;
    }
    return 0;
}

/* Mode 1: fades in, shows the first question (ready-made message 0x37, the question before network play starts) and
   waits. After 10 frames (a third of a second) it puts up the save game picture. Out: 1 when the player says yes
   (after 15 frames, half a second), -1 when they cancel, else 0. Runs every frame of mode 1 (NetFront_RunModes).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_AskFirstPage(void) {
    s32 r = 0;

    switch (gNetCnfWork->step) {
    case 0:
        /* Step 0: fade in, put up the background, title and box; start the drawing. */
        AreaFade_Start(0xA);
        gNetCnfWork->step++;
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        gNetCnfWork->wait = 0xA;
        register_unique_render_callback_up(CnfWork_Draw);
        break;
    case 1:
        /* Step 1: after 10 frames, the save game picture. */
        if (--gNetCnfWork->wait == 0) {
            Ncm_spr_SVAE_GAME_set(0xA);
            gNetCnfWork->step++;
        }
        break;
    case 2:
        /* Step 2: the question: confirm or cancel. */
        Ncm_mssage_disp_req(0x37);
        Ncm_mssage_disp_req(1);
        Ncm_menu_disp_req(3);
        if (is_confirm_pressed() != 0) {
            gNetCnfWork->step = 3;
            gNetCnfWork->timer = 0xF;
            Ncm_spr_kill(0x10000, 3);
        } else if (is_cancel_pressed() != 0) {
            gNetCnfWork->step = 0xA;
            gNetCnfWork->timer = 1;
            Ncm_spr_kill(0x10000, 0xA);
        }
        break;
    case 3:
        /* Step 3: after 15 frames, yes (runs on into step 4). */
        Ncm_mssage_disp_req(0x37);
        if (--gNetCnfWork->timer != 0) {
            break;
        }
        gNetCnfWork->step++;
        /* fallthrough */
    case 4:
        r = 1;
        break;
    case 10:
        /* Cancelled. */
        r = -1;
        break;
    }
    return r;
}

/* Mode 2: after a wait counted down in the front end's sub step (in frames), reads and checks the network settings
   file on the memory card (CnfWork_SetupCardJob, then CnfWork_RunCardJob each frame until it stops). Shows "reading"
   (message 0x38) and the card job's message. Out: 1 when it worked (the card's state is 0, all well), -1 when the card
   job gave up, else 0. Runs every frame of mode 2 (NetFront_RunModes).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_ReadCard(void) {
    s32 r = 0;
    u8 *step;
    u8 *p;

    Ncm_mssage_disp_req(0x38);
    step = &gNetCnfWork->step;
    switch (*step) {
    case 0:
        /* Step 0: count down the wait. */
        if (gNetCnfWork->timer == 0) {
            (*step)++;
            gNetCnfWork->sub = 0;
            gNetCnfWork->wait = 0xA;
        } else {
            gNetCnfWork->timer--;
        }
        break;
    case 1:
        /* Step 1: after 10 more frames, start the card job, then run it until it stops. */
        if (gNetCnfWork->wait > 0) {
            gNetCnfWork->wait--;
        } else {
            p = &gNetCnfWork->sub;
            switch (*p) {
            case 0:
                (*p)++;
                gNetCnfWork->cursor = 0;
                gNetCnfWork->unkA = 0;
                CnfWork_SetupCardJob(0);
                break;
            case 1:
                if (CnfWork_RunCardJob() == 0) {
                    r = -1;
                    if (gNetCnfWork->unk180 == 0) {
                        r = 1;
                    }
                    gNetCnfWork->step = 0;
                    gNetCnfWork->timer = 0xA;
                    Net_work_init_all();
                    Ncm_spr_kill_all();
                }
                break;
            }
        }
        break;
    }
    Ncm_mssage_disp_req(gNetCnfWork->cardMsg);
    return r;
}

/* Mode 6, after the player chose to join: runs the network settings screens (run_settings_screens), passing them the
   yes/no font choice kept in the front end's work. Out: 1 when the screens end with a setting chosen (their answer 1
   or 2; on 2 it also sets a mark in the work whose use is not known yet), -1 when cancelled, else 0. Runs every frame
   of mode 6 (NetFront_RunModes).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CA3D0(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        (*step)++;
        set_yn_font(gNetCnfWork->unk10);
        break;
    case 2:
        /* Step 2: run the screens; answer 2 runs on into 1. */
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            gNetCnfWork->unk28 = 1;
            /* fallthrough */
        case 1:
            gNetCnfWork->step = 3;
            break;
        case -1:
            gNetCnfWork->step = 4;
            break;
        }
        break;
    case 3:
        r = 1;
        break;
    case 4:
        r = -1;
        break;
    }
    return r;
}

/* Mode 7: connects to the network (the same steps as File 1's connect_to_network), with the connecting picture and
   progress bar. Out: 1 connected, -1 failed (after the error page), else 0.
   Runs every frame of mode 7 (NetFront_RunModes); the player sees the connection's progress bar.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_Connect(void) {
    s32 r = 0;
    s32 state;

    switch (gNetCnfWork->step) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        Ncm_spr_PRG_BAR_set();
        Ncm_spr_set_diarog_b();
        gNetCnfWork->timer = 0;
        gNetCnfWork->step++;
        break;
    case 1:
        /* Step 1: run the connection. While button 0x8000 is held a counter in the main program goes up by 2 each
           frame (else it is cleared); what reads it is not found yet. The progress bar's timer follows the
           connection's own count (a byte the network code keeps). */
        if (gMenuPadHeld[0] & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        /* The connection's state: 2 connected, 4 failed. */
        state = InetConnectAll();
        gNetCnfWork->timer = D_0031F86D[0];
        switch (state) {
        case 2:
            gNetCnfWork->step++;
            break;
        case 4:
            gNetCnfWork->step = 3;
            gNetCnfWork->sub = 0;
            break;
        }
        r = 0;
        break;
    case 2:
        Ncm_spr_kill_all();
        r = 1;
        break;
    case 3:
        /* Step 3: the error page. */
        if (CnfWork_ShowConnectError() != 0) {
            gNetCnfWork->step++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        r = -1;
        break;
    }
    return r;
}

/* Mode 0x1A: reads one of the sixteen choice bytes of the network settings file (byte 0xC81, which check_option_flags
   checks; what it chooses is not known) and sets two marks in the front end's work by it (2 sets one and clears the
   other; any other value sets the other). It always sets the yes/no font choice to 1. Out: the byte: 1 goes on to the
   join question; on 2 the runner changes nothing and stays in this mode. Runs every frame of mode 0x1A.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CA660(void) {
    u8 *file = CNFile;       /* match: the file's address is taken first */

    if ((s8)CNFile[F2_WEST(0xC81, 0xE10)] == 2) {
        gNetCnfWork->unk12 = 1;
        gNetCnfWork->unkC = 0;
        gNetCnfWork->unkC = 0;
    } else {
        gNetCnfWork->unkC = 1;
        gNetCnfWork->unkC = 1;
    }
    gNetCnfWork->unk10 = 1;
    return (s8)file[F2_WEST(0xC81, 0xE10)];
}

/* Mode 0x23: opens KDDI's start page (CRS-top.jsp) in the web browser and waits for
   the browser to finish. Out: 1 when the page set the browser's page result (the player went on from the page, and
   the lobby follows), 2 when it did not, -1 when the browser failed; the page is opened again on -100. The browser
   works in a block of the shared work memory set aside for it. Runs every frame of mode 0x23.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_OpenStartPage(void) {
    s32 r = 0;

    switch (gNetCnfWork->step) {
    case 0:
        /* Step 0: a 10-frame wait (runs on into step 1). */
        gNetCnfWork->step++;
        gNetCnfWork->timer = 10;
        /* fallthrough */
    case 1:
        if (--gNetCnfWork->timer == 0) {
            Net_fade_kill();
            gNetCnfWork->step++;
        }
        break;
    case 2:
        /* Step 2: start the browser on the start page. */
        Browser_SetWorkArea((u8 *)(gOptionsWorkMemory[0] + 0x2FF000));
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, f2_D_005FCFE0);
        gBrowserKeepAccount = 0;
        gBrowserTopMode = 0;
        Browser_Start(0);
        gNetCnfWork->step++;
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
                r = 2;
            } else {
                gBrowserKeepAccount = 1;
                close_browser_and_restore_font();
                r = 1;
            }
            break;
        case -1:
            gBrowserKeepAccount = 0;
            close_browser_and_restore_font();
            r = -1;
            break;
        case -100:
            gBrowserKeepAccount = 0;
            close_browser_and_restore_font();
            gNetCnfWork->step = 2;
            break;
        }
        break;
    }
    return r;
}

/* Mode 0x25: after a wait counted down in the front end's sub step (in frames; the mode before sets it), clears the
   settings work, sets up the lobby and runs it. Out: the lobby's answer each frame: 1 ends the front end, any other
   answer but 0 leaves it. Runs every frame of mode 0x25.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_RunLobby(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        break;
    case 1:
        if (--gNetCnfWork->sub == 0) {
            clr_set_work();
            gNetCnfWork->step++;
            FrontEnd_Setup();
        }
        break;
    case 2:
        r = Lobby_RunFrame();
        break;
    }
    return r;
}

/* Modes 0x28, 0x2A and 0x2B: leaves the front end. Fades the picture out (20 frames), then the music (10 frames), and
   stops the drawing. Mode 0x28 also hangs up the network connection and waits for it. Out: 1 when done.
   Runs every frame of the leaving modes (NetFront_RunModes).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 NetFront_ModeLeave(void) {
    switch (gNetCnfWork->step) {
    case 0:
        AreaFade_Start(7);
        gNetCnfWork->wait = 0x14;
        gNetCnfWork->step++;
        break;
    case 1:
        if (--gNetCnfWork->wait == 0) {
            unregister_render_callback(CnfWork_Draw);
            configure_stream_channel_level_ramp(0, 0, 8);
            gNetCnfWork->wait = 0xA;
            gNetCnfWork->step++;
        }
        break;
    case 2:
        if (--gNetCnfWork->wait == 0) {
            Fade_ResetAll();
            Net_work_init_all();
            if (gNetCnfWork->mode == 0x28) {
                InetDisconnect_ClearState();
                gNetCnfWork->step++;
            } else {
                return 1;
            }
        }
        break;
    case 3:
        if (InetDisconnect_Poll() == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The connection error page: after 20 frames (two thirds of a second), shows the error box with the message for the
   network library's error code (one message per code; which fault each code is, such as no cable, is in the message
   tables, not here). It closes after 600 frames (20 seconds), or on confirm after the first 120 (4 seconds). Out: 1
   when it has closed. Runs every frame after a failed connection (CnfWork_Connect).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_ShowConnectError(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->sub;

    switch (*step) {
    case 0:
        (*step)++;
        gNetCnfWork->timer = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--gNetCnfWork->timer <= 0) {
            gNetCnfWork->sub++;
            gNetCnfWork->timer = 0x258;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 2:
        /* Step 2: the message for the error code. */
        switch (gConnErrorKind[0]) {
        case -2:
            Ncm_err_mssage_disp_req(3);
            break;
        case -3:
            Ncm_err_mssage_disp_req(4);
            break;
        case -5:
            Ncm_err_mssage_disp_req(5);
            break;
        case -81:
            Ncm_err_mssage_disp_req(1);
            break;
        case -82:
            Ncm_err_mssage_disp_req(2);
            break;
        case -83:
            Ncm_err_mssage_disp_req(6);
            break;
        case -84:
            Ncm_err_mssage_disp_req(7);
            break;
        case -85:
            Ncm_err_mssage_disp_req(8);
            break;
        case -86:
            Ncm_err_mssage_disp_req(0xC);
            break;
        }
        /* Close after 600 frames, or on confirm after the first 120. */
        if (--gNetCnfWork->timer <= 0) {
            gNetCnfWork->sub++;
        } else if (gNetCnfWork->timer <= 0x1E0 && is_confirm_pressed() != 0) {
            gNetCnfWork->sub++;
        }
        break;
    case 3:
        /* Step 3: closed (runs on into step 4). */
        (*step)++;
        /* fallthrough */
    case 4:
        r = 1;
        break;
    }
    return r;
}

#pragma push
#pragma opt_common_subs off /* match: loads the buffer offsets first, reloads the work for each store */
/* Sets the front end up for a memory card job: clears the card job's state (its steps and answers), keeps the job's
   kind (only kind 0 is run by CnfWork_RunCardJob), and points three places to hold data (for the file to write, the
   file read, and the card's icon) into the shared work memory, 128 KB apart. Runs when mode 2 starts reading the card
   (CnfWork_ReadCard). Code note: the #pragma line above makes the code come out as the original's.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CnfWork_SetupCardJob(s32 x) {
    gNetCnfWork->unkD = 0;
    gNetCnfWork->unk79 = 0;
    gNetCnfWork->unk160 = 0;
    gNetCnfWork->cardStep = 0;
    gNetCnfWork->unk162 = 0;
    gNetCnfWork->unk163 = 0;
    gNetCnfWork->unk164 = 0;
    gNetCnfWork->unk168 = x;
    gNetCnfWork->unk170 = gOptionsWorkMemory[0] + 0x2FF000;
    gNetCnfWork->unk174 = gOptionsWorkMemory[0] + 0x31F000;
    gNetCnfWork->unk178 = (u8 *)(gOptionsWorkMemory[0] + 0x33F000);
    McActInit(1);
}
#pragma pop

/* Runs one frame of the memory card job: for kind 0, loads the card icon first, then runs the card steps and the
   memory card code's own frame (McActMain). Out: 1 while the job runs, 0 when it is over. Runs every frame of mode 2
   (CnfWork_ReadCard).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_RunCardJob(void) {
    s8 *step = (s8 *)&gNetCnfWork->unk160;

    switch (*step) {
    case 0:
        switch (gNetCnfWork->unk168) {
        case 0:
            *step = 1;
            break;
        case 1:
        default:
            return 0;
        }
        gNetCnfWork->unk17C = load_network_card_icon_asset(gNetCnfWork->unk178);
        break;
    case 1:
        if (CnfWork_RunCardSteps() == 0) {
            return 0;
        }
        break;
    case 2:
        return 0;
    }
    McActMain();
    return 1;
}

/* The memory card steps of the front end's card job, one step a frame (cardStep). It reads the network settings file
   from the card. When the card fails it shows why (cardMsg, a message number) and offers what can be done. The card's
   state is kept for the answer: 1 the card is fine, offer to read the file; 2 save a new file; 3 or 6 format the card;
   4 and 5 other errors; -1 gave up. Runs every frame of the card job (CnfWork_RunCardJob). Out: 1 while the steps
   run, 0 when they are over. Steps: 0 start the check (runs on into 1); 1 its answer; 5 the read's answer; 0xA the
   format's answer; 0xF the save's answer; 0x14 the question "do this?"; 0x1E the last question "give up?"; 0x5A and
   0x5B "done", then wait for a button; 0x63 give up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_RunCardSteps(void) {
    s8 *step = &gNetCnfWork->cardStep;
    s32 r;

    switch (*step) {
    case 0:
        /* Step 0: start checking the card (runs on into step 1). */
        (*step)++;
        gNetCnfWork->cardMsg = 2;
        McActSave0Set(gNetCnfWork->unk164, gNetCnfWork->unk170, 0);
        gNetCnfWork->cardWait = 0x3C;
    case 1:
        /* Step 1: the check's answer. */
        r = McActResult();
        switch (r) {
        case -0xFD:
            /* -0xFD: offer to save a new file. */
            gNetCnfWork->cardMsg = 5;
            gNetCnfWork->cardStep = 0x14;
            gNetCnfWork->unk180 = 2;
            McActCheckSet();
            goto ask;
        case -0xFE:
            /* -0xFE: offer to format the card (asked twice). */
            gNetCnfWork->cardMsg = 5;
            gNetCnfWork->cardStep = 0x14;
            gNetCnfWork->unk180 = 3;
            McActCheckSet();
            goto ask;
        case -0x100:
            /* -0x100 and -0xFB: the last question. */
            gNetCnfWork->cardMsg = 0x99;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = -1;
            goto ask;
        case -0xFB:
            gNetCnfWork->cardMsg = 0x92;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = -1;
            goto ask;
        case 0:
            /* 0, the card is fine: offer to read the file. */
            gNetCnfWork->cardMsg = 3;
            gNetCnfWork->cardStep = 0x14;
            gNetCnfWork->unk180 = 1;
            McActCheckSet();
            goto show_no;
        case -1:
            break;
        default:
            /* Any other answer: the card's state is the answer's last byte (its number below 256). */
            gNetCnfWork->unk180 = r & 0xFF;
            gNetCnfWork->cardStep = 0x63;
            switch (gNetCnfWork->unk180) {
            case 1:
                gNetCnfWork->cardMsg = 4;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 5;
                McActCheckSet();
                goto ask;
            case 2:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 3;
                McActCheckSet();
                goto ask;
            case 3:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 2;
                McActCheckSet();
                goto ask;
            case 4:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 4;
                McActCheckSet();
                goto ask;
            }
            break;
        }
        break;
    case 5:
        /* Step 5: the read's answer: settings taken (or the file was bad), or an error. */
        r = McActResult();
        switch (r) {
        case 0:
            if (CnfWork_TakeReadSettings() == 0) {
                McActNewClr();
                gNetCnfWork->cardMsg = 0x62;
                gNetCnfWork->cardStep = 0x5A;
                gNetCnfWork->unk180 = 0;
                gNetCnfWork->cardWait = 0x5A;
                break;
            }
            gNetCnfWork->cardMsg = 0x92;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = 0;
            goto ask;
        case -0x100:
            gNetCnfWork->cardMsg = 0x63;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = 0;
            goto ask;
        default:
            gNetCnfWork->cardMsg = 0x63;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            switch (gNetCnfWork->unk180) {
            case 1:
                gNetCnfWork->cardMsg = 4;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 5;
                McActCheckSet();
                break;
            case 2:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 3;
                McActCheckSet();
                break;
            case 3:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 2;
                McActCheckSet();
                break;
            case 4:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 4;
                McActCheckSet();
                break;
            }
            goto ask;
        case -1:
            break;
        }
        /* Note when this happened, as a count of TV picture refreshes (60 a second). */
        gNetCnfWork->cardTime = ps2_v_counter;
        break;
    case 0xA:
        /* Step 0xA: the format's answer; done saves a new file. */
        r = McActResult();
        switch (r) {
        case 0:
            CnfWork_CopyOutSettings();
            McActSaveSet(gNetCnfWork->unk164, gNetCnfWork->unk170);
            gNetCnfWork->cardMsg = 9;
            gNetCnfWork->cardStep = 0xF;
            gNetCnfWork->unk180 = 0;
            break;
        case -0x100:
            gNetCnfWork->cardMsg = 0x8C;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            goto ask;
        default:
            gNetCnfWork->cardMsg = 0x8C;
        card_error:
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            switch (gNetCnfWork->unk180) {
            case 1:
                gNetCnfWork->cardMsg = 4;
                break;
            case 2:
                gNetCnfWork->cardMsg = 0x91;
                break;
            case 3:
                gNetCnfWork->cardMsg = 5;
                break;
            case 4:
                gNetCnfWork->cardMsg = 0x67;
                break;
            }
            goto ask;
        case -1:
            break;
        }
        /* Note when this happened, as a count of TV picture refreshes (60 a second). */
        gNetCnfWork->cardTime = ps2_v_counter;
        break;
    case 0xF:
        /* Step 0xF: the save's answer. */
        r = McActResult();
        switch (r) {
        case 0:
            McActNewClr();
            gNetCnfWork->cardMsg = 0xA;
            gNetCnfWork->cardStep = 0x5A;
            gNetCnfWork->unk180 = 0;
            gNetCnfWork->cardWait = 0x5A;
            break;
        case -0x100:
            gNetCnfWork->cardMsg = 0x69;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            goto ask;
        case -0xFE:
            gNetCnfWork->cardMsg = 0x91;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            goto ask;
        default:
            gNetCnfWork->cardMsg = 0x69;
            goto card_error;
        case -1:
            break;
        }
        /* Note when this happened, as a count of TV picture refreshes (60 a second). */
        gNetCnfWork->cardTime = ps2_v_counter;
        break;
    case 0x14:
        /* Step 0x14: the question; with no card in port 0, say so. */
        Ncm_menu_disp_req(4);
        switch (gNetCnfWork->unk180) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            if (McActConChk(0) == 0) {
                gNetCnfWork->cardMsg = 4;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 5;
                goto ask;
            }
        }
        /* Yes: do what was offered; no: the last question. */
        switch (net_yesno_operation_move()) {
        case 0:
            break;
        case 1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            switch (gNetCnfWork->unk180) {
            case 1:
                start_card_job_two(gNetCnfWork->unk164, gNetCnfWork->unk174);
                gNetCnfWork->cardMsg = 0x61;
                gNetCnfWork->cardStep = 5;
                gNetCnfWork->unk180 = 0;
                break;
            case 2:
                CnfWork_CopyOutSettings();
                McActSaveSet(gNetCnfWork->unk164, gNetCnfWork->unk170);
                gNetCnfWork->cardMsg = 9;
                gNetCnfWork->cardStep = 0xF;
                gNetCnfWork->unk180 = 0;
                break;
            case 3:
                gNetCnfWork->cardMsg = 0x6A;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 6;
                goto ask;
            case 6:
                McActFormatSet(gNetCnfWork->unk164);
                gNetCnfWork->cardMsg = 0x6B;
                gNetCnfWork->cardStep = 0xA;
                gNetCnfWork->unk180 = 0;
                break;
            case 4:
                gNetCnfWork->cardMsg = 0x67;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 0;
                goto ask;
            }
            break;
        case -1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            gNetCnfWork->cardMsg = 0x98;
            gNetCnfWork->cardStep = 0x1E;
            goto ask;
        }
        break;
    case 0x1E:
        /* Step 0x1E: the last question; yes gives up, no starts again. */
        Ncm_menu_disp_req(4);
        switch (net_yesno_operation_move()) {
        case 0:
            break;
        case 1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            gNetCnfWork->cardMsg = 0;
            gNetCnfWork->unk180 = -1;
            return 0;
        case -1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            gNetCnfWork->cardStep = 0;
            gNetCnfWork->cardMsg = 0;
            gNetCnfWork->unk180 = 0;
            break;
        }
        break;
    case 0x5A:
        /* Step 0x5A: after 90 frames, "done" (message 7). */
        if (--gNetCnfWork->cardWait == 0) {
            gNetCnfWork->cardMsg = 7;
            gNetCnfWork->unk180 = 0;
            gNetCnfWork->cardStep++;
            gNetCnfWork->cardWait = 0x1E;
        }
        break;
    case 0x5B:
        /* Step 0x5B: after 30 frames, any button ends. */
        if (gNetCnfWork->cardWait == 0) {
            if (gMenuPad.pressed & 0xFFF0) {
                play_confirm_sound();
                return 0;
            }
        } else {
            gNetCnfWork->cardWait--;
        }
        break;
    case 0x63:
        gNetCnfWork->unk180 = -1;
        return 0;
    }
    return 1;

/* Put up the question box, cursor on yes (ask) or no (show_no). */
ask:
    gNetCnfWork->yesNo = 1;
    gNetCnfWork->wait = 4;
    Ncm_spr_D_MENU_set(0, 2);
    return 1;

show_no:
    gNetCnfWork->yesNo = 0;
    gNetCnfWork->wait = 4;
    Ncm_spr_D_MENU_set(0, 2);
    return 1;
}

/* Copies the network settings file into the place set aside for the file to write and sets its checksum (a number
   worked out from the file's bytes, so a damaged file can be noticed when it is read), ready to save. Runs when the
   card job saves a new file (CnfWork_RunCardSteps).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CnfWork_CopyOutSettings(void) {
    memcpy((void *)gNetCnfWork->unk170, CNFile, NET_CNF_FILE_SIZE);
    check_sum_set_cn_file((u8 *)gNetCnfWork->unk170);
}

/* Takes the network settings file just read from the memory card, when its sixteen choice bytes are valid
   (check_option_flags). Out: 0 taken; 1 not valid, and the settings in memory are left alone. Runs at the card
   steps' read answer (step 5 of CnfWork_RunCardSteps).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CnfWork_TakeReadSettings(void) {
    if (check_option_flags(gNetCnfWork->unk174) != 0) {
        return 1;
    }
    memcpy(CNFile, (void *)gNetCnfWork->unk174, NET_CNF_FILE_SIZE);
    return 0;
}

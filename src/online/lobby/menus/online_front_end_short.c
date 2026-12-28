/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > online_front_end_short.c */
/* NETWK.BIN (the online program): short parts of the online front end (the screens before and around the lobby):
   loading the lobby's font and keyboard dictionary, File 1's first screen and its lobby frame, the progress bar, and
   the download list's answer.

   File 1's lobby screens (gLobbyScreen, run by Lobby_RunFrame): 0 the first screen, 1 the front end's screens, 3
   connecting to the lobby server, 4 leaving to screen 5, 5 the lobby connection, 6 the account page, 7 the account
   screens, 8 disconnecting, 9 the account page's way out (func_005BC370).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "game_setup.h"
#include "prompt_wait_step.h"
#include "engine_text_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "netwk_f2_screens.h"
#include "online_front_end_short_decls.h"

#ifdef VERSION_F2
#endif
int load_missing_lobby_textures();

#ifdef VERSION_F1_US
void load_big_font(void);
#endif

/* Loads what the lobby needs: the font, the lobby's pictures and the dictionary the on-screen keyboard uses to turn
   kana into kanji (none when it cannot be loaded). Runs when the front end starts or starts again.
   Name: worked out from what it does.

   How the games differ: File 1 loads font file 7; File 2 loads the eighth font into its own memory block. The
   dictionary's place in the screen memory differs too (File 1 0x47640, File 2 0x32100).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Lobby_LoadFontAndDictionary(void) {
    s32 loaded;

#ifdef VERSION_F2
    load_eighth_font_into_own_block();
#elif defined(VERSION_F1_US)
    load_big_font();
#else
    load_font_and_start_text_list(7);
#endif
    set_active_font_render_flag(1);
    load_missing_lobby_textures(0, 0, 0);
    load_named_assets_pair();
    /* Load the dictionary; when it loaded, hand it to the keyboard, else tell the keyboard there is none. */
    loaded = load_lobby_dictionary_into_workspace();
    if (loaded != 0) {
        AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, F2_WEST(0x32100, 0x38000)), loaded);
        return;
    }
    AskRom_SetDictionary(0, 0);
}

void Lobby_GetTimeLimit(s8 *);

/* File 1's first front end screen, over two frames: a black background and font file 7, then the keyboard's dictionary.
   Then it goes on to screen 1 with a 2-minute silence timer (0xE10 frames at 30 a second) and the lobby's idle limit.
   Lobby_RunFrame runs it every frame on screen 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_FirstScreen(void) {
    s8 *w = gNetFront;
    s32 r;

    switch (gLobbyScreenStep[0]) {
    case 0:
        /* Step 0: black background, load font file 7 and use it. */
        set_background_colour(0);
#ifdef VERSION_F1_US    /* US File 1 calls a function of its main program that takes nothing (SLUS_207.65 0x1B4A60) */
        load_big_font();
#else
        load_font_and_start_text_list(7);
#endif
        set_active_font_render_flag(1);
        w[0x41B]++;
        break;
    case 1:
        /* Step 1: load the dictionary, go to screen 1, set the 2-minute timer and the idle limit. */
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            AskRom_SetDictionary(gScreenWorkMem[0] + 0x47640, r);
        } else {
            AskRom_SetDictionary(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + NFU(0x53C)) = 0xE10;
        Lobby_GetTimeLimit(w + NFU(0x540));
        gBrowserLeaving = 0;
        break;
    }
}

void FrontEnd_FirstScreen(void);
void FrontEnd_LeaveToScreen5(void);

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/lobby_frame_f2.c. */
/* File 1's lobby, one frame: reads the controller (and the keyboard) for the online screens, then runs the screen
   gLobbyScreen names (the list is at the top of this file). Answers what the lobby connection answers on screen 5, else
   0. Runs every frame while File 1 is online.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Lobby_RunFrame(void) {
    /* Copy the controller's pressed, held and repeating buttons for the online screens. */
    populate_lobby_keyboard_snapshot_adapter();
    D_0062E67A[0] = 0;
    gNetPadPressed[0] = gCtrl[0];
    gNetPad[0] = gCtrlCur[0];
    gNetPadRepeat[0] = gCtrlRepeat[0];
    switch (gLobbyScreen[0]) {
    case 6:
        AccountPage_Run();
        break;
    case 7:
        run_account_screens_frame();
        break;
    case 3:
        LobbyServer_ConnectStep();
        break;
    case 0:
        FrontEnd_FirstScreen();
        break;
    case 1:
        FrontEnd_RunFrameTask();
        break;
    case 4:
        FrontEnd_LeaveToScreen5();
        break;
    case 5:
        return LobbyConnect_RunStep();
    case 8:
        InetDisconnect_Run();
        break;
    case 9:
        func_005BC370();
        break;
    }
    return 0;
}

/* Frees the 3D models, the small jobs on screen (cursors, windows) and the list of jobs the game runs every frame,
   resets the connection's tries and goes to screen 5 (the lobby connection) from its first step. Runs on screen 4 of
   File 1's lobby.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_LeaveToScreen5(void) {
    release_models_and_motion_caches();
    clear_overlay_callback_pool();
    clear_frame_callbacks();
    LobbyConnect_ResetRetries();
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 5;
    D_008B90EC[0] = 0;
}

/* Marks that a request failed (gNetFrontVars.failState 1) while the front end is on its screen 5; on screen 6 (the
   lost-connection screen) it does nothing. Runs from the lobby login's steps.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void mark_mode_five_session_notice_state_one(void) {
    if ((gNetFront[0] != 6) && (gNetFront[0] == 5)) {
        gNetFrontVars.failState = 1;
    }
}

/* Moves the progress bar on by its step (100 split over the number of steps), stopping at 100 percent. Does nothing
   once the bar is past 200 (255 hides it). Runs as each room list answer comes in.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void progress_gauge_advance(void) {
    f32 newValue;

    if (gNetFrontVars.progress <= 200.0f) {
        newValue = gNetFrontVars.progress + gNetFrontVars.progressStep;
        gNetFrontVars.progress = newValue;
        if (!(newValue < 100.0f)) {
            gNetFrontVars.progress = 100.0f;
        }
    }
}

void *memset(void *, int, int);
int memcpy();           /* Code note: declared with no argument list, as the original's calls need */

/* Takes the server's answer to the download list: keeps each row (what can be downloaded), then clears 0x2100 bytes of
   the screen memory and copies the first file's data there (as many bytes as that file's own length, with no limit
   checked), and goes to the next step. The lobby's downloaded records are read from this copy later. On a failed answer
   (-1) it goes on without the list. Nothing happens on the lost-connection screen (6). Runs from File 1's login steps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Download_TakeList(NET_RES(res)) {
    NET_RES_TAKE(res)
    u8 count;
    ObDlRow *rows;
    s32 i;

    if (gNetFront[0] != 6) {
        /* The answer arrived: keep the rows and the first file's data. */
        if (res.val == 0) {
            cnLBS_Get_FileDownloadInfo(&count, &rows);
            for (i = 0; i < count; i++) {
                D_005FFEC0[i] = *rows;
                rows++;
            }
            memset((u8 *)(gScreenWorkMem[0] + 0x15540), 0, 0x2100);
            memcpy((u8 *)(gScreenWorkMem[0] + 0x15540), *(void **)&D_005FFEC0[0].f2, *(s32 *)&D_005FFEC0[0].f0);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else if (res.val == -1) {
            /* The request failed: go on without the list. */
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

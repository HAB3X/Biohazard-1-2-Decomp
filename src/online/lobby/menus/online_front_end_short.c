/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > online_front_end_short.c */
/* NETWK.BIN: short functions of the online front end. */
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

/* Loads what the lobby needs: the font, its textures and the dictionary for the soft keyboard (File 2 loads an image
   in place of the font).
   File 1 JP/US + File 2 only. */
void Lobby_LoadFontAndDictionary(void) {
    s32 loaded;

#ifdef VERSION_F2
    load_eighth_font_into_own_block();
#else
    load_font_and_start_text_list(7);
#endif
    set_active_font_render_flag(1);
    load_missing_lobby_textures(0, 0, 0);
    load_named_assets_pair();
    loaded = load_lobby_dictionary_into_workspace();
    if (loaded != 0) {
        AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, 0x32100), loaded);
        return;
    }
    AskRom_SetDictionary(0, 0);
}

void Lobby_GetTimeLimit(s8 *);

/* The front end's first screen: loads the font, then the dictionary for the soft keyboard, and goes on to screen 1
   with its countdown set.
   File 1 JP/US only. */
void FrontEnd_FirstScreen(void) {
    s8 *w = gNetFront;
    s32 r;

    switch (gLobbyScreenStep[0]) {
    case 0:
        set_background_colour(0);
        load_font_and_start_text_list(7);
        set_active_font_render_flag(1);
        w[0x41B]++;
        break;
    case 1:
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            AskRom_SetDictionary(gScreenWorkMem[0] + 0x47640, r);
        } else {
            AskRom_SetDictionary(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + 0x53C) = 0xE10;
        Lobby_GetTimeLimit(w + 0x540);
        gBrowserLeaving = 0;
        break;
    }
}

void FrontEnd_FirstScreen(void);
void FrontEnd_LeaveToScreen5(void);

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/lobby_frame_f2.c. */
/* The lobby's frame: takes the pad words, then runs the screen gLobbyScreen names (0 to 9). Only screen 5 passes its
   result on.
   File 1 JP/US only. */
s32 Lobby_RunFrame(void) {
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

/* Releases the scene and the widgets and goes to screen 5.
   File 1 JP/US only. */
void FrontEnd_LeaveToScreen5(void) {
    release_models_and_motion_caches();
    clear_overlay_callback_pool();
    clear_frame_callbacks();
    LobbyConnect_ResetRetries();
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 5;
    D_008B90EC[0] = 0;
}

/* Sets gNetFrontVars.failState while the front end is in screen 5 of its work.
   File 1 JP/US + File 2 only. */
void mark_mode_five_session_notice_state_one(void) {
    if ((gNetFront[0] != 6) && (gNetFront[0] == 5)) {
        gNetFrontVars.failState = 1;
    }
}

/* Moves the progress bar on by its step, up to 100.
   File 1 JP/US + File 2 only. */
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
int memcpy();           /* declared this way: the original loads the source before the length */

/* The download list's reply: keeps its rows and the file they describe.
   File 1 JP/US only. */
void Download_TakeList(NetResult res) {
    u8 count;
    ObDlRow *rows;
    s32 i;

    if (gNetFront[0] != 6) {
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
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > front_prefs.c */
/* NETWK.BIN: the personal data screen's steps as the preferences update runs them (PersonalData_Run in
   online_front_end_small.c is the same screen's other version); it ends by loading the lobby dictionary. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_personal.h"
#include "collection_f2.h"
#include "netwk_f2_screens.h"
#include "online_lobby_menus_decls.h"
#include "cri/string_2.h"
#include "access_ask_kana_kanji_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "front_prefs_decls.h"

#ifndef VERSION_F2
#endif
s32 memcmp(const void *, const void *, u32);
void cnLBS_RegistPersonalData();

/* Saves a copy of the personal data, runs its steps (LobbyPage_RunBrowserStep) and, if the data changed, sends it to
   the server; then shows message 0x14 for up to 300 frames and goes on to load the lobby dictionary.
   File 1 JP/US + File 2 only. */
void save_personal_data_and_load_dictionary(NetFrontWork *w) {
    s32 r;

    w->unk964 = 1;
    switch (w->step2) {
    case 0:
        w->step2++;
        fade_screen_out(0, 0xA);
        break;
    case 1:
        if (is_fade_idle() != 0) {
#ifdef VERSION_F2
            w->step2 = 3;
            D_0064A810 = gPersonalData;
#else
            w->step2++;
            D_0064A810 = gPersonalData;
            memset(gBrowserStartUrl, 0, 0x100);
            strcpy(gBrowserStartUrl, D_005F29D8);
            w->unk963 = 0;
#endif
        }
        break;
    case 2:
        switch (LobbyPage_RunBrowserStep(w)) {
        case 0:
            break;
        case 1:
        case -1:
            w->step2++;
            w->unk963 = 0;
            break;
        }
        break;
    case 3:
        if (memcmp(&D_0064A810, &gPersonalData, sizeof(NetPersonalData)) != 0) {
            start_request_timeout();
            w->step2++;
            cnLBS_RegistPersonalData(&gPersonalData, FrontEnd_OnAnswerSubStep8);
        } else {
            w->step2 = 8;
        }
        Movie_PlaySmallLoop();
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        w->step2++;
        w->countdown = 0;
        create_modal_for_tagged_text(0x14, w->serverMessage);
        fade_screen_in(0, 0xA);
        break;
    case 6:
        if (w->countdown++ >= 0x12C || (w->countdown >= 0x1E && input_pressed(0x30) != 0)) {
            w->step2++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 7:
        if (is_fade_idle() != 0) {
            w->step2++;
            clear_overlay_callback_pool();
        }
        break;
    case 8:
        w->step = 3;
        w->step2 = 1;
        w->step3 = 0;
        reset_typing_engine();
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, 0x32100), r);
        } else {
            AskRom_SetDictionary(0, 0);
        }
        break;
    }
}

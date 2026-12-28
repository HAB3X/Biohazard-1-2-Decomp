/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > front_prefs.c */
/* NETWK.BIN: the personal data step of the lobby's start-up, after login: File 1 shows the personal data page, both
   games send the player's details to the server if they changed, show the server's answer, and then load the lobby's
   kanji dictionary. PersonalData_Run in online_front_end_small.c is this screen's other version.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Runs the personal data step of the lobby's start-up every frame (step 9 of run_startup_step, after login). It keeps a
   copy of the player's details, in File 1 lets them edit them, sends them to the server only when they changed, shows
   the server's answer, and then loads the lobby's kanji dictionary and goes on to the next start-up step. Times are
   frames at 30 a second.
   Name: worked out from what it does.

   How the games differ: File 1 opens the personal data page in the web browser (afs://02/3, a page in the disc's
   archive) for the player to edit; File 2 skips the page and goes straight to the check.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void save_personal_data_and_load_dictionary(NetFrontWork *w) {
    s32 r;

    w->unk964 = 1;
    /* Step map (w->step2): 0 fade out; 1 keep a copy of the details; 2 the page (File 1); 3 changed? send them; 4 wait
       for the answer; 5 show it; 6 wait; 7 fade out; 8 load the dictionary. */
    switch (w->step2) {
    case 0:
        w->step2++;
        /* Step 0: fade the screen out. */
        fade_screen_out(0, 0xA);
        break;
    case 1:
        /* Step 1: once dark, keep a copy of the details (in D_0064A810, to see later whether they changed); File 1 sets
           up the page's address (the text at D_005F29D8) and clears the screen's byte at 0x963 (use not known yet). */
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
        /* Step 2 (File 1): run the page until the player leaves it (1) or it fails (-1). */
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
        /* Step 3: details changed: send them (the answer moves this on to step 5); unchanged: straight to step 8. */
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
        /* Step 4: wait for the server, or leave when it takes too long. */
        wait_request_or_leave();
        break;
    case 5:
        w->step2++;
        w->countdown = 0;
        /* Step 5: show the game's ready-made message 20 (0x14) with the server's text and fade in. */
        create_modal_for_tagged_text(0x14, w->serverMessage);
        fade_screen_in(0, 0xA);
        break;
    case 6:
        /* Step 6: after 300 frames (10 seconds), or the action button (0x20) or the 0x10 button after the first 30
           frames (1 second), fade out. */
        if (w->countdown++ >= 0x12C || (w->countdown >= 0x1E && input_pressed(0x30) != 0)) {
            w->step2++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 7:
        if (is_fade_idle() != 0) {
            w->step2++;
            /* Step 7: once dark, clear the screen's widgets. */
            clear_overlay_callback_pool();
        }
        break;
    case 8:
        /* Step 8: the next start-up step; load the lobby's kanji dictionary (none when the file is not there). */
        w->step = 3;
        w->step2 = 1;
        w->step3 = 0;
        reset_typing_engine();
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, F2_WEST(0x32100, 0x38000)), r);
        } else {
            AskRom_SetDictionary(0, 0);
        }
        break;
    }
}

/* A text this file uses.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#ifndef VERSION_F2
char D_005F29D8[] = "afs://02/3";
#endif

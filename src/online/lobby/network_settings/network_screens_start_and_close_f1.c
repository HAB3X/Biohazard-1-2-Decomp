/* FILE 1 JP/US ONLY | online > lobby > network settings > network_screens_start_and_close_f1.c */
/* NETWK.BIN, File 1: two modes of the network front end (the screens between choosing "network" on the title menu and
   the lobby; network_front_end.c lists the modes): mode 6 runs the network settings screens, mode 0 closes them.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "engine_starting_up_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "screens_start_and_close_f1_decls.h"


/* Mode 6 of File 1's network front end: runs the network settings screens (where the player picks or changes how the
   console connects), one step a frame. It runs after the player says yes to "join?" (ms_network_sub's mode 5).
   It sets the screens up, tells them how to start (set_yn_font: despite its name it picks no font, it passes on the
   start mode the network front end chose), then runs run_settings_screens until the player is done. Returns 1 once
   a setting was chosen, -1 when the player left without one (or an error closed the screens), 0 meanwhile.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetSettings_RunSession(void) {
    s32 result = 0;

    /* Step map (the network front end's shared step counter): 0 reset the screens; 1 the start mode; 2 the screens;
       3 done (1); 4 gave up (-1). */
    switch (gNetCommonStep[0]) {
    case 0:
        gNetCommonStep[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        gNetCommonStep[0]++;
        set_yn_font(D_0068C600[0]);
        break;
    case 2:
        /* Step 2: run the screens. Their answer: 1, the setting in use was kept; 2, a different setting was chosen,
           so mark the settings session open first. Either way, finish (step 3). -1: the player gave up (step 4). */
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            gNetcnfSessionOpen[0] = 1;
        case 1:
            gNetCommonStep[0] = 3;
            break;
        case -1:
            gNetCommonStep[0] = 4;
            break;
        }
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = -1;
        break;
    }
    return result;
}
#ifdef VERSION_F1_US
extern s8 gUsWrongVersionTries; /* 0x8A54C0: see FrontEnd_WaitTimers */
#endif

/* Mode 0 of File 1's network front end: closes the network settings screens, clears the front end's state, puts a
   default name in place when there is none, and starts the menus' small movie and their music (sound stream 59). It
   runs first when the player picks network play, and again whenever the front end comes back to mode 0. Returns 1
   once done, 0 meanwhile.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Netcnf_CloseScreens(void) {
    s32 result = 0;

    /* Step map (the network front end's shared step counter): 0 reset the screens and mark them ready; 1 close them;
       2 clear the front end's state and finish. The ready tests in steps 1 and 2 never wait: step 0 sets the ready
       mark, and Net_ReadyFlagGet's "not ready" answer (2) is not 0 either. Net_setBGcolor is empty in this game, so
       the background colour is not changed. */
    switch (gNetCommonStep[0]) {
    case 0:
        gNetCommonStep[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_setBGcolor(0);
        gNetReadyFlag[0] = 1;   /* the screens are ready */
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCommonFlags[0] = 0;
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        if (Net_ReadyFlagGet() != 0) {
            /* Clear the network work's step, sub-step and own step counter, the connection's state, the settings
               session mark, and three marks set_network_start_flags sets (the "start-up flags"). */
            gNetCommonStep[0] = 0;
            gNetCommonSub[0] = 0;
            D_0068C5F3[0] = 0;
            D_0068C602[0] = 0;
            gNetcnfSessionOpen[0] = 0;
            D_0068C605[0] = 0;
            D_0068C5FC[0] = 0;
            D_0023C0B0 = 0;
#ifdef VERSION_F1_US
            gUsWrongVersionTries = 0;
#endif
            /* No name yet: the default, the Japanese text "Kamille Bidan" (a Gundam character's name). */
            if (D_0068C678[0] == 0) {
                memset(D_0068C678, 0, 0x80);
                sprintf(D_0068C678, D_005F8090);
            }
            Net_work_init_all();
            Net_setBGcolor(0);
            result = 1;
            empty_network_screen_step();
            start_frontend_movie();
            request_stream_or_prior_transition(0, 0x3B, 0);
        }
        break;
    }
    return result;
}

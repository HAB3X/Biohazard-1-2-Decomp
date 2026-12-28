/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > changing_step.c */
/* NETWK.BIN: moves the web browser (the lobby's page viewer) to another step. The browser works in modes, and a step
   within each mode (BrowserState.mode and .step): mode 0 starts, 1 fetches and shows pages, 2 ends, 3 does nothing
   more. Each To_ function here picks one: fetch a page, show it, or end the browser. They are called by the steps
   themselves (page_steps.c has the step tables). BsRetValOnly is mode 3 of the normal browser (BMODE_DONE);
   Dialog_EmptyStep is step 2 of the dialog steps (dialogs/opening_and_running.c).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_lobby_screens.h"
#include "engine_files_and_disc_decls.h"
#include "online_lobby_network_settings_decls.h"



/* The browser's "nothing more" mode (BMODE_DONE): an empty step that runs every frame once the browser has finished.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void BsRetValOnly(void) {
}

/* The dialogs' "stopped" step (DLG_STEP_STOPPED): an empty step that runs every frame after the portal fails.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_EmptyStep(void) {
}

/* Sends the browser back to the start of its page steps (mode 1, step 0: ask for the page), with no page object in use
   and the page's timed reload stopped. The page steps call it to start a page again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_ResetToModeOne(void) {
    gBrowserSub->activeObj = 0;
    gBrowserWork->refreshTimer = 0;
    gBrowserState->mode = 1;
    gBrowserState->step = 0;
    gBrowserState->sub = 0;
}

/* Sends the browser to the step that fetches a page (mode 1, step 1), when the player follows a link, sends a form,
   goes back or reloads. The screen fades out (by a step of 16 each frame) unless the page is the account start page;
   on the first page (no page objects yet) there is no fade, and a browser started in its black-start mode (initMode
   set by Browser_Start) gets a black background.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void To_BodyMain_RcvSrc(void) {
    /* No history move; the load is "asked for" (PAGE_LOAD_REQUESTED, 1); no object in use and no timed reload. */
    gBrowserState->histDir = 0;
    gBrowserState->page = 1;
    gBrowserSub->activeObj = 0;
    gBrowserWork->refreshTimer = 0;
    gBrowserState->mode = 1;
    gBrowserState->step = 1;
    gBrowserState->sub = 0;
    /* Fade out, except on the account start page. */
    if (gBrowserWork->atMmbbUrl == 0) {
        gBrowserState->fade = -0x10;
    }
    /* The first page: no fade, and a black background when initMode asks for it. */
    if (gBrowserWork->pageObj[0] == 0) {
        gBrowserState->fade = 0;
        if (gBrowserState->initMode != 0) {
            gBrowserState->bgColor = 0xFF000000;
        }
    }
}

/* Sends the browser to the step that shows the page and takes the player's input (mode 1, step 5), once the page and
   its images are in (PAGE_LOAD_DONE), with no box over the page (BDLG_KIND_NONE).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void To_BodyMain_ActDsp(void) {
    gBrowserState->page = PAGE_LOAD_DONE;
    gBrowserWork->dlgBoxKind = 1;
    gBrowserState->mode = 1;
    gBrowserState->step = 5;
}

/* Sends the browser to its end steps (mode 2, step 0) when the player leaves it or a page fails. mode says why and is
   kept as the page state (0 for most callers). The background turns black (render state 0x14 is the background colour,
   0xFF000000 black) and the dialogs stop (DLG_STEP_STOPPED).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void To_QuitMain_Init(u8 mode) {
    gBrowserState->page = mode;
    gBrowserState->mode = 2;
    gBrowserState->step = 0;
    gBrowserSub->dlgStep = 2;
    BsSetRenderState(0x14, 0xFF000000);
}

/* An empty step in the network settings screens' step lists; it runs every frame while that screen waits.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void empty_network_screen_step(void) {
}
#ifdef VERSION_F1_US
void load_online_overlay(s32 which);
#endif

/* Leaves File 1's network screens for another part of the program (an overlay, a block of code loaded over the
   screens): mode 0 the web browser (overlay 5, NETHTTP), mode 1 the disc check (overlay 4, NETDNAS), mode 2 neither.
   The player sees the network screens close before the browser or the disc check appears. Called by the browser's
   start and the network set-up steps. It first makes a check (func_0058E1D0) that always gives back 0, so it acts at
   once. Gives back 1 once done (always, for that reason).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Net_LoadOverlay(s32 mode) {
    s32 done = 0;

    if (func_0058E1D0() == 0) {
        /* Each overlay first resets the network screens and their work and clears the shared flags. */
        switch (mode) {
        case 0:
            reset_net_screens(0);
            Net_work_init_all();
            gNetCommonFlags[0] = 0;
            load_overlay_5_and_record();
            break;
#ifdef VERSION_F1_US    /* US File 1 has one loader for the two other programs */
        case 1:
            load_online_overlay(0);
            break;
        case 2:
            load_online_overlay(1);
            break;
#else
        case 1:
            reset_net_screens(0);
            Net_work_init_all();
            gNetCommonFlags[0] = 0;
            load_netdnas_overlay();
            break;
        case 2:
            break;
#endif
        }
        done = 1;
    }
    return done;
}

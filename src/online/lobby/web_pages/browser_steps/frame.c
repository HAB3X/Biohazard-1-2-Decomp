/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > frame.c */
/* NETWK.BIN (the online program): one frame of the lobby's web browser (the screen that shows the server's web pages),
   and setting up the parts drawn around the page. Start at Browser_RunFrame: it reads the controller, runs the
   downloads, runs the step of the browser's current top mode and draws. The rest set up the parts around the page,
   count down the wait before a page reloads itself, and leave the browser.

   No function here is in a step table: Browser_RunFrame is the browser's one call each frame (it calls the top mode's
   function, see page_steps.c); Page_WaitPostThenLeave is page step 15 (see waiting_for_requests_to_end.c).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_lobby_screens.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "online_secure_web_decls.h"
#include "frame_decls.h"


extern void (*gBrowserTopModes[])(void);
s32 BsRequestCheck(void *);

void BsUrlSet(u8 *, char *);
extern void (*gBrowserEndSteps[])(void);

/* Closes the browser: frees the cached pictures, ends the web download, and loads the lobby's font (font file 7) again.
   Runs when the player leaves the web pages for the lobby.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void close_browser_and_restore_font(void) {
    ImgCache_Clear();
    HttpTaskCleanup();
    gOptionsFontLoaded[0] = 0;
    load_font_and_start_text_list(7);
}

/* When the player asks to leave the browser, once: stops the requests still under way and waits for them in a step
   chosen by how far the page has loaded (asked for: the fail step; pictures loading: the cancel step), or else quits at
   once. Runs every frame; gBrowserLeaving is 0 with no request, 1 just asked, 2 or 3 already leaving.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_StartLeaving(void) {
    switch (gBrowserLeaving) {
    case 0:
        break;
    case 1:
        /* Just asked: cancel by how far the page got, then note that the browser is leaving. */
        switch (gBrowserState->page) {
        case PAGE_LOAD_REQUESTED:
            To_ReqCancelWait(PAGE_STEP_FAIL);
            break;
        case PAGE_LOAD_IMAGES:
            To_ReqCancelWait(PAGE_STEP_CANCEL);
            break;
        default:
            To_QuitMain_Init(0);
            break;
        }
        gBrowserLeaving = 2;
        break;
    case 2:
    case 3:
        break;
    }
}

/* One frame of the browser: reads the controller, runs the downloads, checks the connection, runs the current top
   mode's step and draws. Answers the browser's result for the code that opened it. Runs every
   frame while the web pages are on screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Browser_RunFrame(void) {
    Browser_ReadPad();
    BrowserReq_UpdateAll();
    Browser_CheckConnection();
    gBrowserTopModes[gBrowserTopMode]();
    run_browser_draw_callbacks();
    return gBrowserResult;
}

/* Waits until the browser's request has been answered, then quits the browser and moves it to its end mode (2). Runs
   every frame as page step 15.
   Name: worked out from what it does.

   How the games differ: File 2 also clears its note that an answer is awaited (gBrowserAwaitingAnswer).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_WaitPostThenLeave(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        To_QuitMain_Init(0);
        gBrowserState->mode = 2;
        gBrowserState->step = 0;
    }
}

/* Counts down the browser's timers, one a frame: the page's style wait, the page's own reload delay (a web page can ask
   to load another address after a time; it counts only while no menu, text entry or window is open) and the time since
   the player last moved. Answers 1 when the reload delay ran out and the new address is loading, else 0. Runs every
   frame while a page is shown.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Browser_Timers(void) {
    u8 *wait = &gBrowserState->styleWait;
    s32 *refresh;
    s32 *redraw;

    if (*wait != 0) {
        (*wait)--;
    }
    refresh = &gBrowserWork->refreshTimer;
    /* The reload delay counts only while the menu is shut, text entry is closed (2) and the window is the plain one
       (1). */
    if (*refresh > 0) {
        if (gBrowserWork->dlgMenuState != 0) {
            return 0;
        }
        if (gBrowserWork->dlgInputState != 2) {
            return 0;
        }
        if (gBrowserWork->dlgBoxKind != 1) {
            return 0;
        }
        /* Time is up: load the new address, first stopping the page's pictures when they are still loading. */
        if (--*refresh == 0) {
            BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_RELOAD);
                return 1;
            }
            Browser_ResetToModeOne();
            return 1;
        }
    }
    /* The time since the last move; when it runs out, forget the kind of move. */
    redraw = &gBrowserWork->pressTimer;
    if (*redraw > 0) {
        (*redraw)--;
    } else {
        gBrowserSub->moveKind = 0;
    }
    return 0;
}

/* Loads the browser's pictures (sets 3 and 4) and sets up each part drawn around the page: the backing, the page, the
   two scroll bars, the status line, the menu, the text entry, the pointer and the window. Runs when the browser opens.
   Name: worked out from what it does.

   How the games differ: File 1 loads picture set 3 a second time.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_CreateFrame(void) {
    load_browser_static_graphics(3);
    load_browser_static_graphics(4);
#ifndef VERSION_F2
    load_browser_static_graphics(3);
#endif
    DlgBackImg_Create(1);
    DlgPage_Create(1);
    DlgVScroll_Create(1);
    DlgHScroll_Create(1);
    DlgStatus_Create(1);
    DlgMenu_Create(1);
    DlgInput_Create(1);
    DlgPointer_Create(1);
    DlgBox_Create(1);
}

/* BsQuitMain: Bs stands for lobby web browser.
   The browser's end mode, each frame (30 a second) while the browser closes: runs the current step of closing it, then
   keeps the background black (render state 0x14, the background colour, set to 0xFF000000: black). The browser's mode
   table runs it (mode 2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsQuitMain(void) {
    gBrowserEndSteps[gBrowserState->step]();
    BsSetRenderState(0x14, 0xFF000000);
}

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > page_steps.c */
/* NETWK.BIN: the steps of a page in the lobby's web browser (the game's own viewer for the online service's web pages,
   such as the news and the KDDI account pages): starting the browser, asking for a page, reading it and showing it.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_frame.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_as.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Which function runs when. Each table is in the game's data; the number is the index.
     top mode (gBrowserTopMode)           0 BsNormalMode (here); 1 and 2 belong to the page poster
                                          (talking_to_the_server/page_poster.c)
     mode (BrowserState.mode)             0 BsInitMain (here)             1 Browser_RunLobbyStep (here)
                                          2 BsQuitMain (assembly)         3 BsRetValOnly (changing_step.c)
     page step (BMODE_RUN)                0 Page_RequestStep (here)       1 Browser_WaitForPage (waiting_for_the_page.c)
                                          2 Page_ParseStep (here)         3 BsBody03_PrsSrc (waiting_for_the_page.c)
                                          4 lay_out_arrived_page (page_has_arrived.c)   5 run_shown_page (here)
                                          6 to 15: waiting_for_requests_to_end.c, in the order of its functions
                                          (File 2's step 9 is Browser_AddressAction, in browser_dialog_steps_f2.c)
     end step (BMODE_END)                 0 Browser_CloseAllDialogs (here, File 1); 1 to 3 in leaving.c
   BsNormalMode picks the mode's function; Browser_RunLobbyStep picks the page step's.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "engine_starting_up_decls.h"
#include "online_lobby_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "lobby_web_pages_reading_html_decls.h"
#include "open_source_newlib_decls.h"
#include "page_steps_decls.h"

extern void (*normal_browser_jmp_383[4])();     /* the modes' frames */
extern void (*gBrowserStartSteps[2])();            /* the start's steps */
#define gMmbbData ((MmbbData *)gBrowserAccount)
char *strcpy(char *, const char *);
extern void (*gBrowserLobbySteps[8])(void);

void To_ReqCancelWait(s32);

/* One frame of the lobby's web browser (the game's own viewer for the online service's web pages) in its normal mode:
   empties the list of things to draw, runs the current mode's frame (from the browser's mode table: start, run a page,
   close, done), then the step of the open boxes over the page (BsCsMain). Runs every frame while a page is open, as
   top mode 0 of the browser's top mode table.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F27A0
void BsNormalMode(void) {
    TransReset();
    normal_browser_jmp_383[gBrowserState->mode]();
    BsCsMain();
}

/* BsInitMain: Bs stands for lobby web browser.
   Runs the browser's start's current step (from the table gBrowserStartSteps). Runs every frame while the browser is
   starting (mode 0).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F2C70
void BsInitMain(void) {
    gBrowserStartSteps[gBrowserState->step]();
}

/* Gives back every object (a link, a picture, a form box) the last page made, up to the first empty place in the list,
   and empties those places. Page_New runs it before a new page loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_FreeObjs(void) {
    u16 i;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        s32 work = gBrowserWork->pageObj[i];

        if (work == 0) {
            break;
        }
        PageObj_Free((BrowserObj *)work);
        gBrowserWork->pageObj[i] = 0;
    }
}

/* A start step: clears the browser's result, copies the first page's address (gBrowserStartUrl), marks whether it is
   one of the KDDI account pages (KDDI is the Japanese telephone company that ran the online service; the account pages
   are the session or the next address, and the browser posts the login to those), empties the drawing command list
   and moves on to the start's next step. Reached through a step table, not called by name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_TakeStartUrl(void) {
    gBrowserResult = 0;
    strcpy(gBrowserWork->startUrl, gBrowserStartUrl);
    if (strcmp(gBrowserWork->startUrl, gMmbbData->sessionUrl) == 0
        || strcmp(gBrowserWork->startUrl, gMmbbData->nextUrl) == 0) {
        gBrowserWork->atMmbbUrl = 1;
    } else {
        gBrowserWork->atMmbbUrl = 0;
    }
    gBrowserWork->cmdPtr = gBrowserWork->cmdBuf;
    gBrowserState->step++;
    gBrowserState->sub = 0;
}

/* A start step: sets up the page's frame (scroll bars and status line shown), asks for the first page, clears the six
   login boxes (17 bytes each) and fills in the default login id (10 letters at most) and password (8), blacks the
   screen, puts the browser in mode 1 (running a page) and loads the browser's font (font file 7). Reached through a
   step table, not called by name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_StartFirstPage(void) {
    /* The frame around the page, with its scroll bars and its title line. */
    Page_CreateFrame();
    gBrowserWork->dlgHScrollState = BDLG_SCROLL_SHOWN;
    gBrowserWork->dlgVScrollState = BDLG_SCROLL_SHOWN;
    gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
    SetNextURL(gBrowserWork->startUrl);
    gBrowserState->pageH = 0;
    gBrowserState->y = 0;
    gBrowserState->prevPageMode = 0;
    gBrowserState->pageMode = 0;
    reset_pointer_and_dialog();
    /* Empty the login boxes, then put in the default login id and password. */
    memset(gBrowserState->loginId, 0, 0x11);
    memset(gBrowserState->password, 0, 0x11);
    memset(gBrowserState->formLoginId, 0, 0x11);
    memset(gBrowserState->field2, 0, 0x11);
    memset(gBrowserState->loginIdSave, 0, 0x11);
    memset(gBrowserState->field3, 0, 0x11);
    gBrowserState->unk32 = 0;
    gBrowserState->menuReached = 0;
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    strncpy((char *)gBrowserState->loginId, gDefaultLoginId, 0x10);
#else
    strncpy((char *)gBrowserState->loginId, gDefaultLoginId, 0xA);
    strncpy((char *)gBrowserState->password, gDefaultPassword, 8);
#endif
    gBrowserState->page = PAGE_LOAD_NONE;
    gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
    /* Clear to black (render state 0x14, colour 0xFF000000), then start running pages. */
    BsSetRenderState(0x14, 0xFF000000);
    Browser_ResetToModeOne();
    load_font_file(7);
}

/* Mode 1 (running a page): runs the page's current step (from gBrowserLobbySteps), then the picture loader
   (Loading_Request). Runs every frame while a page is open.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00732D60
void Browser_RunLobbyStep(void) {
    gBrowserLobbySteps[gBrowserState->step]();
    Loading_Request();
}

/* Page step 0: asks for the page. For a KDDI account page, posts the login to it when the account is kept
   (gBrowserKeepAccount 1 or 2); with no kept account it sends nothing and still moves on. Any other page is asked for
   by its address. Then moves to the step that waits for the page (To_BodyMain_RcvSrc; after a login post it runs
   twice, which changes nothing).
   Runs for one frame when the lobby's browser opens a page (gBrowserLobbySteps lists the steps).
   Name: worked out from what it does.

   How the games differ: File 2 also marks that it is waiting for an answer (gBrowserAwaitingAnswer).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_RequestStep(void) {
    /* Queue this frame's drawing. */
    MoveAndTransSet();
    /* A KDDI account page: post the login when the account is kept. */
    if (gBrowserWork->atMmbbUrl != 0) {
        switch (gBrowserKeepAccount) {
        case 2:
        case 1:
            Browser_PostLogin();
            To_BodyMain_RcvSrc();
            break;
        }
    } else {
        /* Any other page: ask for it by its address. */
        BrowserReq_Page((char **)gBrowserWork->urlWork);
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 1;
#endif
    }
    To_BodyMain_RcvSrc();
}

/* Page step 2: reads the page that came (its HTML, the text that describes a web page) and marks whether its address is
   one of the disc's or the game's own index pages. Then moves on to the next step.
   Runs for one frame once the page has come.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_ParseStep(void) {
    MoveAndTransSet();
    /* Forget the last page's base address, then read the new page. */
    Url_ClearBase();
    BsParseInitialize();
    BsParseStart(gBrowserWork->pageData);
    /* The disc's or the game's own index page (File 2 has one more). */
    if (strcmp(BsRouteCurrent(), gUrlDiscIndex) == 0 || strcmp(BsRouteCurrent(), gUrlLocalIndex) == 0
        || strcmp(BsRouteCurrent(), gUrlLocalIndexHtml) == 0
#ifdef VERSION_F2
        || strcmp(BsRouteCurrent(), gUrlLocalIndexF2) == 0
#endif
        ) {
        gBrowserWork->fixedRoute = 1;
    } else {
        gBrowserWork->fixedRoute = 0;
    }
    gBrowserState->styled = 0;
    gBrowserState->page = PAGE_LOAD_PARSING;
    gBrowserState->step++;
}

/* Page step 5: runs a page that is on screen. While its pictures are still loading, the player can stop the load with
   Start, when the page's style allows it (CANCEL) and no box, menu or keyboard is open; when the picture check fails,
   the page is loaded again or shown as it is. Otherwise it queues the frame's drawing and counts the page's timers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_shown_page(void) {
    u8 *page = &gBrowserState->page;

    if (*page == PAGE_LOAD_IMAGES && gBrowserState->styleWait == 0) {
        /* Start pressed while the page may be cancelled and nothing else is open: stop loading pictures. */
        if ((gBrowserState->style & PAGE_STYLE_CANCEL) >> 5 && (gBrowserWork->padPressed & BROWSER_PAD_START)
            && gBrowserState->plain == 0 && gBrowserWork->dlgBoxKind == BDLG_KIND_NONE
            && gBrowserWork->dlgInputState == BDLG_INPUT_IDLE) {
            *page = PAGE_LOAD_IMAGES_STOPPED;
            To_ReqCancelWait(PAGE_STEP_RESHOW);
            return;
        }
        /* A picture failed: load the page again, or show it as it is. */
        if ((s8)CheckAllImages() == -1) {
            Page_ReloadOrShow();
            gBrowserState->fade = 0;
            return;
        }
    }
    /* Queue this frame's drawing and count the page's waits. */
    MoveAndTransSet();
    Browser_Timers();
}

/* End step 0, when the browser closes: marks every box around the page (background, page, status line, scroll bars,
   menu, keyboard, message box, pointer) to close and clears the count of objects freed by their own step, draws the
   frame's fade when the browser was not opened in its black-start mode (initMode 0), and moves to end step 1.
   Runs for one frame when the player closes the browser.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Browser_CloseAllDialogs(void) {
    gBrowserWork->freedObjs = 0;
    gBrowserWork->dlgBackImgState = BDLG_BACK_CLOSE;
    gBrowserWork->dlgPageState = BDLG_PAGE_CLOSE;
    gBrowserWork->dlgStatusState = BDLG_STATUS_CLOSE;
    gBrowserWork->dlgHScrollState = BDLG_SCROLL_CLOSE;
    gBrowserWork->dlgVScrollState = BDLG_SCROLL_CLOSE;
    gBrowserWork->dlgMenuState = BDLG_MENU_CLOSE;
    gBrowserWork->dlgInputState = BDLG_INPUT_CLOSE;
    gBrowserWork->dlgBoxKind = BDLG_KIND_CLOSE;
    gBrowserWork->dlgPointerState = BDLG_POINTER_CLOSE;
    if (gBrowserState->initMode == 0) {
        draw_page_frame_and_fade();
    }
    gBrowserState->step = 1;
}

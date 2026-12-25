/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > waiting_for_the_page.c */
/* NETWK.BIN: two of the lobby browser's steps while a page loads: waiting for the page to arrive (the loading box
   shows), then reading it. The browser runs one step each frame (gBrowserState->step; frames are 30 a second).

   Page steps 1 and 3 (BrowserState.step while BrowserState.mode is BMODE_RUN): 1 Browser_WaitForPage, 3
   BsBody03_PrsSrc. Both call MoveAndTransSet each frame to draw the browser. Browser_WaitForPage calls retry_page_load
   (loading_and_cache/asking_for_a_page.c).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "common.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "waiting_for_the_page_decls.h"

/* The page's <GAME-STYLE> has CANCEL: the page allows the player to cancel its load. */
#define PAGE_ALLOWS_CANCEL ((gBrowserState->style & PAGE_STYLE_CANCEL) >> 5)

/* The pad bits of NetBrowserWork.padPressed that these steps test. */
#define LOAD_PAD_CANCEL 0x8000      /* seen: cancels a load (a button pressed) */
#define LOAD_PAD_STOP 0x10

u16 *run_html_parser_slice(s32);
int memcmp(const void *, const void *, u32);

/* Page step 1: runs every frame while the player waits for a page; the loading box shows. It asks CheckHTMLSource what
   has arrived and acts on the answer:
     -2  the request failed: the network error dialog opens and the browser moves on a step.
     -1  the page could not be had: on the game's own first page the browser closes; a sign-in or account page tries
         again (retry_page_load); any other page reloads the current route.
      0  still coming: when the page allows it, a cancel button stops the load.
      1  the page's text is in: on to the next step, marked as being read.
      2  nothing yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_WaitForPage(void) {
    u16 flags;
    BrowserState *state;

    /* While the browser's start-up fade runs, only draw. */
    if ((s8)gBrowserState->initMode != 0 && (s8)gBrowserState->fade < 0) {
        MoveAndTransSet();
        return;
    }
    gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
    MoveAndTransSet();
    switch ((s8)CheckHTMLSource()) {
    case -2:
        /* The request failed: show the network error dialog. */
        gBrowserWork->endReason = 2;
        To_NetErrorDialog(0);
        gBrowserSub->dlgCursor = 1;
        gBrowserState->step++;
        break;
    case -1:
        /* No page: the browser's own first page closes the browser. */
        if (gBrowserWork->firstPage != 0
            && memcmp(gBrowserState->url, gOwnPagePrefix, strlen(gOwnPagePrefix)) == 0) {
            To_QuitMain_Init(0);
            break;
        }
        /* Sign-in and account pages ask again; menus and portals reload the route below. */
        switch (gBrowserState->pageMode) {
        case CSV_KIND_MENU:
        case CSV_KIND_PORTAL:
            break;
        case CSV_KIND_SESSION:
        case CSV_KIND_ACCOUNT:
            retry_page_load();
            return;
        }
        SetNextURL(BsRouteCurrent());
        To_BodyMain_ActDsp();
        break;
    case 0:
        /* Still coming: a cancel press stops it, when the page's style allows cancel. */
        state = gBrowserState;
        if ((state->style & PAGE_STYLE_CANCEL) >> 5) {
            flags = gBrowserWork->padPressed;
            if (((flags & LOAD_PAD_CANCEL) || (flags & LOAD_PAD_STOP)) && gBrowserWork->firstPage == 0
                && state->plain == 0) {
                state->page = PAGE_LOAD_STOPPED;
                To_ReqCancelWait(6);
            }
        }
        break;
    case 1:
        /* Arrived: go on to reading it. */
        gBrowserState->step++;
        gBrowserState->page = PAGE_LOAD_PARSING;
        break;
    case 2:
        break;
    default:    /* match: a return, not a break: the original's compare chain keeps its delay slots empty */
        return;
    }
}

/* Page step 3: runs every frame while the page that arrived is read (parsed: its HTML text turned into the boxes and
   words to draw). It runs one slice of the HTML reader (run_html_parser_slice) and acts on its answer:
     0  still reading (the big loading box); a cancel press, when the page allows it, stops the reading and sends the
        browser to step 6 of mode 1.
     1  still reading (the small loading mark).
     2  done: a sign-in or account page that follows one of its own kind is asked for again (retry_page_load); any
        other goes on to the next step.
     3  the reading failed; goes on to the next step all the same.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsBody03_PrsSrc(void) {
    u16 *reply;
    s32 kind;

    MoveAndTransSet();
    /* Read one slice of the page; no answer yet: wait for the next frame. */
    reply = run_html_parser_slice(0);
    if (reply == NULL) {
        return;
    }
    switch (*reply) {
    case 0:
        gBrowserState->page = PAGE_LOAD_PARSING;
        gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
        if (gBrowserState->styled != 0 && PAGE_ALLOWS_CANCEL
            && (gBrowserWork->padPressed & LOAD_PAD_CANCEL) && gBrowserWork->firstPage == 0
            && gBrowserState->plain == 0) {
            gBrowserState->page = PAGE_LOAD_PARSE_STOPPED;
            BsParseCancel();
            gBrowserState->mode = 1;
            gBrowserState->step = 6;
        }
        break;
    case 1:
        gBrowserState->page = PAGE_LOAD_PARSING_ON;
        gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING_SMALL;
        break;
    case 2:
        /* Done: show the plain loading box while the page is laid out. */
        gBrowserState->page = PAGE_LOAD_PARSED;
        switch (gBrowserWork->dlgBoxKind) {
        case 0:
        case BDLG_KIND_NONE:
        case BDLG_KIND_LOADING:
        case BDLG_KIND_LOADING_SMALL:
        case BDLG_KIND_CLOSE:
            gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
            break;
        }
        /* Two sign-in (or account) pages in a row: ask again. */
        kind = gBrowserState->prevPageMode;
        if ((kind == CSV_KIND_SESSION && gBrowserState->pageMode == CSV_KIND_SESSION)
            || (kind == CSV_KIND_ACCOUNT && gBrowserState->pageMode == CSV_KIND_ACCOUNT)) {
            retry_page_load();
            return;
        }
        gBrowserWork->tries = 0;
        gBrowserState->step++;
        break;
    case 3:
        gBrowserState->page = PAGE_LOAD_PARSED;
        gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
        gBrowserState->step++;
        break;
    }
}

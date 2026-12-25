// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > page_has_arrived.c */
/* NETWK.BIN: what the lobby browser does once a page has arrived and been read. One function, lay_out_arrived_page: it
   acts on a data page's result, gets the page's background and pictures ready and scrolls to the place (anchor) the
   address named. src: MH2-DECOMP (CC0) src/lobby/portal_steps.c Portal_PageReady and Page_ClampScroll, with Outbreak's
   differences.

   Page step 4 (BrowserState.step while BrowserState.mode is BMODE_RUN): lay_out_arrived_page. Portal_ShowErrorPage and
   request_page_images are called by it.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "browser_calls.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "sce.h"
#include "lobby_talking_to_the_server_decls.h"
#include "online_lobby_web_pages_dialogs_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"

/* Keeps a scroll position (pos) at most the furthest the page can scroll (max); a position within that is pulled
   back by a few pixels (back: 20 across, 40 down), so the place the address points to shows a little in from the
   edge. Used by lay_out_arrived_page when a page opens at a place inside it.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline void Page_ClampScroll(s32 *pos, s32 max, s32 back) {
    if (max < *pos) {
        *pos = max;
    } else {
        *pos -= back;
    }
}

/* Page step 4: runs once the page has been read. A data page (the service's sign-in and account pages) first has its
   result handled (Portal_HandleData: 0 and 1 not ready yet, 2 fine, -1 and -2 an error, which shows the error page,
   -9 leave data mode). Then it finds whether the page has a background picture, closes the
   loading box, asks for the page's pictures, scrolls to the address's anchor (the page view is 584 by 380 pixels),
   draws, goes on to the next step and fades the page in over 16 frames (about half a second at 30 a second).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void lay_out_arrived_page(void) {
    u16 i;
    u8 used;
    u8 *layer;
    BrowserObj *item;

    /* The scroll bars' thumbs (the parts that slide) are at least 1 long and start 16 pixels in. */
    if (gBrowserState->vThumbLen == 0) {
        gBrowserState->vThumbLen = 1;
    }
    if (gBrowserState->hThumbLen == 0) {
        gBrowserState->hThumbLen = 1;
    }
    gBrowserState->vThumbY = 16;
    gBrowserState->hThumbX = 16;
    /* A data page: 0 and 1 wait (come back next frame); 2 is fine; -1 and -2 show the error page; -9 drops the data
       mode. */
    if (gBrowserState->pageMode != 0) {
        switch (Portal_HandleData()) {
        case 0:
        case 1:
            return;
        case 2:
            break;
        case -1:
        case -2:
            gBrowserWork->atMmbbUrl = 0;
            switch ((s8)Portal_ShowErrorPage()) {
            case 1:
                gBrowserState->pageMode = CSV_KIND_NONE;
                gBrowserState->plain = 0;
                return;
            default:
                gBrowserState->pageMode = CSV_KIND_NONE;
                gBrowserState->plain = 0;
                break;
            }
            break;
        case -9:
            gBrowserState->pageMode = CSV_KIND_NONE;
            break;
        }
    }
    /* Does the page have a background picture (an image object in use 1)? */
    gBrowserWork->dlgBackImgState = BDLG_BACK_NONE;
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        item = (BrowserObj *)gBrowserWork->pageObj[i];
        if (item == NULL || (used = item->active) == 0) {
            break;
        }
        if (item->kind == PAGE_OBJ_IMAGE && used == 1) {
            gBrowserWork->dlgBackImgState = BDLG_BACK_FIND;
        }
    }
    layer = &gBrowserWork->dlgBoxKind;
    switch (*layer) {
    case BDLG_KIND_LOADING:
    case BDLG_KIND_LOADING_SMALL:
        *layer = BDLG_KIND_NONE;
        break;
    }
    /* Ask for the page's pictures. */
    request_page_images();
    /* Scroll to the anchor the address named: 20 pixels in from the left, 40 from the top, never past the page's end.
       */
    if (strlen(gBrowserState->urlAnchor) != 0) {
        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
            item = (BrowserObj *)gBrowserWork->pageObj[i];
            if (item == NULL || item->active == 0) {
                break;
            }
            if (item->kind == PAGE_OBJ_ANCHOR && strcmp(item->s1, gBrowserState->urlAnchor) == 0) {
                gBrowserState->x = ((BrowserObj *)gBrowserWork->pageObj[i])->x;
                gBrowserState->y = ((BrowserObj *)gBrowserWork->pageObj[i])->y;
                if (gBrowserState->x < 0) {
                    gBrowserState->x = 0;
                }
                Page_ClampScroll(&gBrowserState->x, gBrowserState->pageW - 0x248, 20);
                if (gBrowserState->y < 0) {
                    gBrowserState->y = 0;
                }
                Page_ClampScroll(&gBrowserState->y, gBrowserState->pageH - 0x17C, 40);
                break;
            }
        }
    }
    /* Draw, go on, and fade in unless the page is one of the service's account addresses (the two the account texts
       hold: atMmbbUrl, set by Browser_TakeStartUrl). */
    MoveAndTransSet();
    gBrowserState->step++;
    gBrowserWork->firstPage = 0;
    if (gBrowserWork->atMmbbUrl == 0) {
        gBrowserState->fade = 16;
    }
}

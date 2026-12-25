/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > page_size.c */
/* NETWK.BIN: the page's size and margins.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ak.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"

void grow_page_size(s32 x, s32 y);

/* grow_page_size_to_u16: the same as grow_page_size, below, with each number first cut to what a 16-bit number holds
   (0 to 65535; the part above is dropped). Runs when the browser has read a whole page (Html_Parse calls it with the
   page's width and height).
   Name: worked out from what it does.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005E2A20
void grow_page_size_to_u16(s32 x, s32 y) {
    grow_page_size(x & 0xFFFF, y & 0xFFFF);
}

/* grow_page_size: makes a lobby web page big enough to hold something just laid out. In: x and y, how far right and
   how far down that thing reaches. If the page becomes taller or wider than the screen's view, the scroll bar for
   that direction is switched on, and the length of its sliding part is worked out (shorter for a longer page). Runs
   for each thing the browser adds to a page (Draw_Cell, Draw_Image, Draw_LinkText and the other Draw_ functions).
   Name: worked out from what it does.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005E2C00
void grow_page_size(s32 x, s32 y) {
    if (gBrowserState->pageH < y) {
        gBrowserState->pageH = y;
        /* 0x20490 is 380 * 348: the view's height (380 dots) times the up-and-down bar's length (348 dots). */
        gBrowserState->vThumbLen = 0x20490 / gBrowserState->pageH;
        if (gBrowserState->pageH > PAGE_VIEW_H) {
            gBrowserState->vScroll = 1;
        }
    }
    if (x >= gBrowserState->pageW) {
        gBrowserState->pageW = x;
        /* 0x4EB40 is 584 * 552: the view's width (584 dots) times the side-to-side bar's length (552 dots). */
        gBrowserState->hThumbLen = 0x4EB40 / gBrowserState->pageW;
        if (gBrowserState->pageW > PAGE_VIEW_W) {
            gBrowserState->hScroll = 1;
        }
    }
}

/* Page_IsDataPage: says whether the web page just read is one of the four kinds that carry data for the lobby
   (session, account, server list, result) and not a page to show. Out: 1 for a data page; 0 otherwise. Runs when a
   picture is added to a page (Draw_Image, Draw_ImageMap, Draw_InputImage, stockBgImage call it): a data page gets no
   pictures.
   Name: from Monster Hunter 2's decomp.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 Page_IsDataPage(void) {
    switch (gBrowserState->pageMode) {
    case CSV_KIND_SESSION:
    case CSV_KIND_ACCOUNT:
    case CSV_KIND_SERVERS:
    case CSV_KIND_RESULT:
        return 1;
    }
    return 0;
}

/* Page_SetMargins: sets how much empty space, in dots, a lobby web page keeps at its four edges. In: frontLabel, not 0
   for a page with a title strip (it gets taller top and bottom margins); scroll, the page's <GAME-STYLE> SCROLL
   setting: 1 on a title-strip page that scrolls up and down switches on the bar along the bottom of the screen
   (dlgHScrollState). Other pages get margins by their style: narrow ones for a page with a pointer, wider ones
   without. Runs when the browser starts and when a page sets its style (Browser_Start, Page_SetStyle).
   Name: from Monster Hunter 2's decomp.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void Page_SetMargins(u8 frontLabel, u8 scroll) {
    /* At first: 16 dots top and bottom, 20 left and right. */
    gBrowserState->marginTop = 0x10;
    gBrowserState->marginBottom = 0x10;
    gBrowserState->marginLeft = 0x14;
    gBrowserState->marginRight = 0x14;
    if (frontLabel > 0) {
        /* A title strip: 48 dots top and bottom, 20 left and right. */
        gBrowserState->marginTop = 0x30;
        gBrowserState->marginBottom = 0x30;
        gBrowserState->marginLeft = 0x14;
        gBrowserState->marginRight = 0x14;
        if ((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1 && scroll == 1) {
            gBrowserWork->dlgHScrollState = 1;
        }
    } else if (gBrowserState->style & PAGE_STYLE_POINTER) {
        if ((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) {
            if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                gBrowserState->marginTop = 0x10;
                gBrowserState->marginBottom = 0x10;
            }
            gBrowserState->marginLeft = 0x14;
            gBrowserState->marginRight = 0x14;
        }
    } else {
        /* No pointer: 34 dots top and bottom, 28 left and right. */
        gBrowserState->marginBottom = 0x22;
        gBrowserState->marginTop = 0x22;
        gBrowserState->marginRight = 0x1C;
        gBrowserState->marginLeft = 0x1C;
    }
}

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

/* grow_page_size_to_u16: the same as grow_page_size, below, with the two numbers first cut to 16 bits.
   Name: worked out from what it does.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005E2A20
void grow_page_size_to_u16(s32 x, s32 y) {
    grow_page_size(x & 0xFFFF, y & 0xFFFF);
}

/* grow_page_size: makes a lobby web page big enough to hold something just laid out. In: x and y, how far right and
   how far down that thing reaches. If the page becomes taller or wider than the screen's view, the scroll bar for
   that direction is switched on, and the length of its sliding part is worked out (shorter for a longer page).
   Name: worked out from what it does.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005E2C00
void grow_page_size(s32 x, s32 y) {
    if (gBrowserState->pageH < y) {
        gBrowserState->pageH = y;
        gBrowserState->vThumbLen = 0x20490 / gBrowserState->pageH;
        if (gBrowserState->pageH > PAGE_VIEW_H) {
            gBrowserState->vScroll = 1;
        }
    }
    if (x >= gBrowserState->pageW) {
        gBrowserState->pageW = x;
        gBrowserState->hThumbLen = 0x4EB40 / gBrowserState->pageW;
        if (gBrowserState->pageW > PAGE_VIEW_W) {
            gBrowserState->hScroll = 1;
        }
    }
}

/* Page_IsDataPage: says whether the web page just read is one of the four kinds that carry data for the lobby
   (session, account, server list, result) and not a page to show. Out: 1 for a data page; 0 otherwise.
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

/* Page_SetMargins: sets how much empty space a lobby web page keeps at its four edges. In: frontLabel, not 0 for a
   page with a title strip (it gets taller top and bottom margins); scroll, a setting from the page. Other pages get
   margins by their style: narrow ones for a page with a pointer, wider ones without.
   Name: from Monster Hunter 2's decomp.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void Page_SetMargins(u8 frontLabel, u8 scroll) {
    gBrowserState->marginTop = 0x10;
    gBrowserState->marginBottom = 0x10;
    gBrowserState->marginLeft = 0x14;
    gBrowserState->marginRight = 0x14;
    if (frontLabel > 0) {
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
        gBrowserState->marginBottom = 0x22;
        gBrowserState->marginTop = 0x22;
        gBrowserState->marginRight = 0x1C;
        gBrowserState->marginLeft = 0x1C;
    }
}

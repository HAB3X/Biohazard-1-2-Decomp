/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > moving_the_focus.c */
/* NETWK.BIN: moves the focus to a page item and scrolls to show it.
   One function, Page_ScrollToItem: it keeps the pointer's place on the screen and
   the page's scroll position together.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

#define ITEM(i) ((BrowserObj *)gBrowserWork->pageObj[i])

/* match: built with the compiler's level 4 settings, as the page input code next to it (Page_Click,
   Page_PointAt), to rebuild the original. */
#pragma optimization_level 4
/* Page_ScrollToItem: moves the pointer of the lobby's web page viewer to a link or box on the page, scrolling the
   page if that thing is off screen.

   In: index, which thing on the page; scrollToIt, 0 to refuse a thing below or to the right of what the unscrolled
   page shows (the pointer then rests on nothing and the answer is 0). Otherwise the pointer goes 10 dots inside the
   thing's corner. If that is past the bottom or right edge of the view (380 pixels down, 584 across), the page
   scrolls on and the pointer stays at the edge; if it is above or left of the margins, the page scrolls back. Out: 1
   when the pointer is on the thing. Runs when PageObj_Activate gives a thing the focus (its FOLLOW_ITEM step): the
   player sees the pointer jump to the link or box, and the page scroll to it.
   Name: worked out from what it does.

   @bug: the test for "left of the margin" compares the across place with the top margin (marginTop), not the left
   one; the fix-up after it uses the left margin. Most likely the original's slip: a page whose two margins differ
   scrolls back at the wrong place.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Page_ScrollToItem(u16 index, s8 scrollToIt) {
    if (scrollToIt == 0) {
        if (!(ITEM(index)->y <= 0x19C - gBrowserState->marginBottom)) {
            gBrowserWork->focus = 0;
            return 0;
        }
        if (!(ITEM(index)->x <= 0x270 - gBrowserState->marginRight)) {
            gBrowserWork->focus = 0;
            return 0;
        }
    }
    gBrowserSub->cursorY = 10.0f + (ITEM(index)->y - gBrowserState->y);
    if (gBrowserSub->cursorY > 0x17C) {
        gBrowserSub->cursorY = 0x17C;
        gBrowserState->y += 10.0f + (ITEM(index)->y - (gBrowserState->y + 0x17C));
    }
    if (gBrowserSub->cursorY < gBrowserState->marginTop) {
        gBrowserSub->cursorY = gBrowserState->marginTop + 10;
        gBrowserState->y -= 10.0f + (gBrowserState->y - ITEM(index)->y);
        if (ITEM(index)->y - gBrowserState->y < gBrowserState->marginTop) {
            gBrowserState->y -= gBrowserState->marginTop - (ITEM(index)->y - gBrowserState->y);
        }
    }
    gBrowserSub->cursorX = 10.0f + (ITEM(index)->x - gBrowserState->x);
    if (gBrowserSub->cursorX > 0x248) {
        gBrowserSub->cursorX = 0x248;
        gBrowserState->x += 10.0f + (ITEM(index)->x - (gBrowserState->x + 0x248));
    }
    if (gBrowserSub->cursorX < gBrowserState->marginTop) {
        gBrowserSub->cursorX = gBrowserState->marginTop + 10;
        gBrowserState->x -= 10.0f + (gBrowserState->x - ITEM(index)->x);
        if (ITEM(index)->x - gBrowserState->x < gBrowserState->marginLeft) {
            gBrowserState->x -= gBrowserState->marginLeft - (ITEM(index)->x - gBrowserState->x);
        }
    }
    gBrowserWork->focus = index;
    return 1;
}
#pragma optimization_level reset

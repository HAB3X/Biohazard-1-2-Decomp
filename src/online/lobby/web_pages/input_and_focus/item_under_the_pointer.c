// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > item_under_the_pointer.c */
/* NETWK.BIN: finds what the browser's pointer rests on.
   One function, Page_PointAt: it leaves the scroll bars' strips alone, then looks
   for the page item under the pointer and gives it the focus.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

/* match: this file rebuilds the original only with this compiler at its level 4 settings (a later compiler
   build orders the loop's reads differently). */
#pragma optimization_level 4

/* Page_PointAt: works out what the pointer of the lobby's web page viewer is resting on.

   When the game runs it: every frame a page is up and no page object is in use (Dialog_PageStep), and when cancel
   puts the pointer on the page's back button. A page with a status line first has it set to show the
   page's title. Then, on a page that scrolls up and down, a pointer over a scroll bar changes nothing more. Otherwise
   it goes through the things on the page and takes the first one whose box holds the pointer and which can be
   chosen: a link that leads somewhere, a picture that can be clicked, or a box to type in. That thing becomes the
   one the pointer is "on".
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 src/lobby/page_input.c Page_PointAt (mh2-decomp, CC0)
void Page_PointAt(void) {
    s32 i;
    BrowserObj *item;
    u8 drawKind;
    f32 x;
    f32 y;
    f32 pointerX;
    f32 pointerY;

    if (((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) != 0) {
        gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
    }
    /* A page that scrolls up and down has scroll bars: the up-down bar along the right edge (from 624 dots across,
       less the right margin), and the across bar along the bottom (412 to 428 dots down with a status line under it,
       else 432 to 448, less the bottom margin). The pointer over one: nothing more to do. */
    if (((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) != 0) {
        if (gBrowserSub->cursorX > 624 - gBrowserState->marginRight) {
            return;
        }
        if (((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) != 0) {
            if (412 - gBrowserState->marginBottom < gBrowserSub->cursorY && gBrowserSub->cursorY < 428) {
                return;
            }
        } else if (gBrowserSub->cursorY > 432 - gBrowserState->marginBottom &&
                   gBrowserSub->cursorY < 448 - gBrowserState->marginBottom) {
            return;
        }
    }
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        /* Each thing on the page in turn, until the list ends. (Code note: read through its place in the list taken
           as a number, as in Page_Click, to rebuild the original.) */
        item = (*(BrowserObj **)((u32)&gBrowserWork->pageObj[i]));
        if (item == NULL) {
            break;
        }
        if ((drawKind = item->active) == 0) {
            continue;
        }
        x = item->x - (f32)gBrowserState->x;
        pointerX = gBrowserSub->cursorX;
        if (pointerX < x) {
            continue;
        }
        if (!(pointerX <= item->w + x)) {
            continue;
        }
        y = item->y - (f32)gBrowserState->y;
        pointerY = gBrowserSub->cursorY;
        if (pointerY <= y) {
            continue;
        }
        if (!(pointerY < item->h + y)) {
            continue;
        }
        switch (item->kind) {
        case PAGE_OBJ_LINK:
        case PAGE_OBJ_STRUCK:
        case PAGE_OBJ_UNDERLINED:
            if ((u8)*item->s1 != 0) {
                gBrowserWork->focus = i;
                return;
            }
            break;
        case PAGE_OBJ_IMAGE:
            if (drawKind == PAGE_IMG_MAP || drawKind == PAGE_IMG_INPUT) {
                if (item->sub != 0) {
                    gBrowserWork->focus = i;
                    return;
                }
            }
            break;
        case PAGE_OBJ_TEXT_INPUT:
        case PAGE_OBJ_PASSWORD:
            gBrowserWork->focus = i;
            return;
        }
    }
    gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
}

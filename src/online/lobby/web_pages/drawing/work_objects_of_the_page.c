/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > work_objects_of_the_page.c */
/* NETWK.BIN: the work objects for the items of the browser's page.
   Each item of a page (text, picture, link or form field) is a work object. Page_AllocObjs takes up to 500 of them
   when a page is cleared and hides them until the parser fills them in.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "lobby_talking_to_the_server_decls.h"


/* match: (kept this way to rebuild the original exactly) Page_AllocObjs comes out right at optimisation level 4
   only. */
#pragma optimization_level 4

/* Page_AllocObjs: gets a blank page ready in the lobby's web page viewer.

   Everything on a page (a piece of text, a picture, a link, a box to type in) is one "work object". When a page is
   cleared, this forgets the old page's pictures and takes up to 500 blank objects for the next page, each switched
   off and hidden, with PageObj_DoNothing as both of its two per-frame jobs (update and draw), until the page reader
   fills it in. It stops early if no more objects can be had. (It clears each object's texture slot twice; the second
   time changes nothing.)
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_AllocObjs(void) {
    u16 i;

    /* Forget the old page's pictures. */
    memset(gBrowserWork->texHandle, 0, sizeof(gBrowserWork->texHandle));
    memset(gBrowserWork->texWidth, 0, sizeof(gBrowserWork->texWidth));
    memset(gBrowserWork->texHeight, 0, sizeof(gBrowserWork->texHeight));
    /* Take up to 500 objects, each blank and hidden, until none is left. */
    for (i = 0; i < 500; i++) {
        if ((gBrowserWork->pageObj[i] = (s32)PageObj_Alloc(1, 0)) == 0) {
            break;
        }
        ((BrowserObj *)gBrowserWork->pageObj[i])->active = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->tex = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->update = (BrowserObjFunc)PageObj_DoNothing;
        ((BrowserObj *)gBrowserWork->pageObj[i])->draw = (BrowserObjFunc)PageObj_DoNothing;
        ((BrowserObj *)gBrowserWork->pageObj[i])->visible = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->tex = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->sub = 0;
    }
}

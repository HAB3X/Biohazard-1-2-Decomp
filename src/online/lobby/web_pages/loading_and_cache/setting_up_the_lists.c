/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > setting_up_the_lists.c */
/* NETWK.BIN: sets up the browser's node lists.
   One function, BrowserCache_Init, run when the browser opens: it clears the four arrays of nodes in the browser's
   work (pages, pictures, history, requests), links each array into a chain of free nodes and hands every page node one
   of the three page buffers.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "setting_up_the_lists_decls.h"


/* BrowserCache_Init: empties the lobby web page viewer's memory of pages when the viewer opens.

   The viewer keeps four lists: pages loaded (3), pictures loaded (32), the history of pages visited (32) and
   requests waiting (20). Each list has a fixed number of blank entries ("nodes"). This wipes them and chains each
   list's entries one to the next, so they can be handed out. Each of the three page entries also gets its own block
   of memory for a page. Last, it forgets the current page, the base address for links, and any form answers.
   Name: worked out from what it does.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void BrowserCache_Init(void) {
    s32 i;

    D_0023C074 = (BrowserPageNode *)gBrowserWork->pageNodes;
    D_0023C070 = (BrowserImgNode *)gBrowserWork->imgNodes;
    D_0023C06C = (BrowserNode *)gBrowserWork->histNodes;
    D_0023C068 = (u8 *)gBrowserWork->reqNodes;
    BcImageBuf = gBrowserWork->connBuf;
    memset(D_0023C074, 0, sizeof(gBrowserWork->pageNodes));
    *(BrowserPageNode **)gBrowserWork->pageList = D_0023C074;
    for (i = 0; i < 2; i++) {
        D_0023C074[i].node.next = &D_0023C074[i + 1].node;
    }
    for (i = 0; i < 3; i++) {
        D_0023C074[i].buf = gBrowserWork->pageBuf[i];
    }
    memset(D_0023C070, 0, sizeof(gBrowserWork->imgNodes));
    *(BrowserImgNode **)gBrowserWork->imgList = D_0023C070;
    for (i = 0; i < 31; i++) {
        D_0023C070[i].node.next = &D_0023C070[i + 1].node;
    }
    memset(D_0023C06C, 0, sizeof(gBrowserWork->histNodes));
    *(BrowserNode **)gBrowserWork->histList = D_0023C06C;
    BcRoute_cur = D_0023C06C;
    for (i = 0; i < 31; i++) {
        D_0023C06C[i].next = &D_0023C06C[i + 1];
    }
    memset(gBrowserWork->reqNodes, 0, sizeof(gBrowserWork->reqNodes));
    *(u8 **)gBrowserWork->reqList = (u8 *)gBrowserWork->reqNodes;
    for (i = 0; i < 19; i++) {
        gBrowserWork->reqNodes[i].next = &gBrowserWork->reqNodes[i + 1];
    }
    memset(BcCurrentPage, 0, sizeof(BcCurrentPage));
    Url_ClearBase();
    clear_form_query();
}

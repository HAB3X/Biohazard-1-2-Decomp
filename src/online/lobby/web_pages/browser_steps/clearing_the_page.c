/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > clearing_the_page.c */
/* NETWK.BIN: the browser clears its page before a new one is loaded.

   Page_New is not in a step table: the steps call it before a new page loads.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/common_9.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/render_state.h"
#include "netwk_browser.h"
#include "engine_drawing_decls.h"
#include "clearing_the_page_decls.h"
#include "clearing_the_page_externs.h"
int stockTitle(char *s);


/* Page_New: clears the lobby's web page viewer before a new page is loaded.

   It forgets the typed text, the address being worked on, the old page's things, pictures and drawing commands,
   colours 2 to 15, the title (back to the default, D_005F2F80), the count of pictures asked for, how far the page was
   scrolled and where its view starts; the wait before styles show is set to 30 frames (styleWait). The page's view goes
   back to full size. The four BsSetRenderState calls at the end do nothing: that function only passes on two other
   settings.
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007330C0
void Page_New(void) {
    u16 i;

    memset(gBrowserWork->kbdText, 0, sizeof(gBrowserWork->kbdText));
    memset(gBrowserWork->urlWork, 0, 4);
    memset(gBrowserWork->texHandle, 0, sizeof(gBrowserWork->texHandle));
    Page_FreeObjs();
    Page_AllocObjs();
    memset(gBrowserWork->cmdBuf, 0, sizeof(gBrowserWork->cmdBuf));
    gBrowserWork->cmdPtr = gBrowserWork->cmdBuf;
    *gBrowserWork->cmdBuf = 0;
    gBrowserWork->cmdPtr++;
    for (i = 2; i < 16; i++) {
        memset(&gBrowserWork->colors[i], 0, sizeof(NetBsColor));
    }
    stockTitle(D_005F2F80);
    gBrowserState->styleWait = 30;
    gBrowserState->imgCount = 0;
    gBrowserState->vScroll = 0;
    gBrowserState->hScroll = 0;
    gBrowserState->x = 0;
    gBrowserState->y = 0;
    gBrowserState->pageW = PAGE_VIEW_W;
    gBrowserState->pageH = PAGE_VIEW_H;
    gBrowserState->pageKind = PAGE_KIND_NONE;
    gBrowserWork->focus = 0;
    gBrowserWork->texCount = 0;
    BsSetRenderState(RS_ALPHA_REF, 0xFF000000);
    BsSetRenderState(RS_ALPHA_TEST, 5);
    BsSetRenderState(RS_BLEND, 1);
    BsSetRenderState(RS_TEX_FILTER, 0x10000);
}

/* BsSetRenderState: sets one of the drawing settings for the web page viewer, but only the two the viewer is allowed to
   change (the lights, RS_LIGHTING, and the background colour) (Bs: lobby web browser). Any other is ignored. In: state,
   which setting; value, its new value. Out: the drawing code's answer, or 1 for an ignored setting.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int BsSetRenderState(s32 state, u32 value) {
    if (state != RS_BG_COLOR && state != RS_LIGHTING) {
        return 1;
    }
    return Render_ApplyState(state, value);
}

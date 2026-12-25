/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > pictures > page_textures.c */
/* NETWK.BIN: the textures of a page, and the browser's own pictures.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_parse.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "capcom/html.h"
#include "engine_starting_up_decls.h"
#include "netwk_lobby_screens.h"
#include "ui_page_cb.h"
#include "page_textures_decls.h"

s32 gfx_decode_image_dispatch(char *name, s32 work, s32 format, s32 d);
void rescache_alloc_load_variantA(s32 id, s32 work);
void rescache_alloc_load_variantB(s32 id, s32 work);

#pragma push
/* Code note (match:): the original used other compiler settings for the function below (the pragma lines). */
#pragma optimization_level 4
/* release_page_textures: throws away the pictures the lobby's web page was using, when the page is left, so their
   memory is free for the next page. Runs when the player leaves the browser or a page load is tried again
   (release_page_for_quit, Browser_LeaveRetry).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void release_page_textures(void) {
    s32 i;

    for (i = 0; i < gBrowserWork->pageTexCount; i++) {
        if (gBrowserWork->pageTex[i] != 0) {
            rescache2_release_by_handle(gBrowserWork->pageTex[i]);
            gBrowserWork->pageTex[i] = 0;
        }
    }
    gBrowserWork->pageTexCount = 0;
}

#pragma pop

/* PageTex_Get: gives one of the page's loaded pictures by its place in the list. In: i, the place. Out: the
   picture's number; -1 when there is no picture at that place. Runs each frame the browser draws its own pictures:
   dialog boxes, the page background, marks (BrowserDlg_Draw..., DlgBackImg_Draw, Page_DrawMark).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u32 PageTex_Get(s8 i) {
    if (i < 0 || gBrowserWork->pageTexCount <= i) {
        return -1;
    }
    return gBrowserWork->pageTex[i];
}

/* PageTex_Add: loads a picture from the disc for the lobby's web page viewer and adds it to the page's list (128 at
   most; a full list ignores the request). In: name, the picture's file; kind, 0 or 1, picks one of the game's two
   picture loaders (rescache_alloc_load_variantA or B; how they differ is not known yet). The picture is kept in the
   game's picture store under number 0x5000 (20480, the browser's own range of numbers) plus its place in the list.
   Runs when the browser's window is made (load_browser_static_graphics calls it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageTex_Add(char *name, s32 kind) {
    s32 work;
    u32 tex;

    if (gBrowserWork->pageTexCount != 0x80) {
        /* Read the file into the work memory; 0x10001 asks for the room archive (the 0x10000 part; see
           gfx_decode_image_dispatch). */
        work = gOptionsWorkMemory[0];
        gfx_decode_image_dispatch(name, work, 0x10001, 0);
        switch (kind) {
        case 0:
            rescache_alloc_load_variantA(gBrowserWork->pageTexCount + 0x5000, work);
            break;
        case 1:
            rescache_alloc_load_variantB(gBrowserWork->pageTexCount + 0x5000, work);
            break;
        }
        tex = rescache_lookup_current(gBrowserWork->pageTexCount + 0x5000);
        gBrowserWork->pageTex[gBrowserWork->pageTexCount] = tex;
        gBrowserWork->pageTexCount++;
    }
}

/* load_browser_static_graphics: loads the web page viewer's own pictures. In: mode: 1 or 2, the two "now connecting"
   pictures (both modes load the same two; the code has two cases for them); 3, the viewer's skin (gPathBrowserSkin,
   the look of its window); 4, the pointer highlight (gPathBrowserFocus) and the frame (gPathBrowserFrame). Runs when
   the browser's window is made (Page_CreateFrame calls it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void load_browser_static_graphics(s32 mode) {
    switch (mode) {
    case 1:
        PageTex_Add(gPathNowConnecting, 1);
        PageTex_Add(gPathNowConnectingB, 1);
        break;
    case 2:
        PageTex_Add(gPathNowConnecting, 1);
        PageTex_Add(gPathNowConnectingB, 1);
        break;
    case 3:
        PageTex_Add(gPathBrowserSkin, 0);
        break;
    case 4:
        PageTex_Add(gPathBrowserFocus, 0);
        PageTex_Add(gPathBrowserFrame, 0);
        break;
    }
}

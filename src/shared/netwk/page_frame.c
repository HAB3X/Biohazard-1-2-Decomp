/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_frame.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Browser_SetUrl BsUrlSet
#define BrowserReq_Image func_0056E2A0
#define gBrowserState D_0023C090
#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/lobby_menu.h"
#include "mh2/pad.h"
#include "mh2/render_state.h"
#include "mh2/html.h"
#include "mh2/lobby_globals.h"
#include "mh2/kbd.h"
#include "mh2/font.h"
#include "mh2/frame.h"
#include "netwk_browser.h"

/* Compiled at optimization level 4: Draw_Cmd doesn't match without it. */
#pragma optimization_level 4

void *memcpy(void *dst, const void *src, u32 n);
s32 BrowserForm_Add(const char *name, char *value);

void *memset(void *dst, s32 c, u32 n);
u32 strlen(const char *s);
extern char gBrowserUrl[]; /* the start URL */

extern u8 gPortalPage; /* how the browser was entered (PORTAL_PAGE_*) */
s32 strcmp(const char *a, const char *b); /* main: strcmp */

extern u8 gConnCheckState;       /* the lobby connection's state */

typedef struct { u8 u[0x5FFC0]; BrowserObj *obj[0x40]; } OutBw;
#define OUT_OBJ(i) (((OutBw *)D_0023C08C)->obj[i])
/* Asks for the page's images, PAGE_IMG_MAX at most (the others fail; an
 * image without a URL counts as loaded): PAGE_LOAD_IMAGES while some are
 * coming, else PAGE_LOAD_DONE. */
void func_00565630(void)
{
    u16 i;
    u8 n = 0;
    char *url;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *pageObj = OUT_OBJ(i);

        if (pageObj == NULL || !pageObj->active) {
            break;
        }
        if (pageObj->kind == PAGE_OBJ_IMAGE) {
            if (gBrowserState->imgCount == PAGE_IMG_MAX) {
                pageObj->sub = PAGE_IMG_FAILED;
            } else if (*(u8 *)pageObj->s2 == 0) {
                pageObj->sub = PAGE_IMG_LOADED;
            } else {
                n++;
                Browser_SetUrl((BrowserWork *) &url, pageObj->s2);
                BrowserReq_Image(&url);
                OUT_OBJ(i)->sub = PAGE_IMG_REQUESTED;
                gBrowserState->imgCount++;
            }
        }
    }
    if (n > 0) {
        gBrowserState->page = PAGE_LOAD_IMAGES;
    } else {
        gBrowserState->page = PAGE_LOAD_DONE;
    }
}

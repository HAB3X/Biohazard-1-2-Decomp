/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Browser_GoBack historyBack

#define Page_PointerScroll func_00569060
#define Browser_Move func_0056CA50
#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/html.h"
#include "mh2/lobby_globals.h"
#include "mh2/kbd.h"
#include "mh2/pad.h"
#include "mh2/lobby_menu.h"
#include "mh2/lobby_servers.h"
#include "mh2/lobby_util.h"
#include "netwk_browser.h"
/* MH2's names for the pointers D_0023C090 and D_0023C094, which other code here reads as bytes */
#define gBrowserState ((BrowserState *)D_0023C090)
#define gBrowserSub ((BrowserSub *)D_0023C094)

#pragma optimization_level 4
int strncmp(const char *, const char *, unsigned int);

s32 strcmp(const char *a, const char *b);
s32 BrowserForm_Add(const char *name, char *value);
s32 strncmp(const char *a, const char *b, u32 n);
char *strcpy(char *dst, const char *src);

typedef struct StickDirs {
    s8 v[16];
} StickDirs __attribute__((aligned(16)));
extern StickDirs gPageScrollDx;
extern StickDirs gPageScrollDy;

extern u8 gLobbyPageData[];
u32 strlen(const char *s);
s32 memcmp(const char *a, const char *b, u32 n);
char *strstr(const char *s, const char *sub);
void *memcpy(void *dst, const void *src, u32 n);
void *memset(void *dst, s32 c, u32 n);
char *strcat(char *dst, const char *src);

void Browser_GoForward(void);

/* Goes back in the history: shows the page again when there is nowhere
 * to go, else opens the page before. */
// src: MH2 0x0073C2A0
// src: MH1 0x005F94B0
void Browser_GoBack(void) {
    char *url;

    if (BrowserHist_CanBack() == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    url = BrowserHist_Back();
    if (url == NULL) {
        To_BodyMain_ActDsp();
        return;
    }
    SetNextURL(url);
    To_BodyMain_RcvSrc();
}

void Portal_Back(void);

void Page_ScrollInput(void);

void Page_DragScroll(void);

void Page_PointAt(void);

void Page_Clamp(void);

s32 Browser_Idle(void);

void Page_Click(void);

s32 Select_ListClick(s32 i);

void Link_Follow(s32 i);

void Form_Reset(s32 button);

void Form_Submit(s32 button);

s8 Portal_HandleData(void);

s32 Portal_SetIds(void);

s32 BsRouteReloadCheck(void);
char *func_0056DE70(void);
void To_BodyMain_ActDsp(void);
void SetNextURL(char *);
extern u8 *D_0023C090;
extern u8 *D_0023C094;

void func_00568570(void) {
    char *url;

    if (BsRouteReloadCheck() != 0) {
        switch (D_0023C090[0x38]) {
        default:
            return;
        case 0:
            url = func_0056DE70();
            if (url == 0) {
                To_BodyMain_ActDsp();
            } else {
                D_0023C08C->unk68E83 = 0;
                D_0023C094[1] = 0;
                D_0023C094[4] = 0;
                SetNextURL(url);
                To_BodyMain_RcvSrc();
            }
            return;
        }
    }
}

/* A click of the pointer on the page's scroll bars (no drop-down list
 * open): an arrow scrolls by 20 (Browser_Move, the arrow drawn pressed),
 * the track before or after the thumb by a page (359 down, 512 across),
 * and the thumb is placed again. */
void Page_PointerScroll(void)
{
    if (gBrowserSub->listCount != 0) {
        return;
    }
    if (gBrowserSub->cursorX > gBrowserState->marginLeft + PAGE_VIEW_W && 640 - gBrowserState->marginRight > gBrowserSub->cursorX) {
        if (gBrowserState->pageH == 0) {
            return;
        }
        if (gBrowserSub->cursorY >= gBrowserState->marginTop && gBrowserSub->cursorY < gBrowserState->marginTop + 16) {
            Browser_Move(0, -20, BMOVE_UP);
            (*((s8 *)D_0023C08C + 0x68E80)) = BDLG_SCROLL_FIRST_PRESSED;
            return;
        }
        if (gBrowserSub->cursorY > PAGE_VIEW_H && gBrowserState->marginTop + PAGE_VIEW_H > gBrowserSub->cursorY) {
            Browser_Move(0, 20, BMOVE_DOWN);
            (*((s8 *)D_0023C08C + 0x68E80)) = BDLG_SCROLL_SECOND_PRESSED;
            return;
        }
        if (gBrowserSub->cursorY > gBrowserState->marginTop + 16 && gBrowserState->marginTop + PAGE_VIEW_H > gBrowserSub->cursorY) {
            if (gBrowserState->vThumbY > gBrowserSub->cursorY) {
                gBrowserState->y -= 359;
            }
            if (gBrowserSub->cursorY > gBrowserState->vThumbY + gBrowserState->vThumbLen) {
                gBrowserState->y += 359;
            }
            gBrowserState->vThumbY = gBrowserState->y * 348 / gBrowserState->pageH + 16;
        }
    }
    if (gBrowserSub->cursorY > gBrowserState->marginTop + PAGE_VIEW_H && 428 - gBrowserState->marginBottom > gBrowserSub->cursorY &&
        gBrowserState->pageW != 0) {
        if (gBrowserSub->cursorX >= gBrowserState->marginRight && gBrowserSub->cursorX < gBrowserState->marginRight + 16) {
            Browser_Move(-20, 0, BMOVE_LEFT);
            (*((s8 *)D_0023C08C + 0x68E81)) = BDLG_SCROLL_FIRST_PRESSED;
            return;
        }
        if (gBrowserSub->cursorX > 588 && gBrowserState->marginRight + PAGE_VIEW_W > gBrowserSub->cursorX) {
            Browser_Move(20, 0, BMOVE_RIGHT);
            (*((s8 *)D_0023C08C + 0x68E81)) = BDLG_SCROLL_SECOND_PRESSED;
            return;
        }
        if (gBrowserSub->cursorX > gBrowserState->marginRight + 16 && gBrowserState->marginRight + 588 > gBrowserSub->cursorX) {
            if (gBrowserState->hThumbX > gBrowserSub->cursorX) {
                gBrowserState->x -= 512;
            }
            if (gBrowserSub->cursorX > gBrowserState->hThumbX + gBrowserState->hThumbLen) {
                gBrowserState->x += 512;
            }
            gBrowserState->hThumbX = gBrowserState->x * 552 / gBrowserState->pageW + 16;
        }
    }
}

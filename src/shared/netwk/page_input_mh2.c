/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gBrowserState D_0023C090
#define gBrowserSub D_0023C094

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

void Browser_GoBack(void);

void Portal_Back(void);

void Page_ScrollInput(void);

void Page_DragScroll(void);

void Page_PointerScroll(void);

void Page_PointAt(void);

/* Keeps the scroll position within the page (the view is PAGE_VIEW_W by
 * PAGE_VIEW_H) and the pointer within the screen's margins. */
// src: MH2 0x0073D4D0
void Page_Clamp(void) {
    s32 lim;

    if (gBrowserState->y < 0) {
        gBrowserState->y = 0;
    }
    lim = gBrowserState->pageH - PAGE_VIEW_H;
    if (gBrowserState->y > lim) {
        gBrowserState->y = lim;
    }
    if (gBrowserState->x < 0) {
        gBrowserState->x = 0;
    }
    lim = gBrowserState->pageW - PAGE_VIEW_W;
    if (gBrowserState->x > lim) {
        gBrowserState->x = lim;
    }
    if (gBrowserSub->cursorY < gBrowserState->marginTop) {
        gBrowserSub->cursorY = gBrowserState->marginTop;
    }
    if (gBrowserSub->cursorY > 438 - gBrowserState->marginBottom) {
        gBrowserSub->cursorY = 438 - gBrowserState->marginBottom;
    }
    if (gBrowserSub->cursorX < gBrowserState->marginLeft) {
        gBrowserSub->cursorX = gBrowserState->marginLeft;
    }
    if (gBrowserSub->cursorX > 630 - gBrowserState->marginRight) {
        gBrowserSub->cursorX = 630 - gBrowserState->marginRight;
    }
}

s32 Browser_Idle(void);

void Page_Click(void);

s32 Select_ListClick(s32 i);

void Link_Follow(s32 i);

void Form_Reset(s32 button);

void Form_Submit(s32 button);

s8 Portal_HandleData(void);

s32 Portal_SetIds(void);

extern char *D_0023C098;
extern char D_005F2F68[], D_005F2F70[];
s32 strcmp(const char *, const char *);
s32 func_0056E070(char *, char *);
void func_0056DFE0(void *);

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif
s32 func_0056C6C0(void) {
    s32 r;
    char *id = (char *)D_0023C090 + 0x55D;

    if (*(u8 *)id != 0 && strcmp(id, D_0023C098) != 0) {
        r = func_0056E070(D_005F2F68, (char *)D_0023C090 + 0x55D);
    } else {
        r = func_0056E070(D_005F2F68, D_0023C098);
    }
    if (r < 0) {
        return -1;
    }
    if (func_0056E070(D_005F2F70, D_0023C098 + 0x11) < 0) {
        return -1;
    }
    func_0056DFE0(D_0023C08C->unk4F97C);
#ifdef VERSION_F2
    ((u8 *)D_0023C090)[0x34] = f2_D_0024B328 = 1;
#else
    ((u8 *)D_0023C090)[0x34] = 1;
#endif
    return 1;
}

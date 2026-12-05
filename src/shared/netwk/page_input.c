/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Browser_GoBack historyBack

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

void Page_PointerScroll(void);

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

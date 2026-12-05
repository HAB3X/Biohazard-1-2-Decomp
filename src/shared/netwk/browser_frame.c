/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_frame.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gBrowserState D_0023C090

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/html.h"
#include "mh2/lobby_globals.h"
#include "mh2/kbd.h"
#include "mh2/net_mode.h"
#include "mh2/nethttp.h"
#include "mh2/text.h"
#include "mh2/draw_helpers.h"
#include "mh2/font.h"
#include "mh2/frame.h"
#include "mh2/main.h"
#include "mh2/mem_util.h"
#include "mh2/libkernl.h"
#include "netwk_browser.h"

void *memset(void *dst, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
void Page_SetMargins(s32 a, s32 b);

extern u8 gBrowserWorkMem[];
extern MmbbData gAccountData;
extern u8 gLobbyPageData[];
int strncmp(const char *, const char *, unsigned int);
u32 strlen(const char *s);
s32 strncmp(const char *a, const char *b, u32 n);
s32 BrowserForm_Add(const char *name, char *value);
extern u8 gConnCheckState;
extern char gBrowserUrl[];

extern void (*gBrowserTopModes[])(void);
extern void (*gBrowserModes[])(void);
extern void (*gBrowserLobbySteps[])(void);

extern void (*jtbl_007EEAE0[])(void);
extern char gBrowserErrorMsg[];

void Browser_Init(u8 mode);

void LobbyKddi_CloseBrowser(void);

void Browser_CheckConnection(void);

void Browser_CheckNetwork(void);

s32 Browser_Update(void);

void Browser_RunPortal(void);

void Browser_RunLobby(void);

void Browser_LobbyInit(void);

/* The lobby's pages' BMODE_RUN: the step's function, then the loading
 * mark. */
// src: MH2 0x00732D60
void Browser_RunLobbyStep(void) {
    gBrowserLobbySteps[gBrowserState->step]();
    Loading_Request();
}

void Browser_LobbyStart(void);

extern void (*gBrowserTopModes[4])(void);
extern void (*gBrowserModes[4])(void);
extern void (*jtbl_007EEAE0[4])(void);
extern void (*gBrowserLobbySteps[8])(void);

#pragma rodata on
extern char gLbsScheme[8];
extern IdFieldNames gIdFieldNames;
#pragma rodata off

void Browser_LobbyStep1(void);

void Browser_LobbyStep2(void);

void Browser_LobbyStep3(void);

void Browser_LobbyStep4(void);

void Browser_LobbyWait(void);

void Browser_LobbyEnd(void);

void Browser_LobbyExit(void);

void Browser_RunError(void);

void Browser_ModeDone(void);

#pragma rodata on
extern char gBrowserErrorMsg[24];
#pragma rodata off

void MoveAndTransSet(void);
void func_0056C6C0(void);
void To_BodyMain_RcvSrc(void);
void func_0056DF60(void *);
extern u8 D_0023BD3C;

void func_005622C0(void) {
    MoveAndTransSet();
    if (*((u8 *)D_0023C08C + 0x60DC7) != 0) {
        switch (D_0023BD3C) {
        case 2:
        case 1:
            func_0056C6C0();
            To_BodyMain_RcvSrc();
            break;
        }
    } else {
        func_0056DF60(D_0023C08C->unk4F97C);
    }
    To_BodyMain_RcvSrc();
}

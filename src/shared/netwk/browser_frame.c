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
extern char *D_0023C098;
extern s32 D_0023C05C;
extern char D_0068C4A0[];
char *strcpy(char *, const char *);
int strcmp(const char *, const char *);

void func_00562020(void) {
    D_0023C05C = 0;
    strcpy((char *)D_0023C08C->unk4F7A0, D_0068C4A0);
    if (strcmp((char *)D_0023C08C->unk4F7A0, D_0023C098 + 0x1C) == 0 || strcmp((char *)D_0023C08C->unk4F7A0, D_0023C098 + 0x11D) == 0) {
        *((u8 *)D_0023C08C + 0x60DC7) = 1;
    } else {
        *((u8 *)D_0023C08C + 0x60DC7) = 0;
    }
    *(char **)((u8 *)D_0023C08C + 0x68DD4) = (char *)D_0023C08C + 0x60DD0;
    D_0023C090->step++;
    D_0023C090->sub = 0;
}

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

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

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
#ifdef VERSION_F2
        f2_D_0024B328 = 1;
#endif
    }
    To_BodyMain_RcvSrc();
}

void clear_browser_base_url_scratch_buffer(void);
void BsParseInitialize(void);
void BsParseStart(char *);
char *BsRouteCurrent(void);
extern char D_005F2F88[], D_005F2FA0[], D_005F2FD0[];
#ifdef VERSION_F2
extern char f2_D_005F18E0[];      /* a route only File 2 asks about */
#endif

void func_00562580(void) {
    MoveAndTransSet();
    clear_browser_base_url_scratch_buffer();
    BsParseInitialize();
    BsParseStart(D_0023C08C->unk68DD0);
    if (strcmp(BsRouteCurrent(), D_005F2F88) == 0 || strcmp(BsRouteCurrent(), D_005F2FA0) == 0 || strcmp(BsRouteCurrent(), D_005F2FD0) == 0
#ifdef VERSION_F2
        || strcmp(BsRouteCurrent(), f2_D_005F18E0) == 0
#endif
        ) {
        *((u8 *)D_0023C08C + 0x60DC5) = 1;
    } else {
        *((u8 *)D_0023C08C + 0x60DC5) = 0;
    }
    D_0023C090->styled = 0;
    D_0023C090->page = 3;
    D_0023C090->step++;
}

void To_ReqCancelWait(s32);
s32 CheckAllImages(void);
void func_00568570(void);
void func_00565AD0(void);

void func_00562C60(void) {
    u8 *page = &D_0023C090->page;

    if (*page == 8 && D_0023C090->styleWait == 0) {
        if ((D_0023C090->style & 0x20) >> 5 && (*(u16 *)((u8 *)D_0023C08C + 0x4F8A4) & 0x8000) && D_0023C090->plain == 0 && *((u8 *)D_0023C08C + 0x68E85) == 1 && *((u8 *)D_0023C08C + 0x68E84) == 2) {
            *page = 9;
            To_ReqCancelWait(6);
            return;
        }
        if ((s8)CheckAllImages() == -1) {
            func_00568570();
            D_0023C090->fade = 0;
            return;
        }
    }
    MoveAndTransSet();
    func_00565AD0();
}

void func_005783D0(void);

void func_00565CD0(void) {
    *((u8 *)D_0023C08C + 0x60DC4) = 0;
    *((u8 *)D_0023C08C + 0x68E7E) = 4;
    *((u8 *)D_0023C08C + 0x68E7F) = 5;
    *((u8 *)D_0023C08C + 0x68E82) = 5;
    *((u8 *)D_0023C08C + 0x68E81) = 5;
    *((u8 *)D_0023C08C + 0x68E80) = 5;
    *((u8 *)D_0023C08C + 0x68E83) = 2;
    *((u8 *)D_0023C08C + 0x68E84) = 3;
    *((u8 *)D_0023C08C + 0x68E85) = 0xC;
    *((u8 *)D_0023C08C + 0x68E86) = 3;
    if (D_0023C090->initMode == 0) {
        func_005783D0();
    }
    D_0023C090->step = 1;
}

void func_00565C00(void);
void BsCsInit(void);
void BsSetRenderState(s32 a, u32 b);
void func_0056C790(void);
void show_picture_from_list(s32 n);
char *strncpy(char *, const char *, u32);
extern char D_35EBD0[];
extern char D_35EBDB[];

/* Resets the browser's login form to the default account and shows picture 7. */
void func_00562100(void) {
    func_00565C00();
    D_0023C08C->unk68E81 = 2;
    D_0023C08C->unk68E80 = 2;
    D_0023C08C->unk68E82 = 1;
    SetNextURL((char *)D_0023C08C->unk4F7A0);
    gBrowserState->pageH = 0;
    gBrowserState->y = 0;
    gBrowserState->prevPageMode = 0;
    gBrowserState->pageMode = 0;
    BsCsInit();
    memset(gBrowserState->loginId, 0, 0x11);
    memset(gBrowserState->password, 0, 0x11);
    memset(gBrowserState->formLoginId, 0, 0x11);
    memset(gBrowserState->field2, 0, 0x11);
    memset(gBrowserState->loginIdSave, 0, 0x11);
    memset(gBrowserState->field3, 0, 0x11);
    gBrowserState->unk32 = 0;
    gBrowserState->menuReached = 0;
    strncpy((char *)gBrowserState->loginId, D_35EBD0, 0xA);
    strncpy((char *)gBrowserState->password, D_35EBDB, 8);
    gBrowserState->page = 0;
    D_0023C08C->unk68E84 = 2;
    BsSetRenderState(0x14, 0xFF000000);
    func_0056C790();
    show_picture_from_list(7);
}

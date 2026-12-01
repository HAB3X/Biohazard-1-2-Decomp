/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/dialog_steps.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Dialog_Run BsCsMain
#define gBrowserSub D_0023C094
#define jtbl_007EEB78 D_005E19F0

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/lobby_menu.h"
#include "mh2/pad.h"
#include "mh2/render_state.h"
#include "mh2/html.h"
#include "mh2/lobby_globals.h"
#include "mh2/kbd.h"
#include "mh2/lobby_util.h"

#pragma optimization_level 4

void *memcpy(void *dst, const void *src, u32 n);

u32 strlen(const char *s);

typedef struct StickSteps {
    s8 v[16];
} StickSteps __attribute__((aligned(16)));
extern StickSteps gDialogMenuStickSteps;
extern StickSteps gDialogChoiceStickSteps;
s32 memcmp(const char *a, const char *b, u32 n);
extern char gPageFocusBackKey[];

extern u8 gPortalPage;
s32 strcmp(const char *a, const char *b);

extern u8 gLobbyPageData[];

extern void (*jtbl_007EEB78[])(void);
extern void (*jtbl_007EEB90[])(void);


/* Runs the dialogs' step (BrowserSub.dlgStep, DLG_STEP_*). */
// src: MH2 0x00739070
void Dialog_Run(void) {
    jtbl_007EEB78[gBrowserSub->dlgStep]();
}

void Dialog_Reset(void);

void Dialog_RunStep(void);

void Dialog_PageStep(void);

void Dialog_InputStep(void);

void Dialog_ResetMsgState(void);

void Dialog_MenuStep(void);

void Dialog_ResetBoxState(void);

void Dialog_ChoiceStep(void);

void Dialog_SaveLogin(void);

s32 Page_PointTo(u16 i, s8 anywhere);

void Dialog_Register(void);

void Dialog_Ok(void);

void Dialog_Exit(void);

void Dialog_NoStep(void);

extern void (*jtbl_007EEB78[3])(void);
extern void (*jtbl_007EEB90[12])(void);
extern StickSteps gDialogMenuStickSteps;
extern StickSteps gDialogChoiceStickSteps;

#pragma rodata on
extern char gPageCancelLink[32];
extern char gPageFocusBackKey[16];
extern char gPortalTopUrl[48];
#pragma rodata off

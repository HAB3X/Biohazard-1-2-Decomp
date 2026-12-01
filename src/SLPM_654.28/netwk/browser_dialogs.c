/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_dialogs.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define DlgBox_DrawAll BsDialogTrans
#define DlgPointer_DrawAll BsCursorTrans

#include "mh2/common.h"
#include "mh2/net_save.h"
#include "mh2/browser.h"
#include "mh2/html.h"
#include "mh2/render_state.h"
#include "mh2/lobby_globals.h"
#include "mh2/pad.h"
#include "mh2/bgm.h"
#include "mh2/chat_box.h"
#include "mh2/kbd.h"
#include "mh2/text.h"
#include "mh2/font.h"
#include "mh2/net_file_save.h"
#include "mh2/net_mode.h"

#pragma optimization_level 4

s32 strcmp(const char *a, const char *b);
s8 Kbd_Run(char *text, s16 held, s16 pressed);
void Chat_OpenKbd(s32 flags, u8 layout, u16 maxChars, void *text);
void Kbd_SetPos(s32 posY, f32 posX);
u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
void *memset(void *dst, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);

void DlgBackImg_DrawAll(void);

void DlgBackImg_Create(s32 mode);

void DlgBackImg_Update(BrowserObj *obj);

void DlgBackImg_Draw(BrowserObj *obj);

void DlgPage_DrawAll(void);

void DlgPage_Create(s32 mode);

void DlgPage_Update(BrowserObj *obj);

void DlgPage_Draw(BrowserObj *obj);

void DlgVScroll_DrawAll(void);

void DlgVScroll_Create(s32 mode);

void DlgVScroll_Update(BrowserObj *obj);

void DlgVScroll_Draw(BrowserObj *obj);

void DlgHScroll_DrawAll(void);

void DlgHScroll_Create(s32 mode);

void DlgHScroll_Update(BrowserObj *obj);

void DlgHScroll_Draw(BrowserObj *obj);

void DlgStatus_DrawAll(void);

void DlgStatus_Create(s32 mode);

void DlgStatus_Update(BrowserObj *obj);

void DlgStatus_Draw(BrowserObj *obj);

void DlgMenu_DrawAll(void);

void DlgMenu_Create(s32 mode);

void DlgMenu_Update(BrowserObj *obj);

void DlgMenu_Draw(BrowserObj *obj);

void Browser_OpenKeyboard(char *text, s16 max, s32 mode);

char *Browser_RunKeyboard(void);

void DlgInput_DrawAll(void);

void DlgInput_Create(s32 mode);

void DlgInput_Update(BrowserObj *obj);

void DlgInput_Draw(BrowserObj *obj);


/* Draws layer 8's objects: the pointer. */
// src: MH2 0x0072ED80
// src: MH1 0x005E4C80
void DlgPointer_DrawAll(void) {
    PageObj_DrawLayer(BLAYER_POINTER);
}

void DlgPointer_Create(s32 mode);

void DlgPointer_Update(BrowserObj *obj);

void DlgPointer_Draw(BrowserObj *obj);


/* Draws layer 6's objects: the dialog box. */
// src: MH2 0x0072F660
// src: MH1 0x005E54A0
void DlgBox_DrawAll(void) {
    PageObj_DrawLayer(BLAYER_BOX);
}

void DlgBox_Create(s32 mode);

void DlgBox_Update(BrowserObj *obj);

void DlgBox_Draw(BrowserObj *obj);

#pragma explicit_zero_data on
extern const char gEmptyPassword[1];
#pragma explicit_zero_data reset

void Browser_KeepLogin(void);

void Browser_SaveLogin(void);

void Browser_SetErrorState(s32 kind);

void Browser_EmptyHook(void);

// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_dialog_box.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */

#include "mh2/common.h"
#include "mh2/lobby_menu.h"
#include "mh2/texture.h"
#include "mh2/render_state.h"
#include "mh2/lobby_text.h"
#include "mh2/em.h"
#include "mh2/lobby_net.h"
#include "mh2/lobby_globals.h"
#include "mh2/pad.h"
#include "mh2/browser.h"
#include "mh2/lobby_labels.h"
#include "mh2/bgm.h"
#include "mh2/sprite_queue.h"
#include "mh2/net_mode.h"
#include "mh2/lobby_dialog_box.h"
#include "mh2/draw_helpers.h"
#include "mh2/font.h"
#include "mh2/game_util.h"
#include "mh2/item_shop.h"
#include "mh2/lobby_queries.h"
#include "mh2/lobby_town.h"
#include "mh2/lobby_village.h"
#include "mh2/menu_widgets.h"
#include "mh2/name_tags.h"
#include "mh2/libc.h"

void Win_Draw(s16, s16, s16, s16, s32, s32, s32);

void LobbyHelp_Reset(void);
extern LobbyMenu *gLobbyMenu;
extern char *gLobbyTitleText;
extern s8 gLobbyDialogChoice;
extern u8 gMenuInputLock;
extern s16 gLobbyDialogGrow;
extern char gLobbyDialogMemberId[8];
extern char gLobbyDialogMemberName[17];
extern s32 gMsgWinTimer;
extern s32 gMsgWinSubTimer;
extern s16 gMsgWinX;
extern s16 gMsgWinY;
extern s16 gMsgWinW;
extern s32 gLobbyDialogMsg;
extern u8 gLobbyDialogOpen;
void Text_PrintCodes(s16 max, const char *fmt, ...);
extern s32 gLobbyDialogWaitText;
extern s32 gLobbyDialogCountdown;
extern s16 gLobbyDialogW;
extern s16 gLobbyDialogH;
extern u8 gLobbyDialogKind;
extern char *gMsgWinText;
extern void (*gLobbyConnSteps[])(void);

#define SCREEN_CENTER_X 320

#define SCREEN_CENTER_Y 224

#define DIALOG_FRAME_COLOR 0xBDB59F6C   /* the windows' frame (Win_Draw), the underlines */

#define DIALOG_FILL_COLOR 0x404020      /* the message box's fill */
#define CHOICE_BAR_COLOR 0xB0008000     /* the bar under the chosen answer (Menu_DrawGlowBar) */
#define CHOICE_ON_COLOR 0x807F5230      /* the chosen answer's text */
#define CHOICE_OFF_COLOR 0x80404040     /* the other answer's text */
#define TEXT_WHITE 0x807F7F7F
#define DIALOG_STATE_SIZE 60        /* the dialog's state, from gLobbyDialogMsg on (LobbyDialog_Clear) */
#define DIALOG_GROW_FRAMES 3        /* the box's opening (LobbyDialog_Grow) */
#define DIALOG_LARGE_W 500          /* the box of a waiting text or a countdown */
#define DIALOG_LARGE_H 380
#define DIALOG_LINE_H 20            /* a line of text */
#define DIALOG_MARGIN 60            /* the box's size beyond its text */
#define DIALOG_BLINK_PERIOD 40      /* frames: gLobbyDialogBlink's cycle */

#define TEXT_YES (gLobbyLabelTexts[LOBBY_LABEL_YES])

#define TEXT_NO (gLobbyNoSaveTexts[LOBBY_NO_SAVE_NO])
#define TEXT_SAVE (gLobbyNoSaveTexts[LOBBY_NO_SAVE_SAVE])
#define TEXT_QUIT_NO_SAVE (gLobbyButtonTexts[LOBBY_BUTTON_QUIT_NO_SAVE])
#define TEXT_BACK (gLobbyButtonTexts[LOBBY_BUTTON_BACK])
#define TEXT_NAME_LABEL (gLobbyHelpTexts[LOBBY_HELP_NAME_LABEL])
#define TEXT_ID_LABEL (gLobbyLabelTexts[LOBBY_LABEL_ID])

extern char *gTextNoneNow;

void LobbyDialog_OpenWait(void *text);

void LobbyDialog_OpenCountdown(void *text, s32 countdown);

void Menu_SetYesNo(s8 choice);

s32 LobbyDialog_Clear(void);

void LobbyDialog_Grow(void);


/* The frames left of the box's opening; negative once it is open. */
// src: MH2 0x007B18A0
s16 LobbyDialog_GetGrow(void) {
    return gLobbyDialogGrow;
}

void LobbyDialog_SetMember(void *id, void *name);

void LobbyDialog_ClearMember(void);

extern char *gLobbyDialogText;
extern s16 gLobbyDialogSpare;
extern u16 gLobbyDialogBlink;
extern s16 gLobbyDialogX;
extern s16 gLobbyDialogY;
extern s8 gLobbyDialogLines;
extern s8 gLobbyDialogNoLine;
s32 Text_DisplayLength(char *s);

void LobbyText_Open(s32 msg);

void LobbyTitle_Set(s32 idx);

void LobbyHelp_Reset(void);

void LobbyHelp_Set(s32 i);

void LobbyHelp_SetText(void *text);

void LobbyHelp_SetBox(s16 x, s16 y, s16 w);

void LobbyDialog_DrawWin(s16 x, s16 y, s16 w, s16 height, s32 fillColor);

extern u32 gMsgBoxGradient[4];
void Tex_Bind(s32 a);
void Gfx_SetTexFilter(s32 a);
void Text_DrawShadow(s16 x, s16 y, s16 c1, s16 c2, char *s);
void Text_PrintfColored(char *fmt, ...);
void Text_Printf(const char *fmt, ...);

typedef struct LobbyMsgKind {
    u8 kind;
} LobbyMsgKind;
#define MSG_KIND (((LobbyMsgKind *)&gLobbyDialogKind)->kind)

void LobbyDialog_Draw(void);

void LobbyDialog_DrawMember(void);

void LobbyTitle_Draw(void);

void LobbyHelp_Draw(void);

extern s32 gTownMode;

void LobbyMenu_DrawNameId(s16 y, char *name, char *id);

void LobbyDialog_ShowConnMsg(s32 stage);

extern u32 gMsgBoxGradient[4];

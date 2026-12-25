/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > dialogs > opening_and_running.c */
/* NETWK.BIN: the lobby browser's dialog boxes (the small boxes that ask the player something over a page): running the
   open one each frame, opening one for what a page is to the game, and closing it.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/dialog_steps.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ak.c, src/lobby/f/lb_z61.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Dialog run steps (BrowserSub.dlgStep; the table is gDialogRunSteps):
     0 reset_pointer_and_dialog (browser_steps/page_steps.c)
     1 Dialog_RunStep (dialog_steps.c; it runs the step of the dialog's mode)
     2 Dialog_EmptyStep (browser_steps/changing_step.c)
   BsCsMain runs the current one; Browser_OpenDialog and Dialog_Close start and end a dialog.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "cri/string_2.h"
#include "opening_and_running_decls.h"

extern void (*gDialogRunSteps[])(void);

/* Runs the dialogs' current step (gBrowserSub->dlgStep, from the table above). Runs every frame while the browser shows
   a page (BsNormalMode).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00739070
void BsCsMain(void) {
    gDialogRunSteps[gBrowserSub->dlgStep]();
}

/* Closes the dialog box with the sound of the player's answer (1 yes: the confirm sound; 0 no: the cancel sound) and
   gives the controller back to the page. Runs when the player answers a dialog (Dialog_Ok and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_Close(s32 yes) {
    switch ((u8)yes) {
    case 0:
        Lobby_PlayCancelSound();
        break;
    case 1:
        play_confirm_sound();
        break;
    }
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
    gBrowserWork->dlgBoxKind = BDLG_KIND_NONE;
}

/* Keeps the login ID a sign-up page gives in its comment (MH2's Form_SetLoginId, without the second copy). Runs when
   the page reader meets that comment (Html_Comment).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Form_SetLoginId(u8 *id) {
    strcpy(gBrowserState->formLoginId, (char *)id);
    /* match: the byte read stays only with a return after the test. */
    if (id != 0 && id[0] == 0) {
        return;
    }
}

/* Opens the dialog box of a kind (BDLG_KIND_*) with the choice cursor on choice cursor, and hides the pointer (MH2's
   Browser_OpenDialog).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_OpenDialog(s8 kind, s8 cursor) {
    gBrowserWork->dlgBoxKind = kind;
    gBrowserWork->dlgPointerState = BDLG_POINTER_HIDDEN;
    gBrowserSub->dlgCursor = cursor;
    gBrowserSub->dlgMode = BDLG_MODE_CHOICE;
}

/* Keeps what the page is to the game (a page of the online service's account pages says it in its text) and opens the
   dialog it asks for. Runs when the page reader meets that mark (Html_Parse).
     top page, password form: notes that the player came from there.
     menu: when the player came from the top page with a login ID other than the one kept, the message box.
     sign-up top: with a login ID kept and the player come from the top, the yes/no box (cursor on choice 2).
     sign-up done, password changed: the message box.
     the MMBB_KEICAN page: the box that clears the kept login.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_SetKind(s8 kind) {
    gBrowserState->pageKind = kind;
    switch (kind) {
    case PAGE_KIND_TOP:
        gBrowserState->fromTop = 1;
        break;
    case PAGE_KIND_MENU:
        gBrowserState->menuReached = 1;
        if (gBrowserState->fromTop != 0) {
            if (strcmp((char *)gBrowserState->loginId, gBrowserState->formLoginId) != 0) {
                Browser_OpenDialog(BDLG_KIND_MESSAGE, 1);
                break;
            }
            gBrowserState->fromTop = 0;
        }
        break;
    case PAGE_KIND_SIGNUP_TOP:
        if (gBrowserState->loginId[0] != 0) {
            u8 *fromTop = &gBrowserState->fromTop;

            if (*fromTop != 0) {
                *fromTop = 0;
                Browser_OpenDialog(BDLG_KIND_YES_NO, 2);
            }
        }
        break;
    case PAGE_KIND_SIGNUP_DONE:
        gBrowserState->menuReached = 1;
        Browser_OpenDialog(BDLG_KIND_MESSAGE, 1);
        gBrowserState->fromTop = 0;
        break;
    case PAGE_KIND_PASSWORD_FORM:
        gBrowserState->fromTop = 1;
        break;
    case PAGE_KIND_PASSWORD_DONE:
        Browser_OpenDialog(BDLG_KIND_MESSAGE, 1);
        gBrowserState->fromTop = 0;
        break;
    case PAGE_KIND_MMBB_KEICAN:
        Browser_OpenDialog(BDLG_KIND_CLEAR_LOGIN, 1);
        break;
    case PAGE_KIND_SIGNUP_FORM:
    case PAGE_KIND_LOGIN_DONE:
    case PAGE_KIND_MMBB_CANCAN:
        break;
    }
}

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > dialogs > dialog_steps.c */
/* NETWK.BIN: what a lobby web page does with the pad and keys each frame, by the dialog open on it (a dialog is a box
   over the page: a menu, a question, a message). Dialog_RunStep runs one step a frame, picked by the dialog mode
   (BrowserSub.dlgMode: which kind of dialog is open now).
   The steps move the focus and click, answer a box's question, open the soft keyboard (the on-screen keyboard), save
   the login, leave the browser or put up the network error.

   Dialog modes (BrowserSub.dlgMode, BDLG_MODE_*; the table is gDialogModeSteps):
       0 Dialog_PageStep (here)             1 Dialog_InputStep (here)        2 QuitMenu_ReadInput (the page's menu)
       3 Dialog_ChoiceStep (here)           4 Dialog_SaveLogin (here)        5 BsCsMove05_CapRegist (here)
       6 Dialog_Ok (here)                   7 QuitPage_Run (the leave dialog, here)
       8 Dialog_NoStep (here)
   The rest are called by these.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "browser_calls.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "keyboard.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "dialog_steps_decls.h"
#include "watching_the_connection_decls.h"


void To_ReqCancelWait(s32);

/* the confirm and cancel buttons of the pad, and the Enter and Escape keys of a USB keyboard */
#define PAGE_CONFIRM() ((gBrowserWork->padPressed & BROWSER_PAD_CONFIRM) || lpSKey->usbKey == USB_KEY_ENTER)
#define PAGE_CANCEL() ((gBrowserWork->padPressed & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_ESCAPE)
extern void (*gDialogModeSteps[])(void);
#ifdef VERSION_F2
/* start or Esc on a page with the menu and the pointer, no list open, the page in */
#define PAGE_MENU_PRESSED(flags, page) \
    (((flags & PAGE_STYLE_CANCEL) >> 5) != 0 && (flags & PAGE_STYLE_POINTER) && gBrowserSub->listCount == 0 && \
     ((gBrowserWork->padPressed & BROWSER_PAD_START) || lpSKey->usbKey == USB_KEY_ESCAPE) && \
     page == PAGE_LOAD_DONE && gBrowserState->plain == 0)
/* the reload button or F5, on a page with the reload style */
#define PAGE_RELOAD_PRESSED(flags) \
    (((flags & PAGE_STYLE_RELOAD) >> 6) != 0 && \
     ((gBrowserWork->padPressed & BROWSER_PAD_RELOAD) || lpSKey->usbKey == USB_KEY_F5))
#else
/* start or Esc on a page with the menu and the pointer, the page in and laid out (BrowserState.itemsReady,
   which AppendWork sets) */
#define PAGE_MENU_PRESSED(flags, page) \
    (((flags & PAGE_STYLE_CANCEL) >> 5) != 0 && (flags & PAGE_STYLE_POINTER) && \
     ((gBrowserWork->padPressed & BROWSER_PAD_START) || lpSKey->usbKey == USB_KEY_ESCAPE) && \
     page == PAGE_LOAD_DONE && gBrowserState->plain == 0 && gBrowserState->itemsReady != 0)
/* the reload button on a page with the reload style, or F5 on any page */
#define PAGE_RELOAD_PRESSED(flags) \
    ((((flags & PAGE_STYLE_RELOAD) >> 6) != 0 && (gBrowserWork->padPressed & BROWSER_PAD_RELOAD)) || \
     lpSKey->usbKey == USB_KEY_F5)
#endif

/* match: optimization level 4, as MH2's dialog_steps.c (Dialog_PageStep matches only so; the rest match at 3 and 4) */
#pragma optimization_level 4

/* No dialog is open: the page itself takes the pad and keys. Runs every frame while a lobby web page is up with no box
   over it; you see the pointer move, links open, and the page go back, forward or reload. Name: from Monster Hunter 2's
   decomp.
     Step map:
     1  wait: nothing in the last 3 frames (a tenth of a second) before the page's timed reload, nothing while the
        page is read; only the pointer while the page is asked for, or while the browser is showing the page again or
        moving in the history (its page step at "show again", PAGE_STEP_RESHOW, or later)
     2  start or Esc opens the page's menu of three (cursor on "close")
     3  the reload button or F5 reloads the page (not one of the game's own pages)
     4  the forward button goes forward in the history
     5  cancel, Backspace or Esc: follow the page's own back link (its message), leave the browser on the cancel link,
        or go back in the history; on a page without the back style, put the pointer on the page's back button
        instead
     6  confirm or Enter clicks; then the pointer, the scroll bars, the focus and the scrolling follow the pad
   The page's style marks say which of the back, reload and forward buttons it takes (Page_SetStyle sets them). While
   the page's style wait runs (styleWait: the first 30 frames, 1 second, after the page set its look) the buttons do
   nothing. A page still loading its images cannot jump at once: it first waits for those requests to stop
   (To_ReqCancelWait, "go to the wait for the requests to end", with the step to do next), then does the move.

   How the games differ: File 2 keeps the menu and the scrolling out while a list is open, needs no laid-out page for
   the menu, and takes F5 only on a page with the reload style (File 1 takes it on any page).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Dialog_PageStep (mh2-decomp, CC0): src/lobby/dialog_steps.c
void Dialog_PageStep(void) {
    u16 i;
    s32 flags;
    BrowserObj *obj;
    u8 page;

    /* Step 1: nothing in the last 3 frames before the page's timed reload. */
    if (gBrowserWork->refreshTimer > 0 && gBrowserWork->refreshTimer < 4) {
        return;
    }
    page = gBrowserState->page;
    /* By where the page is in its load: no page, nothing; asked for, only the pointer; images loading, go on unless the
       page is still being set up; parsing, nothing. */
    switch (page) {
    case PAGE_LOAD_NONE:
        return;
    case PAGE_LOAD_REQUESTED:
        Page_Navigate();
        Page_Clamp();
        return;
    case PAGE_LOAD_IMAGES:
        if (gBrowserState->initMode != 0) {
            return;
        }
        break;
    case PAGE_LOAD_DONE:
        break;
    case PAGE_LOAD_PARSING:
    case PAGE_LOAD_PARSING_ON:
    case PAGE_LOAD_PARSED:
        return;
    }
    /* The page is being shown again or moved in the history: only the pointer. */
    if (gBrowserState->step >= PAGE_STEP_RESHOW) {
        Page_Navigate();
        Page_Clamp();
        return;
    }
    flags = gBrowserState->style;
    /* Step 2: start or Esc opens the page's menu, with the cursor on "close" and the pointer hidden. */
    if (PAGE_MENU_PRESSED(flags, page)) {
        play_confirm_sound();
        gBrowserWork->dlgMenuState = BDLG_MENU_SHOWN;
        gBrowserSub->dlgMode = BDLG_MODE_MENU;
        gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
        gBrowserSub->dlgCursor = BMENU_CLOSE;
        gBrowserSub->listCount = 0;
        gBrowserSub->activeObj = 0;
        gBrowserWork->dlgPointerState = BDLG_POINTER_HIDDEN;
        return;
    }
    /* Step 3: reload. Not while a style wait runs, not when the page may not be reloaded, and not on the game's own
       pages (their address starts with gOwnPagePrefix). */
    if (PAGE_RELOAD_PRESSED(flags)) {
        if (gBrowserState->styleWait != 0) {
            return;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {     /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        if (BsRouteReloadCheck() == 0) {
            return;
        }
        if (memcmp(BsRouteCurrent(), gOwnPagePrefix, strlen(gOwnPagePrefix)) == 0) {
            return;
        }
        page = gBrowserState->page;
        if (page == PAGE_LOAD_REQUESTED) {
            return;
        }
        if (page == PAGE_LOAD_DONE) {
            Page_ReloadOrShow();
            return;
        }
        if (page == PAGE_LOAD_IMAGES) {
            To_ReqCancelWait(PAGE_STEP_BACK);
            return;
        }
    }
    /* Step 4: the forward button, on a page with the forward style. */
    if (((gBrowserState->style & PAGE_STYLE_FORWARD) >> 4) != 0 && (gBrowserWork->padPressed & BROWSER_PAD_FORWARD)) {
        if (gBrowserState->styleWait != 0) {
            return;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {     /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        if (page == PAGE_LOAD_REQUESTED) {
            return;
        }
        if (page == PAGE_LOAD_DONE) {
            historyForward();
            return;
        }
        if (page == PAGE_LOAD_IMAGES) {
            if (BsRouteForwardCheck() == 0) {
                return;
            }
            To_ReqCancelWait(PAGE_STEP_HISTORY);
            gBrowserState->histDir = BHIST_FORWARD;
            return;
        }
    }
    /* Step 5: cancel, Backspace or Esc on a page with the back style. */
    flags = (gBrowserState->style & PAGE_STYLE_BACK) >> 3;
    if (flags != 0 && ((gBrowserWork->padPressed & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_BACKSPACE ||
                       lpSKey->usbKey == USB_KEY_ESCAPE)) {
        if (gBrowserState->styleWait != 0) {
            return;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {     /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        /* The page names its own back link (msg): the cancel link leaves the browser, telling the screen that opened
           it the player cancelled (end type 2, bs_end_type); any other address is opened. */
        if (strlen(gBrowserState->msg) != 0) {
            if (gBrowserState->page == PAGE_LOAD_REQUESTED) {
                return;
            }
            Lobby_PlayCancelSound();
            if (memcmp(gBrowserState->msg, gPageCancelLink, strlen(gPageCancelLink)) == 0) {
                if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                    To_ReqCancelWait(PAGE_STEP_CANCEL);
                    return;
                }
                bs_end_type = 2;
                To_QuitMain_Init(0);
                return;
            }
            SetNextURL(gBrowserState->msg);
            gBrowserSub->activeObj = 0;
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_RELOAD);
                return;
            }
            Browser_ResetToModeOne();
        } else {
            /* No back link: go back in the history. */
            if (gBrowserState->page == PAGE_LOAD_REQUESTED) {
                return;
            }
            Lobby_PlayCancelSound();
            if (gBrowserState->page == PAGE_LOAD_DONE) {
                historyBack();
                return;
            }
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                if (BrowserHist_CanBack() == 0) {
                    return;
                }
                To_ReqCancelWait(PAGE_STEP_HISTORY);
                gBrowserState->histDir = BHIST_BACK;
                return;
            }
        }
    /* Without the back style: when the page's message is "FOCUS_BACK_LINK" (gPageFocusBackKey), cancel puts the
       pointer in the middle of the page's back button: a picture with links on it whose area carries the back mark
       (16 in its field). */
    } else if (flags == 0 &&
               ((gBrowserWork->padPressed & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_BACKSPACE ||
                lpSKey->usbKey == USB_KEY_ESCAPE) &&
               strlen(gBrowserState->msg) != 0) {
        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
            obj = (BrowserObj *)gBrowserWork->pageObj[i];
            if (obj == NULL || !obj->active) {
                break;
            }
            if (obj->kind == PAGE_OBJ_IMAGE && obj->active == PAGE_IMG_MAP && ((obj->field & 0x10) >> 4) == 1 &&
                strcmp(gBrowserState->msg, gPageFocusBackKey) == 0) {
                gBrowserWork->focus = i;
                obj = (BrowserObj *)gBrowserWork->pageObj[i];
                gBrowserSub->cursorX = obj->x + obj->w / 2.0f - (f32)gBrowserState->x;
                obj = (BrowserObj *)gBrowserWork->pageObj[i];
                gBrowserSub->cursorY = obj->y + obj->h / 2.0f - (f32)gBrowserState->y;
                Page_PointAt();
                Lobby_PlayCancelSound();
                return;
            }
        }
    }
    /* Step 6: confirm or Enter clicks what the pointer is on. */
    if (gBrowserState->page >= PAGE_LOAD_IMAGES) {
        if ((gBrowserWork->padPressed & BROWSER_PAD_CONFIRM) || lpSKey->usbKey == USB_KEY_ENTER) {
            Page_Click();
        }
    }
    /* Confirm on a scroll bar's arrow scrolls; held confirm drags a bar; without confirm the pointer or focus moves. */
    if (gBrowserWork->padPressed & BROWSER_PAD_CONFIRM) {
        Page_PointerScroll();
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_CONFIRM) {
        Page_DragScroll();
    }
    if (!(gBrowserWork->padPressed & BROWSER_PAD_CONFIRM)) {
        Page_Navigate();
    }
#ifdef VERSION_F2
    if (gBrowserSub->listCount == 0) {
        Page_ScrollInput();
    }
#else
    Page_ScrollInput();
#endif
    /* Keep the view inside the page, and point at what is under the pointer. */
    Page_Clamp();
    if (gBrowserSub->activeObj == 0) {
        Page_PointAt();
    }
}

/* A box with choices on a line each (BDLG_MODE_CHOICE). Runs every frame while one is up; you see the cursor move and
   the box act on confirm. The boxes, by the box kind in the code: the question after a login (BDLG_KIND_MESSAGE: keep
   the ID and password, keep the ID, keep nothing), yes or no at sign-up (BDLG_KIND_YES_NO), and whether to clear the
   kept login (BDLG_KIND_CLEAR_LOGIN). Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Dialog_ChoiceStep (mh2-decomp, CC0): src/lobby/dialog_steps.c
void Dialog_ChoiceStep(void) {
    /* The stick's step for each of its 16 directions: -1 (up: 0 to 3 and 13 to 15), 0 (sideways: 4 and 12) or +1
       (down: 5 to 11). */
    StickSteps dirs = D_005E1A40;
    s8 max;
    s8 sel;
    u16 pad;
    u16 padCursor;
    u8 k;

    /* How many lines the box has: 3 for the login question, else 2. */
    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_MESSAGE:
        /* The login question: confirm keeps the ID and password (line 1), the ID (2), or nothing (3, the box just
           closes). The answer, with the page's kind, goes to the save step (Dialog_SaveLogin). */
        max = 3;
        break;
    case BDLG_KIND_YES_NO:
        /* Yes or no at sign-up: yes keeps the ID; no (or cancel) keeps nothing and goes back a page (a page still
           loading its images first waits for its requests to stop). */
        max = 2;
        break;
    case BDLG_KIND_CLEAR_LOGIN:
        /* Clear the kept login: line 1 clears it and saves; line 2 keeps it and closes the box. Without confirm it runs
           on into the cursor moves below. */
        max = 2;
        break;
    default:
        max = 2;
        break;
    }
    gBrowserWork->loginSave = 0;
    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_MESSAGE:
        if (PAGE_CONFIRM()) {
            play_confirm_sound();
            switch (gBrowserSub->dlgCursor) {
            case 1:
                gBrowserWork->loginSave = LOGIN_KEEP_ID_PASSWORD;
                break;
            case 2:
                gBrowserWork->loginSave = LOGIN_KEEP_ID;
                break;
            case 3:
                gBrowserWork->loginSave = LOGIN_KEEP_NONE;
                Dialog_ResetBoxState();
                return;
            }
            gBrowserWork->loginSave += (s8)(gBrowserState->pageKind * 10);
            gBrowserWork->errorKind = 0;
            gBrowserSub->dlgMode = BDLG_MODE_SAVE_LOGIN;
            gBrowserWork->keepLoginStep = 0;
            return;
        }
        goto move;
    case BDLG_KIND_YES_NO:
        pad = gBrowserWork->padPressed;
        if ((pad & BROWSER_PAD_CONFIRM) || lpSKey->usbKey == USB_KEY_ENTER) {
            play_confirm_sound();
            Dialog_ResetBoxState();
            switch (gBrowserSub->dlgCursor) {
            case 1:
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_SIGNUP_TOP, LOGIN_KEEP_ID);
                break;
            case 2:
                if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                    gBrowserState->styleWait = 0;
                    To_ReqCancelWait(PAGE_STEP_HISTORY);
                    gBrowserState->histDir = BHIST_BACK;
                    return;
                }
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_SIGNUP_TOP, LOGIN_KEEP_NONE);
                historyBack();
                break;
            }
            return;
        }
        if ((pad & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_ESCAPE) {
            Lobby_PlayCancelSound();
            Dialog_ResetBoxState();
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                gBrowserState->styleWait = 0;
                To_ReqCancelWait(PAGE_STEP_HISTORY);
                gBrowserState->histDir = BHIST_BACK;
                return;
            }
            gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_SIGNUP_TOP, LOGIN_KEEP_NONE);
            historyBack();
            return;
        }
        goto move;
    case BDLG_KIND_CLEAR_LOGIN:
        if (PAGE_CONFIRM()) {
            play_confirm_sound();
            switch (gBrowserSub->dlgCursor) {
            case 1:
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_MMBB_KEICAN, LOGIN_CLEAR);
                gBrowserWork->errorKind = 0;
                gBrowserSub->dlgMode = BDLG_MODE_SAVE_LOGIN;
                gBrowserWork->keepLoginStep = 0;
                break;
            case 2:
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_MMBB_KEICAN, LOGIN_KEEP_NONE);
                Dialog_ResetBoxState();
                break;
            }
            return;
        }
    default:
    /* Move the cursor: the stick (at once, then every 8 frames, about a quarter of a second, while held; the step
       table above gives the step for its direction), else the pad's up and down, else the up and down arrow keys.
       Nothing pressed: the stick counts as let go. */
    move:
        sel = gBrowserSub->dlgCursor;
        if (gBrowserWork->stickTilt != 0) {
            if (gBrowserWork->stickReleased == 1) {
                gBrowserWork->stickFirst = 1;
            } else {
                gBrowserWork->stickFirst = 0;
            }
            gBrowserWork->stickReleased = 0;
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || gBrowserWork->stickFirst != 0) {
                sel += dirs.v[gBrowserWork->stickDir];
                gBrowserSub->stickRepeat = 0;
            } else {
                return;
            }
        } else {
            padCursor = gBrowserWork->padPressed;
            if ((padCursor & BROWSER_PAD_UP) || (padCursor & BROWSER_PAD_DOWN)) {
                if (padCursor & BROWSER_PAD_UP) {
                    sel--;
                }
                if (padCursor & BROWSER_PAD_DOWN) {
                    sel++;
                }
            } else {
                k = lpSKey->usbKey;
                if (k == USB_KEY_UP || k == USB_KEY_DOWN) {
                    if (k == USB_KEY_UP) {
                        sel--;
                    }
                    if (k == USB_KEY_DOWN) {
                        sel++;
                    }
                } else {
                    gBrowserWork->stickReleased = 1;
                    gBrowserSub->stickRepeat = 0;
                    return;
                }
            }
        }
        /* The cursor stops at the first and last lines (no wrapping); the cursor sound plays when it stays inside. */
        if (sel <= 0) {
            sel = 1;
        } else if (sel > max) {
            sel = max;
        } else {
            play_cursor_sound();
        }
        gBrowserSub->dlgCursor = sel;
        break;
    }
}

/* Keeps the soft keyboard (the on-screen keyboard) marked open while the player types in a page's text box. Runs every
   frame of that dialog mode, which a click on a text box starts. Name: from Monster Hunter 2's decomp (it does what
   MH2's Dialog_InputStep does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_InputStep(void) {
    gBrowserWork->dlgInputState = BDLG_INPUT_OPEN;
}

/* Closes the page's menu of three: the page gets the pad again and the pointer shows. Name: worked out from what it
   does.
   Runs when the player closes the page's menu.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_CloseMenu(void) {
    gBrowserWork->dlgMenuState = BDLG_MENU_HIDDEN;
    gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
}

/* Closes a box: no box kind, the pointer shows and the page gets the pad again. It also clears the "came from the
   portal's top page" mark (fromTop), which lasts only until the first box after the top page. Runs when a box's
   answer is taken.
   Name: from Monster Hunter 2's decomp (it does what MH2's Dialog_ResetBoxState does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_ResetBoxState(void) {
    gBrowserState->fromTop = 0;
    gBrowserWork->dlgBoxKind = BDLG_KIND_NONE;
    gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
}

/* Saves the changed login to the memory card after the player answered the login question. The save takes several
   frames: each frame Account_SaveChanged does its next step (its keepLoginStep: prepare, write, check the answer).
   Name: from Monster Hunter 2's decomp (it does what MH2's Dialog_SaveLogin does).
   Runs every frame of that save.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_SaveLogin(void) {
    Account_SaveChanged();
}

/* A box with two choices at the end of registration. Runs every frame while it is up. Line 1 keeps the edited personal
   data (464 bytes) and leaves the browser (a page still loading its images first waits for its requests to stop);
   line 2, or cancel, closes the box. Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsCsMove05_CapRegist(void) {
    List_MoveCursor(2);
    if (PAGE_CONFIRM()) {
        switch (gBrowserSub->dlgCursor) {
        case 1:
            memcpy(gPersonalData, gPersonalDataEdit, 0x1D0);
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_GAME_MENU);
                return;
            }
            play_confirm_sound();
            bs_end_type = 1;
            To_QuitMain_Init(0);
            return;
        case 2:
            Dialog_Close(0);
            break;
        }
    }
    if (PAGE_CANCEL()) {
        Dialog_Close(0);
    }
}

/* A box with nothing to choose: confirm or cancel closes it. Runs every frame while it is up. Name: from Monster Hunter
   2's decomp (it does what MH2's Dialog_Ok does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_Ok(void) {
    if (PAGE_CONFIRM()) {
        Dialog_Close(1);
    }
    if (PAGE_CANCEL()) {
        Dialog_Close(0);
    }
}

/* The leave dialog (box kind 11, BDLG_KIND_EXIT). Runs every frame while it is up; confirm leaves the browser. Name:
   worked out from what it does.

   How the games differ: File 2 first sets its try-again mark (the first step below). While it is set, the browser
   on leaving opens the account page again and answers "try again" (-100) to the screen that opened it.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void QuitPage_Run(void) {
    u16 i;
    s32 n;
    NetBrowserWork *w;
    u8 *node;

    gBrowserWork->dlgBoxKind = 0xB;
#ifdef VERSION_F2
    /* File 2: when the browser is ending for a reason and not a network error, set the try-again mark (f2_D_0024B324);
       on the portal's top page the player picks it with the cursor (line 2 clears it). */
    if ((s8)gBrowserWork->endReason > 0 && gBrowserWork->netError == 0) {
        if (strcmp(gBrowserState->url, gPortalTopUrl) == 0) {
            List_MoveCursor(2);
            switch (gBrowserSub->dlgCursor) {
            case 1:
            default:
                f2_D_0024B324 = 1;
                break;
            case 2:
                f2_D_0024B324 = 0;
                break;
            }
        } else {
            f2_D_0024B324 = 1;
        }
    }
#endif
    /* Confirm: leave the browser. */
    if (PAGE_CONFIRM()) {
        play_confirm_sound();
        switch (gBrowserKeepAccount) {
        case 0:
            /* Not keeping the account pages (0 or 2): note the player chose to leave (end reason 2). On the portal's
               pages (top mode 0) only: if any picture of the page is still being asked for (a page object of kind 13,
               PAGE_OBJ_IMAGE, in load state 1, PAGE_IMG_REQUESTED), mark the page as loading its images (page state 8,
               PAGE_LOAD_IMAGES) and wait for the requests to stop, then take step 11 (PAGE_STEP_GAME_MENU: leave);
               else leave now. */
        case 2:
            gBrowserWork->endReason = 2;
            if (gBrowserTopMode == 0) {
                n = 0;
                w = gBrowserWork;
                for (i = 0; i < 500; i++) {
                    node = (u8 *)w->pageObj[i];
                    if (node == NULL || node[0] == 0) {
                        break;
                    }
                    if (node[2] == 0xD && node[5] == 1) {
                        n = (n + 1) & 0xFFFF;
                    }
                }
                if (n != 0) {
                    gBrowserState->page = 8;
                    To_ReqCancelWait(0xB);
                    return;
                }
            }
            bs_end_type = 0;
            To_QuitMain_Init(0);
            break;
        case 1:
            /* Keeping the account pages (1): leave. A page still loading its images (page state 8) stops the game here
               for good (the loop never ends). */
            if (gBrowserState->page == 8) {
                while (1) {
                }
            }
            To_QuitMain_Init(0);
#ifdef VERSION_F2
            return;
#else
            break;
#endif
        }
    }
}

/* The step for dialog mode 8: does nothing. Name: from Monster Hunter 2's decomp (it does what MH2's Dialog_NoStep
   does).
   Runs every frame while the dialog is in mode 8.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_NoStep(void) {
}

/* Notes that the account pages' texts are not to be kept (gBrowserKeepAccount 0). Called when the player follows a
   link (Link_Follow); the player sees nothing change.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Browser_ClearKeepAccount(void) {
    gBrowserKeepAccount = 0;
}

/* To_NetErrorDialog: To_ stands for web browser, go to step.
   Puts up the network error box (the leave dialog, dialog mode 7). Runs when the connection watch or a page request
   finds a network error. Name: from Monster Hunter 1's decomp; "To_" names in that decomp switch the browser to a
   step.

   How the games differ: File 2 also sends the browser to its step that shows the page and its dialogs (page step 5,
   PAGE_STEP_DIALOG), so the box is drawn.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void To_NetErrorDialog(void) {
    gBrowserSub->dlgMode = BDLG_MODE_EXIT;
#ifdef VERSION_F2
    gBrowserState->prevPage = 0;
    gBrowserState->mode = BMODE_RUN;
    gBrowserState->step = PAGE_STEP_DIALOG;
    gBrowserState->sub = 0;
#endif
    gBrowserWork->dlgBoxKind = BDLG_KIND_EXIT;
    gBrowserWork->dlgPointerState = BDLG_POINTER_HIDDEN;
}

/* Runs the step of the dialog now open: the dialog mode picks one function from the list at the top of this file
   (gDialogModeSteps). Runs every frame while a lobby web page is up. Name: from Monster Hunter 2's decomp (it does
   what MH2's Dialog_RunStep does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Dialog_RunStep(void) {
    gDialogModeSteps[gBrowserSub->dlgMode]();
}

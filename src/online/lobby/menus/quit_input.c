/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > quit_input.c */
/* NETWK.BIN: the lobby browser's quit menu's input: the player picks one of its three choices with the controller or a
   USB keyboard. The USB key numbers are the keyboard's standard codes: 0x28 Enter, 0x29 Escape, 0x51 down, 0x52 up.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "browser_calls.h"
#include "online_lobby_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "capcom/browser.h"
#include "web_pages.h"
#include "quit_input_decls.h"
#include "keyboard.h"



#define PRESSED (*(u16 *)((u8 *)gBrowserWork + 0x4F8A4))
#define HELD (*((u8 *)gBrowserWork + 0x4F8A8))
#define HELD_DIR (*((u8 *)gBrowserWork + 0x4F8A9))
#define REPEAT_TIMER (gBrowserSub->stickRepeat)
#define KEY (lpSKey->usbKey)

/* Reads the player's input on the quit menu, every frame while it is open (the dialog mode table gDialogModeSteps runs
   it). Cancel (the controller's button numbered 0x8000, or Escape) closes the menu and shows the web page's pointer
   (the hand the player moves over the page) again. Confirm (the button numbered 0x20, or Enter) takes the choice under
   the cursor: 1 back to the page (shown again or reloaded), 2 leave the browser, 3 just close the menu. Up and down
   move the cursor round the three choices; a held direction (the stick) moves it at once, then every 8th frame (about a
   quarter of a second at 30 a second). The cursor sound plays when it moves.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 src/lobby/dialog_steps.c Dialog_MenuStep (mh2-decomp, CC0): the shape of the direction tests
void QuitMenu_ReadInput(void) {
    NetQuitSteps steps = D_005E1A30;
    s8 choice;
    u8 i;
    s32 pad;
    u8 k;
    u8 *sel;

    /* Cancel: close the menu and show the page's pointer again. */
    if ((PRESSED & 0x8000) || KEY == 0x29) {
        Lobby_PlayCancelSound();
        gBrowserWork->dlgMenuState = 0;
        gBrowserSub->dlgMode = 0;
        gBrowserWork->dlgPointerState = 1;
    }
    /* Confirm: act on the choice (nothing while the page is in state 8). */
    if ((PRESSED & NET_PAD_OK) || KEY == 0x28) {
        play_confirm_sound();
        if (gBrowserState->page == 8) {
            return;
        }
        sel = &gBrowserSub->dlgCursor;
        for (i = 0; i < 3; i++) {
            if (i == *sel - 1) {
                switch (i) {
                case 0:
                    if (gBrowserState->styleWait != 0) {
                        return;
                    }
                    Dialog_CloseMenu();
                    Page_ReloadOrShow();
                    return;
                case 1:
                    bs_end_type = 0;
                    To_QuitMain_Init(0);
                    return;
                case 2:
                    Dialog_CloseMenu();
                    return;
                }
            }
        }
    }
    choice = gBrowserSub->dlgCursor;
    /* A held direction: move at once, then every 8 frames, by the direction's step (a small table: up one back, down
       one on). */
    if (HELD != 0) {
        if (gBrowserWork->stickReleased == 1) {
            gBrowserWork->stickFirst = 1;
        } else {
            gBrowserWork->stickFirst = 0;
        }
        gBrowserWork->stickReleased = 0;
        if (REPEAT_TIMER > 1000) {
            REPEAT_TIMER = 0;
        }
        if (++REPEAT_TIMER % 8 == 0 || gBrowserWork->stickFirst != 0) {
            choice += steps.step[HELD_DIR];
            REPEAT_TIMER = 0;
            gBrowserSub->dlgCursor = choice;
        } else {
            return;
        }
    } else {
        /* Otherwise up (pad bit 1, key 0x52) or down (pad bit 2, key 0x51); no direction resets the repeat. */
        pad = PRESSED;
        if ((pad & 1) || (pad & 2)) {
            if (pad & 1) {
                choice--;
            }
            if (pad & 2) {
                choice++;
            }
        } else {
            k = KEY;
            if (k == 0x52 || k == 0x51) {
                if (k == 0x52) {
                    choice--;
                }
                if (k == 0x51) {
                    choice++;
                }
            } else {
                gBrowserWork->stickReleased = 1;
                REPEAT_TIMER = 0;
                return;
            }
        }
    }
    /* Round the three choices: before 1 is 3, after 3 is 1. */
    if (choice <= 0) {
        choice = 3;
    }
    if (choice > 3) {
        choice = 1;
    }
    play_cursor_sound();
    gBrowserSub->dlgCursor = choice;
}

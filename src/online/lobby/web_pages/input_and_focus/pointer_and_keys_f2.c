/* FILE 2 ONLY | online > lobby > web pages > input and focus > pointer_and_keys_f2.c */
/* NETWK.BIN, File 2: a web page's open select list (a box of choices that drops down from a field), and a check of the
   keyboard and pad. close_open_select_list closes the list; Select_Down and Select_Up move its cursor a row
   (DROPLIST_ROW_H pixels); check_pointer_move_allowed says whether the stick may move the pointer now. Places are
   pixels, measured from the top-left of the part of the page in view.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/browser.h"
#include "keyboard.h"
#include "netwk_browser.h"
#include "lobby_talking_to_the_server_decls.h"

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])



/* Closes the open select list: puts the pointer 10 pixels below the top of the list's field and plays the cancel sound.
   Runs from the page's click and move steps (Page_Click, Page_Navigate).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void close_open_select_list(void) {
    gBrowserSub->cursorY =
        10.0f + (((BrowserObj *)gBrowserWork->pageObj[gBrowserSub->activeObj])->y - (f32)gBrowserState->y);
    gBrowserSub->listCount = 0;
    gBrowserSub->activeObj = 0;
    Lobby_PlayCancelSound();
}

/* Moves the open list's cursor down a row. At the last row shown, a list of more than 10 choices (DROPLIST_ROWS)
   scrolls instead (listTop is the first choice shown). The list opens below its field, or above it when listUp is set.
   The cursor sound plays when something moved. Runs from the page's move step (Page_Navigate).
   Name: from Monster Hunter 2's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 Select_Down (mh2-decomp, CC0): src/lobby/page_focus.c
void Select_Down(void) {
    gBrowserSub->cursorX = 10.0f + (PAGE_OBJ(gBrowserSub->activeObj)->x - gBrowserState->x);
    /* The list opens above its field: move down until the field, then scroll. */
    if (gBrowserSub->listUp != 0) {
        if (gBrowserSub->cursorY <= PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y - DROPLIST_ROW_H) {
            gBrowserSub->cursorY += DROPLIST_ROW_H;
        } else {
            if (gBrowserSub->listCount <= DROPLIST_ROWS) {
                return;
            }
            if (gBrowserSub->listTop > gBrowserSub->listCount - DROPLIST_ROWS) {
                return;
            }
            gBrowserSub->listTop++;
        }
    } else if (gBrowserSub->listCount < DROPLIST_ROWS + 1) {
        /* Below, and short enough to show whole: move down to the last choice. */
        if (gBrowserSub->cursorY < 20.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y) +
                                       (gBrowserSub->listCount - 1) * DROPLIST_ROW_H) {
            gBrowserSub->cursorY += DROPLIST_ROW_H;
        } else {
            return;
        }
    } else {
        /* Below and long: move down to the last row shown (162 pixels under the first), then scroll. */
        if (gBrowserSub->cursorY < 162.0f + (20.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y))) {
            gBrowserSub->cursorY += DROPLIST_ROW_H;
        } else {
            if (gBrowserSub->listTop > gBrowserSub->listCount - DROPLIST_ROWS) {
                return;
            }
            gBrowserSub->listTop++;
        }
    }
    play_cursor_sound();
}

/* Moves the open list's cursor up a row; at the first row shown, the list scrolls back instead, until its first choice.
   The cursor sound plays when something moved. Runs from the page's move step (Page_Navigate).
   Name: from Monster Hunter 2's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 Select_Up (mh2-decomp, CC0): src/lobby/page_focus.c
void Select_Up(void) {
    gBrowserSub->cursorX = 10.0f + (PAGE_OBJ(gBrowserSub->activeObj)->x - gBrowserState->x);
    /* The list opens above its field: move up to its top row, then scroll. */
    if (gBrowserSub->listUp != 0) {
        if (gBrowserSub->listCount <= DROPLIST_ROWS) {
            if (gBrowserSub->cursorY > PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y -
                                           (gBrowserSub->listCount - 1) * DROPLIST_ROW_H) {
                gBrowserSub->cursorY -= DROPLIST_ROW_H;
            } else {
                return;
            }
        } else if (gBrowserSub->cursorY > PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y - 162.0f) {
            gBrowserSub->cursorY -= DROPLIST_ROW_H;
        } else {
            if (gBrowserSub->listTop == 1) {
                return;
            }
            gBrowserSub->listTop--;
        }
    } else if (gBrowserSub->cursorY >=
               DROPLIST_ROW_H + (20.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y))) {
        gBrowserSub->cursorY -= DROPLIST_ROW_H;
    } else {
        if (gBrowserSub->listTop == 1) {
            return;
        }
        gBrowserSub->listTop--;
    }
    play_cursor_sound();
}

/* Answers -1 when a key or button has already moved the choice this frame: Enter or an arrow key was down last frame,
   an arrow key is down now, a direction button is held or was just pressed, or the stick is moving the pointer. Else
   answers 1. Runs when the player clicks on a page (Page_Click).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 check_pointer_move_allowed(void) {
    SoftKeyboard *k = lpSKey;
    NetBrowserWork *b;
    u16 f;
    u32 c;

    c = k->usbPrevKey;
    if (c == USB_KEY_ENTER) {
        return -1;
    }
    if (c == USB_KEY_UP || c == USB_KEY_RIGHT || c == USB_KEY_LEFT || c == USB_KEY_DOWN) {
        return -1;
    }
    c = k->usbKey;
    if (c == USB_KEY_UP || c == USB_KEY_RIGHT || c == USB_KEY_LEFT || c == USB_KEY_DOWN) {
        return -1;
    }
    b = gBrowserWork;
    f = b->padHeld;
    if (f & BROWSER_PAD_LEFT || f & BROWSER_PAD_UP || f & BROWSER_PAD_RIGHT || f & BROWSER_PAD_DOWN) {
        return -1;
    }
    f = b->padPressed;
    if (f & BROWSER_PAD_LEFT || f & BROWSER_PAD_UP || f & BROWSER_PAD_RIGHT || f & BROWSER_PAD_DOWN) {
        return -1;
    }
    return b->stickTilt != 0 ? -1 : 1;
}

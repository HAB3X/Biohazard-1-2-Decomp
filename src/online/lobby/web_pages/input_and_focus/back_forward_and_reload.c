/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > back_forward_and_reload.c */
/* NETWK.BIN: how the player gets round a lobby web page (the lobby's screens are small web pages the game draws
   itself): the focus (the page object chosen now, a link or a button) moved by the pad, the stick and the arrow keys;
   scrolling; dragging a scroll bar; and back, forward and reload. Places and sizes are in screen pixels (the screen is
   640 by 448).

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_focus.c and src/lobby/page_input.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z57.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Browser_GoBack historyBack
#define Browser_ScrollBy ScrollXY

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "keyboard.h"
#include "capcom/kbd.h"
#include "capcom/libm.h"
#include "lobby_web_pages_input_and_focus_decls.h"

/* match: optimization level 4, as MH2's page_input.c (Page_DragScroll matches only so; the rest at 3 and 4) */
#pragma optimization_level 4

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])

/* Moves the pointer or the focus on a lobby web page. Runs every frame while a page is up; you see the pointer glide or
   the highlight jump from link to link. Name: from Monster Hunter 2's decomp.
     Step map:
     1  the left stick moves the pointer, on a page with the pointer or with the stick at rest (File 2 keeps it
        inside an open list)
     2  on a page without the pointer, the stick moves the focus: to the next object for directions 2 to 9 (right and
        down), to the previous one for the rest; held, it repeats every 8 frames (about a quarter of a second)
     3  the arrow keys, then the pad's directions, do the same; "next:" and "prev:" find the next or previous object
        that can be chosen (PageObj_Activate); a page without the pointer goes round from the first to the last
     4  nothing pressed: note the stick as let go and clear the repeat count
   The pointer's speed by the stick's tilt (0 to 3): 0, 2, 8 and 12 pixels a frame (the speed table D_005E1A50). The
   stick's direction is one of 16 (0 up, 4 right, 8 down, 12 left).

   How the games differ: File 2 also moves an open list's cursor (Select_Down, Select_Up), and has Tab for the next
   object, Esc or cancel to close the list, and Page Up and Page Down to scroll it 9 rows. File 1 has none of these, and
   any move there lets go of the page object in use (activeObj).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Page_Navigate (mh2-decomp, CC0): src/lobby/page_focus.c
void Page_Navigate(void) {
    StickSpeeds speed;
    f32 angle;
#ifdef VERSION_F2
    f32 x;
    f32 y;
    s32 rows;
#endif
    s32 i;
    s32 pressed;
    s32 held;
#ifdef VERSION_F2
    BrowserObj *listObj;
#endif

    /* The pointer's speed for each tilt: 0, 2, 8, 12 pixels a frame. */
    speed = D_005E1A50;
    /* Do nothing while a new page is being asked for. A page whose style hides the loading mark
       (PAGE_STYLE_NO_MSG_ICON) keeps the pointer moving meanwhile. */
    if (gBrowserState->page == PAGE_LOAD_REQUESTED && (gBrowserState->style & PAGE_STYLE_NO_MSG_ICON) >> 9 == 0) {
        return;
    }
    /* Step 1: move the pointer by the stick: its direction turned into an angle (16 steps make a full turn), its speed
       taken from its tilt. */
    if ((gBrowserState->style & PAGE_STYLE_POINTER) || gBrowserWork->stickTilt == 0) {
        angle = 3.1415927f * (u32)gBrowserWork->stickDir / 8.0f;
        gBrowserSub->cursorX += (s16)(speed.v[gBrowserWork->stickTilt] * sinf(angle));
        gBrowserSub->cursorY -= (s16)(speed.v[gBrowserWork->stickTilt] * cosf(angle));
#ifdef VERSION_F2
        /* File 2: an open list keeps the pointer inside it: 10 pixels in from its sides, and over its rows (up to 10
           rows of 18 pixels) above or below the list's box. */
        if (gBrowserSub->listCount > 0) {
            /* The open list's object. (Code note: read through the list's place taken as a number plus 4 bytes per
               object; the plain pageObj[activeObj] does not rebuild the original.) */
            listObj = *(BrowserObj **)((u32)gBrowserWork->pageObj + gBrowserSub->activeObj * 4);
            x = listObj->x - gBrowserState->x;
            if (gBrowserSub->cursorX < 10.0f + x) {
                gBrowserSub->cursorX = 10.0f + x;
            } else if (gBrowserSub->cursorX > listObj->w + x - 10.0f) {
                gBrowserSub->cursorX = listObj->w + x - 10.0f;
            }
            rows = gBrowserSub->listCount > DROPLIST_ROWS ? DROPLIST_ROWS : gBrowserSub->listCount;
            if (gBrowserSub->listUp != 0) {
                y = PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y;
                if (gBrowserSub->cursorY < y - (rows * DROPLIST_ROW_H - 9)) {
                    gBrowserSub->cursorY = y - (rows * DROPLIST_ROW_H - 9);
                } else if (gBrowserSub->cursorY > y - 9.0f) {
                    gBrowserSub->cursorY = y - 9.0f;
                }
            } else {
                y = PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y;
                if (gBrowserSub->cursorY < 9.0f + (20.0f + y)) {
                    gBrowserSub->cursorY = 9.0f + (20.0f + y);
                } else if (gBrowserSub->cursorY > 20.0f + y + (rows * DROPLIST_ROW_H - 9)) {
                    gBrowserSub->cursorY = 20.0f + y + (rows * DROPLIST_ROW_H - 9);
                }
            }
        }
#endif
    }
    /* Step 2: the stick moves the focus. "First" is set when the stick was at rest last frame, so the first push moves
       at once. */
    if (!(gBrowserState->style & PAGE_STYLE_POINTER) && gBrowserWork->stickTilt != 0) {
        if (gBrowserWork->stickReleased == 1) {
            gBrowserWork->stickFirst = 1;
        } else {
            gBrowserWork->stickFirst = 0;
        }
        gBrowserWork->stickReleased = 0;
        i = gBrowserWork->stickDir;
        /* Directions 2 to 9 (right and down): the next object, then every 8 frames while held. The count is reset past
           1000 so it never runs over. */
        if (i >= 2 && i < 10) {
#ifndef VERSION_F2
            gBrowserSub->activeObj = 0;
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || gBrowserWork->stickFirst != 0) {
                gBrowserSub->stickRepeat = 0;
                goto next;
            }
        } else if ((i >= 10 && i <= 15) || (i >= 0 && i < 2)) {
            /* Directions 10 to 15 and 0 to 1 (left and up): the previous object. */
#ifndef VERSION_F2
            gBrowserSub->activeObj = 0;
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || gBrowserWork->stickFirst != 0) {
                gBrowserSub->stickRepeat = 0;
                goto prev;
            }
        }
#ifdef VERSION_F2
    } else if (gUsbKbLastRead.keys[0] == USB_KEY_ESCAPE && gBrowserSub->listCount > 0) {
        /* File 2: Esc closes an open list; Tab goes to the next object; Page Up and Page Down move an open list by 9
           rows. */
        close_open_select_list();
    } else if (lpSKey->usbKey == USB_KEY_TAB && gBrowserSub->listCount == 0) {
        goto next;
    } else if (lpSKey->usbKey == USB_KEY_PAGE_UP && gBrowserSub->listCount > 0) {
        if (gBrowserSub->listCount <= DROPLIST_ROWS || gBrowserSub->listTop < DROPLIST_ROWS) {
            gBrowserSub->listTop = 1;
        } else {
            gBrowserSub->listTop -= DROPLIST_ROWS - 1;
        }
    } else if (lpSKey->usbKey == USB_KEY_PAGE_DOWN && gBrowserSub->listCount > 0) {
        if (gBrowserSub->listTop + (DROPLIST_ROWS - 1) < gBrowserSub->listCount) {
            gBrowserSub->listTop += DROPLIST_ROWS - 1;
        }
#endif
    } else if (gUsbKbLastRead.keys[0] >= USB_KEY_RIGHT && gUsbKbLastRead.keys[0] < USB_KEY_UP + 1) {
        /* Step 3: the arrow keys. Down and right go to the next object, up and left to the previous one; a key pressed
           this frame moves at once, a held one every 8 frames. File 2 moves an open list's cursor instead. */
#ifndef VERSION_F2
        gBrowserWork->stickReleased = 1;
        gBrowserSub->activeObj = 0;
#endif
        switch (gUsbKbLastRead.keys[0]) {
        case USB_KEY_DOWN:
        case USB_KEY_RIGHT:
#ifdef VERSION_F2
            if ((lpSKey->usbPrevKey == USB_KEY_DOWN || lpSKey->usbPrevKey == USB_KEY_RIGHT) &&
                gBrowserSub->listCount > 0) {
                goto down;
            }
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || lpSKey->usbPrevKey == USB_KEY_RIGHT ||
                lpSKey->usbPrevKey == USB_KEY_DOWN) {
#ifdef VERSION_F2
                if (gBrowserSub->activeObj != 0) {
                    goto down;
                }
#endif
                goto next;
            }
            break;
        case USB_KEY_UP:
        case USB_KEY_LEFT:
#ifdef VERSION_F2
            if ((lpSKey->usbPrevKey == USB_KEY_UP || lpSKey->usbPrevKey == USB_KEY_LEFT) &&
                gBrowserSub->listCount > 0) {
                goto up;
            }
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || lpSKey->usbPrevKey == USB_KEY_LEFT ||
                lpSKey->usbPrevKey == USB_KEY_UP) {
#ifdef VERSION_F2
                if (gBrowserSub->activeObj != 0) {
                    goto up;
                }
#endif
                goto prev;
            }
            break;
        }
#ifdef VERSION_F2
    } else if (((pressed = gBrowserWork->padPressed) & BROWSER_PAD_CANCEL) && gBrowserSub->listCount > 0) {
        /* File 2: cancel closes an open list. */
        close_open_select_list();
#endif
    } else if (((held = gBrowserWork->padHeld) & BROWSER_PAD_RIGHT) || (held & BROWSER_PAD_DOWN)) {
        /* The pad's right or down: the next object (File 2: an open list's next row). */
#ifdef VERSION_F2
        if (((pressed & BROWSER_PAD_RIGHT) || (pressed & BROWSER_PAD_DOWN)) && gBrowserSub->listCount > 0) {
        down:
            Select_Down();
            return;
        }
#else
        gBrowserWork->stickReleased = 1;
        gBrowserSub->activeObj = 0;
#endif
        if (gBrowserSub->stickRepeat > 1000) {
            gBrowserSub->stickRepeat = 0;
        }
        if (++gBrowserSub->stickRepeat % 8 == 0 || ((pressed = gBrowserWork->padPressed) & BROWSER_PAD_RIGHT) ||
            (pressed & BROWSER_PAD_DOWN)) {
#ifdef VERSION_F2
            if (gBrowserSub->activeObj != 0 && gBrowserSub->listCount > 0) {
                Select_Down();
                return;
            }
#endif
        /* Find the next object that can be chosen. At the end of the page's objects, a page with the pointer stays
           where it is; a page without it starts again from the first object. */
        next:
            for (i = gBrowserWork->focus + 1; i < PAGE_OBJ_COUNT; i++) {
                if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
                    if (gBrowserState->style & PAGE_STYLE_POINTER) {
                        for (i = gBrowserWork->focus; i < PAGE_OBJ_COUNT; i++) {
                            if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                                return;
                            }
                        }
                        return;
                    } else {
                        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                            if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                                return;
                            }
                        }
                    }
                    break;
                }
                if (PageObj_Activate(i, 1)) {
                    return;
                }
            }
        }
    } else if ((held & BROWSER_PAD_LEFT) || (held & BROWSER_PAD_UP)) {
        /* The pad's left or up: the previous object (File 2: an open list's row above). */
#ifdef VERSION_F2
        if (((pressed & BROWSER_PAD_LEFT) || (pressed & BROWSER_PAD_UP)) && gBrowserSub->listCount > 0) {
        up:
            Select_Up();
            return;
        }
#else
        gBrowserWork->stickReleased = 1;
        gBrowserSub->activeObj = 0;
#endif
        if (gBrowserSub->stickRepeat > 1000) {
            gBrowserSub->stickRepeat = 0;
        }
        if (++gBrowserSub->stickRepeat % 8 == 0 || ((pressed = gBrowserWork->padPressed) & BROWSER_PAD_LEFT) ||
            (pressed & BROWSER_PAD_UP)) {
#ifdef VERSION_F2
            if (gBrowserSub->activeObj != 0 && gBrowserSub->listCount > 0) {
                Select_Up();
                return;
            }
#endif
        /* Find the previous object that can be chosen. Past the first, a page with the pointer stays; a page without it
           goes round to the last object. */
        prev:
            for (i = gBrowserWork->focus - 1; i > 0; i--) {
                if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                    return;
                }
            }
            if (gBrowserState->style & PAGE_STYLE_POINTER) {
                for (i = gBrowserWork->focus; i > 0; i--) {
                    if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                        return;
                    }
                }
                return;
            } else {
                /* A page without the pointer goes round: find the last object, then the last one that can be chosen
                   from there back. */
                for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                    if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
                        break;
                    }
                }
                for (i--; i > 0; i--) {
                    if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                        return;
                    }
                }
            }
        }
    } else {
        /* Step 4: nothing pressed: the stick counts as let go, and the repeat count starts again. */
        gBrowserWork->stickReleased = 1;
        gBrowserSub->stickRepeat = 0;
    }
}

/* Opens the next page in the history (after the player went back), or shows this page again when there is none. Runs
   when the player presses the forward button (Dialog_PageStep), or once a loading page's requests have stopped. Name:
   from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F9440
void historyForward(void) {
    char *url;

    if (BsRouteForwardCheck() == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    url = BsRouteForward();
    if (url == NULL) {
        To_BodyMain_ActDsp();
        return;
    }
    gBrowserState->fromTop = 0;
    SetNextURL(url);
    To_BodyMain_RcvSrc();
}

/* Goes back in the history: opens the page before, or shows this page again when there is nowhere to go. Runs when the
   player presses cancel, Backspace or Esc on a page with the back style (Dialog_PageStep), or answers no in a yes/no
   box, or once a loading page's requests have stopped. Name: historyBack, as the symbol lists give it, is from Monster
   Hunter 1's decomp (mh1-xbox); Browser_GoBack is Monster Hunter 2's decomp's name for it.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Asks the server for the page again, when the page may be reloaded and no style wait is running; with nothing to ask
   for, shows the page as it is. Runs when the player presses the reload button or F5 (Dialog_PageStep), or picks the
   first entry of the page's menu (opened with start or Esc). Before the new page comes it closes any open dialog and
   list. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_ReloadOrShow(void) {
    char *url;

#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    if (BsRouteReloadCheck() != 0) {
        /* the US and PAL discs do not reload during a fade either */
        if (gBrowserState->styleWait != 0) {
            return;
        }
        switch (gBrowserState->fade) {
        case 0:
            break;
        default:
            return;
        }
        url = BrowserReq_Reload();
        if (url == NULL) {
            To_BodyMain_ActDsp();
        } else {
            gBrowserWork->dlgMenuState = 0;
            gBrowserSub->dlgMode = 0;
            gBrowserSub->listCount = 0;
            SetNextURL(url);
            To_BodyMain_RcvSrc();
        }
    }
#else

    if (BsRouteReloadCheck() != 0) {
        /* Only when no style wait runs (0). Code note: written as a switch on the one value, as the original's code
           is; an if gives shorter code. */
        switch (gBrowserState->styleWait) {
        default:
            return;
        case 0:
            url = BrowserReq_Reload();
            if (url == NULL) {
                To_BodyMain_ActDsp();
            } else {
                gBrowserWork->dlgMenuState = 0;
                gBrowserSub->dlgMode = 0;
                gBrowserSub->listCount = 0;
                SetNextURL(url);
                To_BodyMain_RcvSrc();
            }
            return;
        }
    }
#endif
}

/* Scrolls a lobby web page that has the right scroll bar (PAGE_STYLE_VSCROLL). Runs every frame while such a page is
   up; you see the page slide under the pointer. Distances are in screen pixels. Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Page_ScrollInput (mh2-decomp, CC0): src/lobby/page_input.c (MH2 tests the pointer style bit)
void Page_ScrollInput(void) {
    /* The right stick's step across (dx) and down (dy) for each of its 16 directions: -1, 0 or +1 each. */
    StickSteps dx = D_005E1A60;
    StickSteps dy = D_005E1A70;
    s8 stepY;
    s8 stepX;
    u16 held;

    if (!((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1)) {
        return;
    }
    /* The left stick moved the pointer to an edge of the view: scroll 20 pixels that way (the right edge is at 636, the
       bottom at 444, less the page's margins). */
    if (gBrowserWork->stickTilt != 0) {
        if (gBrowserSub->cursorX <= gBrowserState->marginLeft) {
            Browser_ScrollBy(-20, 0);
        }
        if (gBrowserSub->cursorX >= 636 - gBrowserState->marginRight) {
            Browser_ScrollBy(20, 0);
        }
        if (gBrowserSub->cursorY <= gBrowserState->marginTop) {
            Browser_ScrollBy(0, -20);
        }
        if (gBrowserSub->cursorY >= 444 - gBrowserState->marginBottom) {
            Browser_ScrollBy(0, 20);
        }
    }
    /* The pad's directions or the arrow keys moved the pointer past an edge: scroll 20 pixels that way. */
    held = gBrowserWork->padHeld;
    if ((held & BROWSER_PAD_UP) || (held & BROWSER_PAD_DOWN) || (held & BROWSER_PAD_LEFT) ||
        (held & BROWSER_PAD_RIGHT) ||
        (gUsbKbLastRead.keys[0] >= USB_KEY_RIGHT && gUsbKbLastRead.keys[0] <= USB_KEY_UP)) {
        if (!(gBrowserSub->cursorX >= gBrowserState->marginLeft)) {
            Browser_ScrollBy(-20, 0);
        }
        if (gBrowserSub->cursorX > 632 - gBrowserState->marginRight) {
            Browser_ScrollBy(20, 0);
        }
        if (!(gBrowserSub->cursorY >= gBrowserState->marginTop)) {
            Browser_ScrollBy(0, -20);
        }
        if (gBrowserSub->cursorY > 440 - gBrowserState->marginBottom) {
            Browser_ScrollBy(0, 20);
        }
    }
    stepX = stepY = 0;
    /* The right stick scrolls the page itself, in its 16 directions: 2 pixels a step, 4 when fully tilted. It lets go
       of the page object in use. */
    if (gBrowserWork->stick2Tilt != 0) {
        u8 dir = gBrowserWork->stick2Dir;

        stepX += dx.v[dir];
        stepY += dy.v[dir];
        gBrowserSub->activeObj = 0;
        if (gBrowserWork->stick2Tilt == BROWSER_STICK_FULL) {
            gBrowserState->x += stepX * 4;
            gBrowserState->y += stepY * 4;
        } else {
            gBrowserState->x += stepX * 2;
            gBrowserState->y += stepY * 2;
        }
    }
    /* The four scroll buttons: 20 pixels a frame while held. */
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_UP) {
        Browser_ScrollBy(0, -20);
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_DOWN) {
        Browser_ScrollBy(0, 20);
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_LEFT) {
        Browser_ScrollBy(-20, 0);
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_RIGHT) {
        Browser_ScrollBy(20, 0);
    }
    /* Page Up and Page Down scroll 360 pixels; Home and End go to the top or the end. */
    if (lpSKey->usbKey == USB_KEY_PAGE_UP) {
        Browser_ScrollBy(0, -360);
    }
    if (lpSKey->usbKey == USB_KEY_PAGE_DOWN) {
        Browser_ScrollBy(0, 360);
    }
    if (lpSKey->usbKey == USB_KEY_HOME) {
        Browser_ScrollBy(0, -gBrowserState->pageH);
    }
    if (lpSKey->usbKey == USB_KEY_END) {
        Browser_ScrollBy(0, gBrowserState->pageH);
    }
}

/* Drags a scroll bar's thumb (the bar's movable block) with the pointer while confirm is held. Runs every frame while a
   lobby page is up; you see the bar and the page move together. Distances are in screen pixels. Name: from Monster
   Hunter 2's decomp. An open select list of more than 10 options has its own bar, 16 pixels wide at the list's right;
   the page's bars are at the view's right (past 584) and bottom (past 380). The first frame confirm is held notes where
   the thumb was taken (dragX, dragY, dragOfs); while held, the thumb follows the pointer and the list or the page moves
   with it.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Page_DragScroll (mh2-decomp, CC0): src/lobby/page_input.c
void Page_DragScroll(void) {
    BrowserObj *select;
    f32 top;
    f32 right;
    f32 left;
    s16 x;
    s32 limit;
    s32 track;
    u8 optionCount;

    optionCount = gBrowserSub->listCount;
    /* An open select list: its own bar. */
    if (optionCount) {
        select = (BrowserObj *)gBrowserWork->pageObj[gBrowserSub->activeObj];
        top = select->y - (f32)gBrowserState->y;
        left = select->x - (f32)gBrowserState->x;
        right = left + select->w;
        if (optionCount > 10) {
            /* Confirm held: move the thumb with the pointer, kept on the thumb's own span (the bar runs above the list
               when it opens upward, 180 pixels up, else below its 18-pixel box). */
            if (gBrowserWork->padPrevHeld & BROWSER_PAD_CONFIRM) {
                if (gBrowserSub->dragOfs != 0 && (f32)gBrowserSub->cursorX >= right - 16.0f &&
                    (f32)gBrowserSub->cursorX <= right && gBrowserSub->cursorY != gBrowserSub->dragY) {
                    if (gBrowserSub->listUp != 0) {
                        if ((f32)gBrowserSub->cursorY < top - 180.0f + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= top - 180.0f + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    } else {
                        if ((f32)gBrowserSub->cursorY < top + 18.0f + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= top + 18.0f + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    }
                    /* Move the thumb and work out the first option shown: the bar's 144 pixels stand for all the
                       options. */
                    gBrowserSub->thumbTop = gBrowserSub->cursorY - gBrowserSub->dragOfs;
                    if (gBrowserSub->thumbTop < 18) {
                        gBrowserSub->listTop = 1;
                        gBrowserSub->thumbTop = 18;
                        gBrowserSub->thumbBottom = gBrowserSub->thumbLen + 18;
                    } else {
                        gBrowserSub->listTop = gBrowserSub->listCount * (gBrowserSub->thumbTop - 18) / 144 + 1;
                        if (gBrowserSub->listTop <= 0) {
                            gBrowserSub->listTop = 1;
                        }
                    }
                    return;
                }
            } else {
                /* Confirm not yet held: when the pointer is on the thumb, note where it was taken. */
                x = gBrowserSub->cursorX;
                if ((f32)x >= right - 16.0f && (f32)x <= right) {
                    if (gBrowserSub->listUp != 0) {
                        if ((f32)gBrowserSub->cursorY < top - 180.0f + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= top - 180.0f + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    } else {
                        if ((f32)gBrowserSub->cursorY < 18.0f + top + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= 18.0f + top + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    }
                    gBrowserSub->dragX = x;
                    gBrowserSub->dragY = gBrowserSub->cursorY;
                    gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserSub->thumbTop;
                }
            }
        }
    } else {
        /* No open list: the page's own two bars. */
        /* Confirm held: drag the right bar (up and down) or the bottom bar (across), and move the page by the same
           share of its size. */
        if (gBrowserWork->padPrevHeld & BROWSER_PAD_CONFIRM) {
            if (gBrowserSub->cursorX > PAGE_VIEW_W && gBrowserSub->cursorX < 640 && gBrowserSub->cursorY > 16 &&
                gBrowserSub->cursorY < PAGE_VIEW_H && gBrowserSub->dragX > PAGE_VIEW_W) {
                if (gBrowserSub->cursorY == gBrowserSub->dragY) {
                    return;
                }
                gBrowserState->vThumbY = gBrowserSub->cursorY - gBrowserSub->dragOfs;
                /* The right bar's track: shorter when the page has the status bar. */
                if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                    track = PAGE_VIEW_H - gBrowserState->marginTop - gBrowserState->marginBottom;
                } else {
                    track = 416 - gBrowserState->marginTop - gBrowserState->marginBottom;
                }
                gBrowserState->y = gBrowserState->pageH * (gBrowserState->vThumbY - 16) / track;
            }
            /* The bottom bar: its track is 552 pixels long. */
            if (gBrowserSub->cursorX > 16 && gBrowserSub->cursorX < 588 && gBrowserSub->cursorY > PAGE_VIEW_H &&
                gBrowserSub->dragY > PAGE_VIEW_H) {
                if (gBrowserSub->cursorX == gBrowserSub->dragX) {
                    return;
                }
                gBrowserState->hThumbX = gBrowserSub->cursorX - gBrowserSub->dragOfs;
                gBrowserState->x = gBrowserState->pageW * (gBrowserState->hThumbX - 16) / 552;
            }
        } else {
            /* Confirm not yet held: note where the pointer took the right bar or the bottom bar. */
            if (gBrowserSub->cursorX > PAGE_VIEW_W && gBrowserSub->cursorX < 640) {
                gBrowserSub->dragX = gBrowserSub->cursorX;
                gBrowserSub->dragY = gBrowserSub->cursorY;
                gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserState->vThumbY;
            }
            if (gBrowserSub->cursorY > PAGE_VIEW_H && gBrowserSub->cursorY < 448) {
                gBrowserSub->dragX = gBrowserSub->cursorX;
                gBrowserSub->dragY = gBrowserSub->cursorY;
                gBrowserSub->dragOfs = gBrowserSub->cursorX - gBrowserState->hThumbX;
            }
        }
        /* The pointer inside the page's view: no bar to keep. */
        if (gBrowserSub->cursorX < gBrowserState->marginLeft + PAGE_VIEW_W &&
            gBrowserSub->cursorY < gBrowserState->marginTop + PAGE_VIEW_H) {
            return;
        }
        /* Keep both thumbs on their tracks (16 pixels from each end), and the page at its top or end when a thumb
           reaches one. */
        limit = PAGE_VIEW_H - gBrowserState->vThumbLen;
        if (limit < gBrowserState->vThumbY) {
            gBrowserState->vThumbY = limit;
            gBrowserState->y = gBrowserState->pageH - PAGE_VIEW_H;
        }
        if (gBrowserState->vThumbY < 16) {
            gBrowserState->vThumbY = 16;
            gBrowserState->y = 0;
        }
        limit = 588 - gBrowserState->hThumbLen;
        if (limit < gBrowserState->hThumbX) {
            gBrowserState->hThumbX = limit;
            gBrowserState->x = gBrowserState->pageW - PAGE_VIEW_W;
        }
        if (gBrowserState->hThumbX < 16) {
            gBrowserState->hThumbX = 16;
            gBrowserState->x = 0;
        }
    }
}

// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > links_and_forms.c */
/* NETWK.BIN: what happens when the player clicks something on a lobby web page, once Page_Click has found what is under
   the pointer: choosing from an open drop-down list, following a link, sending a form (the boxes and buttons the player
   fills in), and acting on the answer of a data page.

   Select_ListClick is a click on an open drop-down list. Link_Follow follows a link, the portal's own mmbb:// commands
   first (the portal is Capcom's sign-up and log-in site; its pages hand the game data, the "MMBB data"). Form_Submit
   sends the form a button belongs to. Portal_HandleData acts on a data page's answer. Page_Click and Form_Reset, which
   belong with them, are in scrolling_and_pointer.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c, with Outbreak's differences.

   The names are that project's; a #define gives the one the game's symbol lists use.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Browser_Move move_page_by_pad

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "netwk_personal.h"
#include "web_pages.h"
#include "browser_calls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_f2_decls.h"
#include "links_and_forms_decls.h"

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])
/* the MMBB data: what the portal's pages hand the game */
#define gMmbbData ((MmbbData *)gBrowserAccount)

/* The two games' copies of Select_ListClick differ all through, so each has its own. */
#ifdef VERSION_F2
/* A click while drop-down list i is open. A click on the list's scroll bar (its arrows, the track either side of the
   thumb, or the thumb, the part you drag) keeps the list open, scrolls it and returns i. A click on an option chooses
   it: its text and number go to the list's field, the pointer goes back to the field, the list closes and 0 is
   returned. A click outside the list closes it (0). The list opens upwards when there is no room below its field.
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 2's copy is this one. It shows the scroll bar only when the list has more options than
   fit, places the thumb again after a page move, counts the edges of each part as inside it, and brings the pointer
   back to the field after a choice.

   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 Select_ListClick (mh2-decomp, CC0): src/lobby/page_input.c
s32 Select_ListClick(s32 i) {
    BrowserObj *select;
    f32 left;
    f32 right;
    f32 fieldTop;
    f32 pointerX;
    f32 rowsTop;
    s32 row;
    s32 option;

    select = PAGE_OBJ(i);
    left = select->x - (f32)gBrowserState->x;
    fieldTop = select->y - (f32)gBrowserState->y;
    right = left + select->w;
    pointerX = (f32)gBrowserSub->cursorX;
    /* Left or right of the list: close it. */
    if (pointerX <= left || pointerX >= right) {
        gBrowserSub->listCount = 0;
        return 0;
    }
    /* The scroll bar (the 16 pixels on the right), when the list is longer than fits: */
    if (gBrowserSub->listCount > DROPLIST_ROWS && pointerX > right - 16.0f && pointerX < right) {
        /* A list that opens upwards; its parts from the top down follow. */
        if (gBrowserSub->listUp != 0) {
            /* The up arrow: one option up. */
            if ((f32)gBrowserSub->cursorY < fieldTop - 162.0f && (f32)gBrowserSub->cursorY > fieldTop - 180.0f) {
                if (gBrowserSub->listTop > 1) {
                    Browser_Move(0, -1, BMOVE_LIST_UP);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_UP);
                }
                return i;
            }
            /* The track above the thumb: one page up, and place the thumb again. */
            if ((f32)gBrowserSub->cursorY >= fieldTop - 162.0f &&
                (f32)gBrowserSub->cursorY <= fieldTop + gBrowserSub->thumbTop - 180.0f) {
                if (gBrowserSub->listTop - DROPLIST_PAGE <= 0) {
                    gBrowserSub->listTop = 1;
                } else {
                    gBrowserSub->listTop -= DROPLIST_PAGE;
                }
                gBrowserSub->thumbTop = (gBrowserSub->listTop - 1) * DROPLIST_TRACK_H / gBrowserSub->listCount + 18;
                gBrowserSub->thumbBottom =
                    (DROPLIST_TRACK_H * DROPLIST_ROWS) / gBrowserSub->listCount + gBrowserSub->thumbTop;
                gBrowserSub->thumbLen = gBrowserSub->thumbBottom - gBrowserSub->thumbTop;
                gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserSub->thumbTop;
                return i;
            }
            /* The thumb: nothing more. */
            if ((f32)gBrowserSub->cursorY > fieldTop + gBrowserSub->thumbTop - 180.0f &&
                (f32)gBrowserSub->cursorY < fieldTop + gBrowserSub->thumbBottom - 180.0f) {
                return i;
            }
            /* The track below the thumb: one page down. */
            if ((f32)gBrowserSub->cursorY >= fieldTop + gBrowserSub->thumbBottom - 180.0f &&
                (f32)gBrowserSub->cursorY <= fieldTop - 20.0f) {
                gBrowserSub->listTop += DROPLIST_PAGE;
                if (gBrowserSub->listCount < gBrowserSub->listTop + DROPLIST_ROWS) {
                    gBrowserSub->listTop = gBrowserSub->listCount - DROPLIST_PAGE;
                }
                gBrowserSub->thumbTop = (gBrowserSub->listTop - 1) * DROPLIST_TRACK_H / gBrowserSub->listCount + 18;
                gBrowserSub->thumbBottom =
                    (DROPLIST_TRACK_H * DROPLIST_ROWS) / gBrowserSub->listCount + gBrowserSub->thumbTop;
                gBrowserSub->thumbLen = gBrowserSub->thumbBottom - gBrowserSub->thumbTop;
                gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserSub->thumbTop;
                return i;
            }
            /* The down arrow: one option down. */
            if ((f32)gBrowserSub->cursorY < fieldTop - 1.0f && (f32)gBrowserSub->cursorY > fieldTop - 20.0f) {
                if (gBrowserSub->listCount - gBrowserSub->listTop >= DROPLIST_ROWS) {
                    Browser_Move(0, 1, BMOVE_LIST_DOWN);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_DOWN);
                }
                return i;
            }
        } else {
            /* A list that opens downwards: the same parts, from just under its field. */
            rowsTop = 20.0f + fieldTop;
            if ((f32)gBrowserSub->cursorY > rowsTop && (f32)gBrowserSub->cursorY < 20.0f + rowsTop) {
                if (gBrowserSub->listTop > 1) {
                    Browser_Move(0, -1, BMOVE_LIST_UP);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_UP);
                }
                return i;
            }
            if ((f32)gBrowserSub->cursorY >= 20.0f + rowsTop &&
                (f32)gBrowserSub->cursorY <= rowsTop + gBrowserSub->thumbTop) {
                if (gBrowserSub->listTop - DROPLIST_PAGE <= 0) {
                    gBrowserSub->listTop = 1;
                } else {
                    gBrowserSub->listTop -= DROPLIST_PAGE;
                }
                gBrowserSub->thumbTop = (gBrowserSub->listTop - 1) * DROPLIST_TRACK_H / gBrowserSub->listCount + 18;
                gBrowserSub->thumbBottom =
                    (DROPLIST_TRACK_H * DROPLIST_ROWS) / gBrowserSub->listCount + gBrowserSub->thumbTop;
                gBrowserSub->thumbLen = gBrowserSub->thumbBottom - gBrowserSub->thumbTop;
                gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserSub->thumbTop;
                return i;
            }
            if ((f32)gBrowserSub->cursorY > rowsTop + gBrowserSub->thumbTop &&
                (f32)gBrowserSub->cursorY < rowsTop + gBrowserSub->thumbBottom) {
                return i;
            }
            if ((f32)gBrowserSub->cursorY >= rowsTop + gBrowserSub->thumbBottom &&
                (f32)gBrowserSub->cursorY <= 180.0f + rowsTop - 18.0f) {
                gBrowserSub->listTop += DROPLIST_PAGE;
                if (gBrowserSub->listCount < gBrowserSub->listTop + DROPLIST_ROWS) {
                    gBrowserSub->listTop = gBrowserSub->listCount - DROPLIST_PAGE;
                }
                gBrowserSub->thumbTop = (gBrowserSub->listTop - 1) * DROPLIST_TRACK_H / gBrowserSub->listCount + 18;
                gBrowserSub->thumbBottom =
                    (DROPLIST_TRACK_H * DROPLIST_ROWS) / gBrowserSub->listCount + gBrowserSub->thumbTop;
                gBrowserSub->thumbLen = gBrowserSub->thumbBottom - gBrowserSub->thumbTop;
                gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserSub->thumbTop;
                return i;
            }
            if ((f32)gBrowserSub->cursorY > 162.0f + rowsTop && (f32)gBrowserSub->cursorY < 180.0f + rowsTop) {
                if (gBrowserSub->listCount - gBrowserSub->listTop >= DROPLIST_ROWS) {
                    Browser_Move(0, 1, BMOVE_LIST_DOWN);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_DOWN);
                }
                return i;
            }
        }
    }
    /* Not the scroll bar: find the option under the pointer (rows are 18 pixels high). */
    if (gBrowserSub->listUp != 0) {
        /* An upward list counts its rows from the bottom; a short list has no scrolling. */
        if (gBrowserSub->listCount < DROPLIST_ROWS) {
            for (row = 0; row <= gBrowserSub->listCount; row++) {
                if ((f32)gBrowserSub->cursorY < 20.0f + fieldTop - row * 18 &&
                    (f32)gBrowserSub->cursorY >= 20.0f + fieldTop - (row + 1) * 18) {
                    break;
                }
            }
            if (row == 0 || row > gBrowserSub->listCount) {
                return 0;
            }
            option = gBrowserSub->listCount - row;
        } else {
            for (row = 0; row <= DROPLIST_ROWS; row++) {
                if ((f32)gBrowserSub->cursorY < 20.0f + fieldTop - row * 18 &&
                    (f32)gBrowserSub->cursorY >= 20.0f + fieldTop - (row + 1) * 18) {
                    break;
                }
            }
            if (gBrowserSub->listCount - gBrowserSub->dlgCursor >= DROPLIST_PAGE) {
                if (row == 0 || row > DROPLIST_ROWS) {
                    return 0;
                }
            } else if ((row == 0 || row >= DROPLIST_ROWS) && gBrowserSub->listCount < DROPLIST_ROWS &&
                gBrowserSub->listCount - gBrowserSub->listTop < DROPLIST_PAGE) {
                return 0;
            }
            option = DROPLIST_ROWS - row;
        }
        /* Choose it: confirm sound, its text and number into the field, the pointer back on the field. */
        play_confirm_sound();
        gBrowserSub->dlgCursor = i + gBrowserSub->listTop + option;
        PAGE_OBJ(i)->s1 = PAGE_OBJ(i + gBrowserSub->listTop + option)->s1;
        PAGE_OBJ(i)->sub = PAGE_OBJ(i + gBrowserSub->listTop + option)->tex;
        gBrowserSub->cursorY = 10.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - (f32)gBrowserState->y);
    } else {
        /* A downward list counts its rows from the top. */
        if (gBrowserSub->listCount < DROPLIST_ROWS) {
            for (option = 0; option <= gBrowserSub->listCount; option++) {
                if ((f32)gBrowserSub->cursorY >= 20.0f + fieldTop + option * 18 &&
                    (f32)gBrowserSub->cursorY < 20.0f + fieldTop + (option + 1) * 18) {
                    break;
                }
            }
            if (option < 0 || option > gBrowserSub->listCount) {
                return 0;
            }
        } else {
            for (option = 0; option <= DROPLIST_ROWS; option++) {
                if ((f32)gBrowserSub->cursorY >= 20.0f + fieldTop + option * 18 &&
                    (f32)gBrowserSub->cursorY < 20.0f + fieldTop + (option + 1) * 18) {
                    break;
                }
            }
            if (gBrowserSub->listCount - gBrowserSub->dlgCursor >= DROPLIST_PAGE) {
                if (option < 0 || option > DROPLIST_ROWS) {
                    return 0;
                }
            } else if (option < 0 || option >= DROPLIST_ROWS) {
                return 0;
            }
        }
        /* Choose it, as above. */
        play_confirm_sound();
        gBrowserSub->dlgCursor = i + gBrowserSub->listTop + option;
        PAGE_OBJ(i)->s1 = PAGE_OBJ(i + gBrowserSub->listTop + option)->s1;
        PAGE_OBJ(i)->sub = PAGE_OBJ(i + gBrowserSub->listTop + option)->tex;
        gBrowserSub->cursorY = 10.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - (f32)gBrowserState->y);
    }
    /* Close the list. */
    gBrowserSub->listCount = 0;
    return 0;
}
#else
/* A click while drop-down list i is open, as File 2's copy above (see there for the parts of the list).
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 1's copy always has the scroll bar, leaves the thumb where it was after a page move, does
   not count the edges of a part as inside it, and leaves the pointer where it is after a choice.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 Select_ListClick (mh2-decomp, CC0): src/lobby/page_input.c, with File 1's differences
s32 Select_ListClick(s32 i) {
    BrowserObj *select;
    f32 left;
    f32 right;
    f32 fieldTop;
    f32 pointerX;
    f32 rowsTop;
    s32 row;
    s32 option;

    select = PAGE_OBJ(i);
    left = select->x - (f32)gBrowserState->x;
    fieldTop = select->y - (f32)gBrowserState->y;
    right = left + select->w;
    pointerX = (f32)gBrowserSub->cursorX;
    /* Left or right of the list: close it. */
    if (pointerX <= left || pointerX >= right) {
        gBrowserSub->listCount = 0;
        return 0;
    }
    /* The scroll bar (the 16 pixels on the right): */
    if (pointerX > right - 16.0f && pointerX < right) {
        /* A list that opens upwards; its parts from the top down follow. */
        if (gBrowserSub->listUp != 0) {
            /* The up arrow: one option up. */
            if ((f32)gBrowserSub->cursorY < fieldTop - 162.0f && (f32)gBrowserSub->cursorY > fieldTop - 180.0f) {
                if (gBrowserSub->listTop > 1) {
                    Browser_Move(0, -1, BMOVE_LIST_UP);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_UP);
                }
                return i;
            }
            /* The track above the thumb: one page up. */
            if ((f32)gBrowserSub->cursorY > fieldTop - 162.0f &&
                (f32)gBrowserSub->cursorY < fieldTop + gBrowserSub->thumbTop - 180.0f) {
                if (gBrowserSub->listTop - DROPLIST_PAGE <= 0) {
                    gBrowserSub->listTop = 1;
                } else {
                    gBrowserSub->listTop -= DROPLIST_PAGE;
                }
                return i;
            }
            /* The thumb: nothing more. */
            if ((f32)gBrowserSub->cursorY > fieldTop + gBrowserSub->thumbTop - 180.0f &&
                (f32)gBrowserSub->cursorY < fieldTop + gBrowserSub->thumbBottom - 180.0f) {
                return i;
            }
            /* The track below the thumb: one page down. */
            if ((f32)gBrowserSub->cursorY > fieldTop + gBrowserSub->thumbBottom - 180.0f &&
                (f32)gBrowserSub->cursorY < fieldTop - 20.0f) {
                gBrowserSub->listTop += DROPLIST_PAGE;
                if (gBrowserSub->listCount < gBrowserSub->listTop + DROPLIST_ROWS) {
                    gBrowserSub->listTop = gBrowserSub->listCount - DROPLIST_PAGE;
                }
                return i;
            }
            /* The down arrow: one option down. */
            if ((f32)gBrowserSub->cursorY < fieldTop - 1.0f && (f32)gBrowserSub->cursorY > fieldTop - 20.0f) {
                if (gBrowserSub->listCount - gBrowserSub->listTop >= DROPLIST_ROWS) {
                    Browser_Move(0, 1, BMOVE_LIST_DOWN);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_DOWN);
                }
                return i;
            }
        } else {
            /* A list that opens downwards: the same parts, from just under its field. */
            rowsTop = 20.0f + fieldTop;
            if ((f32)gBrowserSub->cursorY > rowsTop && (f32)gBrowserSub->cursorY < 20.0f + rowsTop) {
                if (gBrowserSub->listTop > 1) {
                    Browser_Move(0, -1, BMOVE_LIST_UP);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_UP);
                }
                return i;
            }
            if ((f32)gBrowserSub->cursorY > 20.0f + rowsTop &&
                (f32)gBrowserSub->cursorY < rowsTop + gBrowserSub->thumbTop) {
                if (gBrowserSub->listTop - DROPLIST_PAGE <= 0) {
                    gBrowserSub->listTop = 1;
                } else {
                    gBrowserSub->listTop -= DROPLIST_PAGE;
                }
                return i;
            }
            if ((f32)gBrowserSub->cursorY > rowsTop + gBrowserSub->thumbTop &&
                (f32)gBrowserSub->cursorY < rowsTop + gBrowserSub->thumbBottom) {
                return i;
            }
            if ((f32)gBrowserSub->cursorY > rowsTop + gBrowserSub->thumbBottom &&
                (f32)gBrowserSub->cursorY < 180.0f + rowsTop - 18.0f) {
                gBrowserSub->listTop += DROPLIST_PAGE;
                if (gBrowserSub->listCount < gBrowserSub->listTop + DROPLIST_ROWS) {
                    gBrowserSub->listTop = gBrowserSub->listCount - DROPLIST_PAGE;
                }
                return i;
            }
            if ((f32)gBrowserSub->cursorY > 162.0f + rowsTop && (f32)gBrowserSub->cursorY < 180.0f + rowsTop) {
                if (gBrowserSub->listCount - gBrowserSub->listTop >= DROPLIST_ROWS) {
                    Browser_Move(0, 1, BMOVE_LIST_DOWN);
                } else {
                    Browser_Move(0, 0, BMOVE_LIST_DOWN);
                }
                return i;
            }
        }
    }
    /* Not the scroll bar: find the option under the pointer (rows are 18 pixels high). */
    if (gBrowserSub->listUp != 0) {
        /* An upward list counts its rows from the bottom; a short list has no scrolling. */
        if (gBrowserSub->listCount < DROPLIST_ROWS) {
            for (row = 0; row <= gBrowserSub->listCount; row++) {
                if ((f32)gBrowserSub->cursorY < 20.0f + fieldTop - row * 18 &&
                    (f32)gBrowserSub->cursorY > 20.0f + fieldTop - (row + 1) * 18) {
                    break;
                }
            }
            if (row == 0 || row > gBrowserSub->listCount) {
                return 0;
            }
            option = gBrowserSub->listCount - row;
        } else {
            for (row = 0; row <= DROPLIST_ROWS; row++) {
                if ((f32)gBrowserSub->cursorY < 20.0f + fieldTop - row * 18 &&
                    (f32)gBrowserSub->cursorY > 20.0f + fieldTop - (row + 1) * 18) {
                    break;
                }
            }
            if (gBrowserSub->listCount - gBrowserSub->dlgCursor >= DROPLIST_PAGE) {
                if (row == 0 || row > DROPLIST_ROWS) {
                    return 0;
                }
            } else if (row == 0 || row >= DROPLIST_ROWS) {
                return 0;
            }
            option = DROPLIST_ROWS - row;
        }
        /* Choose it: confirm sound, its text and number into the field. */
        play_confirm_sound();
        gBrowserSub->dlgCursor = i + gBrowserSub->listTop + option;
        PAGE_OBJ(i)->s1 = PAGE_OBJ(i + gBrowserSub->listTop + option)->s1;
        PAGE_OBJ(i)->sub = PAGE_OBJ(i + gBrowserSub->listTop + option)->tex;
    } else {
        /* A downward list counts its rows from the top. */
        if (gBrowserSub->listCount < DROPLIST_ROWS) {
            for (option = 0; option <= gBrowserSub->listCount; option++) {
                if ((f32)gBrowserSub->cursorY > 20.0f + fieldTop + option * 18 &&
                    (f32)gBrowserSub->cursorY < 20.0f + fieldTop + (option + 1) * 18) {
                    break;
                }
            }
            if (option < 0 || option > gBrowserSub->listCount) {
                return 0;
            }
        } else {
            for (option = 0; option <= DROPLIST_ROWS; option++) {
                if ((f32)gBrowserSub->cursorY > 20.0f + fieldTop + option * 18 &&
                    (f32)gBrowserSub->cursorY < 20.0f + fieldTop + (option + 1) * 18) {
                    break;
                }
            }
            if (gBrowserSub->listCount - gBrowserSub->dlgCursor >= DROPLIST_PAGE) {
                if (option < 0 || option > DROPLIST_ROWS) {
                    return 0;
                }
            } else if (option < 0 || option >= DROPLIST_ROWS) {
                return 0;
            }
        }
        /* Choose it, as above. */
        play_confirm_sound();
        gBrowserSub->dlgCursor = i + gBrowserSub->listTop + option;
        PAGE_OBJ(i)->s1 = PAGE_OBJ(i + gBrowserSub->listTop + option)->s1;
        PAGE_OBJ(i)->sub = PAGE_OBJ(i + gBrowserSub->listTop + option)->tex;
    }
    /* Close the list. */
    gBrowserSub->listCount = 0;
    return 0;
}
#endif

/* Follows the link the player clicked (page object i; its address is in s1). The portal's own commands come first:
     - mmbb://EXIT; : the link holds several addresses split by ';'; the browser's count (exitArgs) says which one to
       follow (0 the first), and the link becomes that one.
     - BB_DOD_KIYAKU: opens the terms page on the disc.
     - REGIST_CHECK?: asks whether to sign up, or, when any sign-up box is still empty, puts up the "fill in every box"
       message.
     - NEW_REGU_OK and NEW_REGU_NG: show their two messages.
     - GAME_MENU_n: leaves the browser for the game's menu n.
     - BUTTON_OK: keeps the sign-up details typed and leaves.
     - the cancel link: puts the details back as they were and leaves.
     - BACK_TO_MENU: sends the session's ids to the MMBB data's next address.
   Then #name scrolls the page to the mark of that name, and any other link opens its page. While the page's pictures
   still load, the request waits until they are in (To_ReqCancelWait with the step to do then: 9 open the address,
   11 leave for the game's menu, 12 leave cancelled). Runs when the player clicks a link (Page_Click).
   Name: from Monster Hunter 2's decomp.

   How the games differ: on BACK_TO_MENU File 2 clears the browser's mode (File 1 keeps the account), and File 2 notes
   that it waits for an answer.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Link_Follow (mh2-decomp, CC0): src/lobby/page_input.c, with Outbreak's differences
void Link_Follow(s32 i) {
    s32 tens;
    s32 k;
    BrowserObj *item;
    char *arg;
    char *sep;
    s32 len;
    s32 j;
    u8 letter;
    s32 digit;

    /* Nothing during the page's style wait (the first 30 frames, 1 second, after the page set its look), or for an
       empty link. */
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
    if (strlen(PAGE_OBJ(i)->s1) == 0) {
        return;
    }
    /* mmbb://EXIT;: skip exitArgs parts (each ends at ';'); the next part is the link. */
    if (memcmp(PAGE_OBJ(i)->s1, gLinkExit, strlen(gLinkExit)) == 0) {
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            return;
        }
        len = strlen(PAGE_OBJ(i)->s1);
        item = PAGE_OBJ(i);
        arg = item->s1 + strlen(gLinkExit);
        for (k = 0; k < gBrowserWork->exitArgs; k++) {
            sep = strstr(arg, gLinkArgSeparator);
            if (sep == NULL) {
                PAGE_OBJ(i)->s1[0] = 0;
                goto next;
            }
            arg = sep + 1;
        }
        for (j = 0; j < len; j++) {
            letter = arg[j];
            if (letter == ';' || letter == 0) {
                break;
            }
            PAGE_OBJ(i)->s1[j] = letter;
        }
        PAGE_OBJ(i)->s1[j] = 0;
    }
    /* The commands, one by one. */
next:
    if (memcmp(PAGE_OBJ(i)->s1, gLinkTerms, strlen(gLinkTerms)) == 0) {
        if (gBrowserState->page != PAGE_LOAD_IMAGES) {
            SetNextURL(gTermsPageUrl);
            Browser_ResetToModeOne();
        }
    } else if (memcmp(PAGE_OBJ(i)->s1, gLinkRegistCheck, strlen(gLinkRegistCheck)) == 0) {
        /* REGIST_CHECK?: an empty box puts up the one-button "a box is empty" message (box kind 8,
           BDLG_KIND_REGISTER_INCOMPLETE, in the dialog's OK step, mode 6); else the yes/no "send the sign-up?" box
           (box kind 7, BDLG_KIND_REGISTER_ASK, in the sign-up step, mode 5, BsCsMove05_CapRegist). */
        if (gBrowserState->page == PAGE_LOAD_DONE) {
            if (gPersonalDataEdit->box01[0] == 0 || gPersonalDataEdit->box02 == 0 || gPersonalDataEdit->box03[0] == 0 ||
                gPersonalDataEdit->box05[0] == 0 || gPersonalDataEdit->box00[0] == 0 ||
                gPersonalDataEdit->box07[0] == 0) {
                gBrowserWork->dlgBoxKind = 8;
                gBrowserSub->dlgMode = 6;
                gBrowserSub->dlgCursor = 1;
                return;
            }
            gBrowserWork->dlgBoxKind = 7;
            gBrowserSub->dlgMode = 5;
            gBrowserSub->dlgCursor = 1;
        }
    } else if (memcmp(PAGE_OBJ(i)->s1, gLinkNewReguOk, strlen(gLinkNewReguOk)) == 0) {
        /* NEW_REGU_OK and NEW_REGU_NG: box kinds 9 and 10, their two messages, with the dialog in its do-nothing
           step (mode 8, Dialog_NoStep). */
        if (gBrowserState->page == PAGE_LOAD_DONE) {
            gBrowserWork->dlgBoxKind = 9;
            gBrowserSub->dlgMode = 8;
            gBrowserSub->dlgCursor = 1;
            gBrowserSub->dlgCursor = 1;
        }
    } else if (memcmp(PAGE_OBJ(i)->s1, gLinkNewReguNg, strlen(gLinkNewReguNg)) == 0) {
        if (gBrowserState->page == PAGE_LOAD_DONE) {
            gBrowserWork->dlgBoxKind = 10;
            gBrowserSub->dlgMode = 8;
            gBrowserSub->dlgCursor = 1;
            gBrowserSub->dlgCursor = 1;
        }
    } else if (memcmp(PAGE_OBJ(i)->s1, gLinkGameMenu, strlen(gLinkGameMenu)) == 0) {
        /* GAME_MENU_n: read the number n and leave the browser. */
        if (gBrowserState->page != PAGE_LOAD_IMAGES) {
            for (k = strlen(gLinkGameMenu); (digit = (u8)PAGE_OBJ(i)->s1[k]) >= '0' && digit <= '9'; k++) {
                tens = gBrowserWork->gameMenuNo * 10;
                gBrowserWork->gameMenuNo = tens + (digit - '0');
            }
            bs_end_type = 1;
            To_QuitMain_Init(0);
        }
    } else if (memcmp(PAGE_OBJ(i)->s1, gLinkButtonOk, strlen(gLinkButtonOk)) == 0) {
        /* BUTTON_OK: keep the details and leave (once the pictures are in: wait step 11, PAGE_STEP_GAME_MENU). */
        memcpy(&gPersonalData, gPersonalDataEdit, sizeof(gPersonalData));
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            To_ReqCancelWait(0xB);
            return;
        }
        bs_end_type = 1;
        To_QuitMain_Init(0);
    } else if (memcmp(PAGE_OBJ(i)->s1, gPageCancelLink, strlen(gPageCancelLink)) == 0) {
        /* Cancel: put the details back and leave cancelled (end type 2; after the pictures: wait step 12,
           PAGE_STEP_CANCEL). */
        memcpy(gPersonalDataEdit, &gPersonalData, sizeof(gPersonalData));
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            To_ReqCancelWait(0xC);
            return;
        }
        bs_end_type = 2;
        To_QuitMain_Init(0);
    } else if (memcmp(PAGE_OBJ(i)->s1, gLinkBackToMenu, strlen(gLinkBackToMenu)) == 0) {
        /* BACK_TO_MENU: send the user id (the one typed, when it differs) and connection id. */
        gBrowserSub->activeObj = 0;
        if ((u8)gMmbbData->nextUrl[0] != 0 && (u8)gMmbbData->connectionId[0] != 0) {
            SetNextURL(gMmbbData->nextUrl);
#ifdef VERSION_F2
            Browser_ClearMode();
#else
            Browser_ClearKeepAccount();
#endif
            if ((u8)gBrowserState->formLoginId[0] != 0 &&
                strcmp((char *)(u32)gBrowserState->formLoginId, gMmbbData->userId) != 0) {
                BrowserForm_Add(gUserIdField, gBrowserState->formLoginId);
            } else {
                BrowserForm_Add(gUserIdField, gMmbbData->userId);
            }
            BrowserForm_Add(gConnectionIdField, gMmbbData->connectionId);
            gBrowserWork->loginPosted = 1;
            gBrowserWork->atMmbbUrl = 1;
            gBrowserState->plain = 1;
            gBrowserState->pageMode = 0;
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(9);
                return;
            }
            BrowserReq_Post((char **)gBrowserWork->urlWork);
#ifdef VERSION_F2
            gBrowserAwaitingAnswer = 1;
#endif
            To_BodyMain_RcvSrc();
        }
    } else if ((u8)PAGE_OBJ(i)->s1[0] == '#') {
        /* #name: find the mark and scroll so it shows near the top left, kept on the page. */
        for (k = 0; k < PAGE_OBJ_COUNT; k++) {
            if (PAGE_OBJ(k) == NULL) {
                return;
            }
            if (PAGE_OBJ(k)->active != 0 && PAGE_OBJ(k)->kind == PAGE_OBJ_ANCHOR &&
                strcmp(PAGE_OBJ(k)->s1, PAGE_OBJ(i)->s1) == 0) {
                gBrowserState->x = PAGE_OBJ(k)->x;
                gBrowserState->y = PAGE_OBJ(k)->y;
                if (gBrowserState->x < 0) {
                    gBrowserState->x = 0;
                }
                if (gBrowserState->pageW - 640 < gBrowserState->x) {
                    gBrowserState->x = gBrowserState->pageW - 640;
                } else {
                    gBrowserState->x = gBrowserState->x - 20;
                }
                if (gBrowserState->y < 0) {
                    gBrowserState->y = 0;
                }
                if (gBrowserState->y > gBrowserState->pageH - 448) {
                    gBrowserState->y = gBrowserState->y - 388;
                } else {
                    gBrowserState->y = gBrowserState->y - 40;
                }
                return;
            }
        }
    } else {
        /* Any other link: open it (an address with # keeps the mark to scroll to once loaded). */
        gBrowserWork->texFailOnce = 1;
        if ((sep = strstr(PAGE_OBJ(i)->s1, gAnchorMark)) != NULL) {
            memset(gBrowserState->url, 0, BROWSER_URL_LEN);
            memset(gBrowserState->urlAnchor, 0, BROWSER_URL_LEN);
            strcpy(gBrowserState->urlAnchor, sep);
            for (k = 0; (u8)PAGE_OBJ(i)->s1[k] != '#'; k++) {
                gBrowserState->url[k] = (u8)PAGE_OBJ(i)->s1[k];
            }
            gBrowserState->url[k] = 0;
            BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
        } else {
            SetNextURL(PAGE_OBJ(i)->s1);
        }
        gBrowserSub->activeObj = 0;
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            To_ReqCancelWait(8);
            return;
        }
        Browser_ResetToModeOne();
        return;
    }
}

/* Sends the form that holds the button the player pressed (page object number button). A form with no address to send
   to is left alone, unless the page is one of the fixed index pages: then the form's first text box holds the address
   to go to. A form is sent one of two ways:
     - GET: the answer is fetched from one address made of the form's address, "?" and the name=value pairs joined by
       "&" (255 letters at most). A last "&" is cut, and a last "?" too when one of the page and the address is a
       file:// address and the other a web one.
     - POST: the pairs go into the form's text (BrowserForm_Add) and are sent to the form's address.
   The log-in boxes (fields 1 to 3) are also kept in gBrowserState.
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 2 notes that it waits for an answer after a POST.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Form_Submit (mh2-decomp, CC0): src/lobby/page_input.c, with Outbreak's differences
void Form_Submit(s32 button) {
    char query[BROWSER_URL_LEN];
    char last[BROWSER_URL_LEN];
    s32 i;
    s32 found;
    s32 method;
    s32 form;
    s16 room;
    u8 pairLen;
    u8 *cursor;

    found = 0;
    form = 0;
    method = 0;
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
    /* Find the form the button is in: the nearest form object above it. */
    for (i = button; i > 0; i--) {
        if (PAGE_OBJ(i)->kind == PAGE_OBJ_FORM) {
            if ((u8)PAGE_OBJ(i)->s1[0] == 0 && gBrowserWork->fixedRoute == 0) {
                return;
            }
            method = PAGE_OBJ(i)->sub;
            form = i;
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return;
    }
    /* A fixed index page: go to the address in the form's first text box. */
    if (gBrowserWork->fixedRoute != 0) {
        for (i = form; i < PAGE_OBJ_COUNT; i++) {
            if (PAGE_OBJ(i)->kind == PAGE_OBJ_TEXT_INPUT) {
                SetNextURL(PAGE_OBJ(i)->s2);
                gBrowserSub->activeObj = 0;
                PAGE_OBJ(button)->sub = 1;
                gBrowserWork->pressTimer = 2;
                Browser_ResetToModeOne();
                return;
            }
        }
    }
    /* Show a send or clear button pressed for two frames. */
    switch (PAGE_OBJ(button)->kind) {
    case PAGE_OBJ_SUBMIT:
    case PAGE_OBJ_RESET:
        PAGE_OBJ(button)->sub = 1;
        gBrowserWork->pressTimer = 2;
        break;
    }
    /* GET: start the address with the form's address and "?". */
    if (method == 0) { /* GET */
        memset(query, 0, sizeof(query));
        room = BROWSER_URL_LEN - 1;
        pairLen = strlen(PAGE_OBJ(form)->s1);
        if (pairLen >= BROWSER_URL_LEN) {
            return;
        }
        memcpy(query, PAGE_OBJ(form)->s1, (u32)pairLen);
        room -= pairLen;
        if (room > 0) {
            strcat(query, gQueryMark);
            room--;
        }
        memset(last, 0, sizeof(last));
        /* Each box of the form, up to the next form: */
        for (i = form + 1; i < PAGE_OBJ_COUNT; i++) {
            if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
                break;
            }
            switch (PAGE_OBJ(i)->kind) {
            case PAGE_OBJ_SELECT:
                /* A drop-down list: its name and the chosen option's value (each name once). */
                if (PAGE_OBJ(i)->tex != 0) {
                    continue;
                }
                if (strlen(last) != 0 && strcmp(PAGE_OBJ(i)->s2, last) == 0) {
                    continue;
                }
                pairLen = strlen(PAGE_OBJ(i)->s2) + 1 + strlen(PAGE_OBJ(i + PAGE_OBJ(i)->sub)->s2);
                if (pairLen > room) {
                    return;
                }
                strcat(query, PAGE_OBJ(i)->s2);
                strcat(query, gQueryEquals);
                strcat(query, PAGE_OBJ(i + PAGE_OBJ(i)->sub)->s2);
                room -= pairLen;
                memset(last, 0, sizeof(last));
                strcpy(last, PAGE_OBJ(i)->s2);
                if (room > 0) {
                    strcat(query, gQueryAnd);
                    room--;
                }
                break;
            /* Text, password and hidden boxes, and ticked tick boxes and option buttons. */
            case PAGE_OBJ_TEXT_INPUT:
            case PAGE_OBJ_PASSWORD:
            case PAGE_OBJ_HIDDEN:
            case PAGE_OBJ_CHECKBOX:
            case PAGE_OBJ_RADIO:
                if ((PAGE_OBJ(i)->kind == PAGE_OBJ_CHECKBOX || PAGE_OBJ(i)->kind == PAGE_OBJ_RADIO) &&
                    PAGE_OBJ(i)->sub == 0) {
                    continue;
                }
                if (strlen(last) != 0 && strcmp(PAGE_OBJ(i)->s1, last) == 0) {
                    continue;
                }
                pairLen = strlen(PAGE_OBJ(i)->s1) + 1 + strlen(PAGE_OBJ(i)->s2);
                if (pairLen > room) {
                    return;
                }
                strcat(query, PAGE_OBJ(i)->s1);
                strcat(query, gQueryEquals);
                strcat(query, PAGE_OBJ(i)->s2);
                room -= pairLen;
                memset(last, 0, sizeof(last));
                strcpy(last, PAGE_OBJ(i)->s1);
                /* Keep the log-in boxes too. */
                switch (PAGE_OBJ(i)->field) {
                case 1:
                    strcpy(gBrowserState->formLoginId, PAGE_OBJ(i)->s2);
                    break;
                case 2:
                    strcpy(gBrowserState->field2, PAGE_OBJ(i)->s2);
                    break;
                case 3:
                    switch (gBrowserState->pageKind) {
                    case PAGE_KIND_PASSWORD_FORM:
                    case PAGE_KIND_SIGNUP_FORM:
                        memset(gBrowserState->field3, 0, sizeof(gBrowserState->field3));
                        strcpy(gBrowserState->field3, PAGE_OBJ(i)->s2);
                        break;
                    }
                    break;
                }
                if (room > 0) {
                    strcat(query, gQueryAnd);
                    room--;
                }
                break;
            case PAGE_OBJ_FORM:
                goto query_done; /* the next form: out of the loop */
            }
        }
    /* Cut a last "&", and a last "?" between a disc page and a web page. */
    query_done:
        for (cursor = (u8 *)query; *cursor != 0; cursor++) {
            if (*cursor == '&' && cursor[1] == 0) {
                *cursor = 0;
                break;
            }
        }
        cursor = (u8 *)query;
        if (cursor == NULL || *cursor == 0) {
            return;
        }
        if (strstr(BsRouteCurrent(), gSchemeFile) != NULL && strstr((char *)cursor, gSchemeHttp) == NULL &&
            strstr((char *)cursor, gSchemeHttps) == NULL) {
            for (; *cursor != 0; cursor++) {
                if (*cursor == '?' && cursor[1] == 0) {
                    *cursor = 0;
                    break;
                }
            }
        }
        if ((strstr(BsRouteCurrent(), gSchemeHttp) != NULL || strstr(BsRouteCurrent(), gSchemeHttps) != NULL) &&
            strstr((char *)cursor, gSchemeFile) != NULL) {
            for (; *cursor != 0; cursor++) {
                if (*cursor == '?' && cursor[1] == 0) {
                    *cursor = 0;
                    break;
                }
            }
        }
        /* Open the address (once the pictures are in). */
        SetNextURL(query);
        gBrowserState->histDir = BHIST_NONE;
        gBrowserSub->activeObj = 0;
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            To_ReqCancelWait(8);
            return;
        }
        Browser_ResetToModeOne();
    } else {
        /* POST: add each box's name=value to the form's text (each name once). */
        clear_form_query();
        memset(last, 0, sizeof(last));
        method = 0;
        for (found = form + 1; found < PAGE_OBJ_COUNT; found++) {
            if (PAGE_OBJ(found) == NULL || PAGE_OBJ(found)->active == 0) {
                break;
            }
            switch (PAGE_OBJ(found)->kind) {
            case PAGE_OBJ_SELECT:
                if (PAGE_OBJ(found)->tex != 0) {
                    continue;
                }
                if (strlen(last) != 0 && strcmp(PAGE_OBJ(found)->s1, last) == 0) {
                    continue;
                }
                method = BrowserForm_Add(PAGE_OBJ(found)->s2, PAGE_OBJ(found + PAGE_OBJ(found)->sub)->s2);
                memset(last, 0, sizeof(last));
                strcpy(last, PAGE_OBJ(found)->s1);
                break;
            case PAGE_OBJ_TEXT_INPUT:
            case PAGE_OBJ_PASSWORD:
                if (gBrowserWork->fixedRoute != 0 && strstr(PAGE_OBJ(found)->s1, gUrlFieldName) != NULL) {
                    break;
                }
                if (strlen(last) != 0 && strcmp(PAGE_OBJ(found)->s1, last) == 0) {
                    continue;
                }
                method = BrowserForm_Add(PAGE_OBJ(found)->s1, PAGE_OBJ(found)->s2);
                memset(last, 0, sizeof(last));
                strcpy(last, PAGE_OBJ(found)->s1);
                switch (PAGE_OBJ(found)->field) {
                case 1:
                    strcpy(gBrowserState->formLoginId, PAGE_OBJ(found)->s2);
                    break;
                case 2:
                    strcpy(gBrowserState->field2, PAGE_OBJ(found)->s2);
                    break;
                case 3:
                    switch (gBrowserState->pageKind) {
                    case PAGE_KIND_PASSWORD_FORM:
                    case PAGE_KIND_SIGNUP_FORM:
                        memset(gBrowserState->field3, 0, sizeof(gBrowserState->field3));
                        strcpy(gBrowserState->field3, PAGE_OBJ(found)->s2);
                        break;
                    }
                    break;
                }
                break;
            case PAGE_OBJ_CHECKBOX:
            case PAGE_OBJ_RADIO:
                if (strlen(last) != 0 && strcmp(PAGE_OBJ(found)->s1, last) == 0) {
                    continue;
                }
                if (PAGE_OBJ(found)->sub != 0) {
                    method = BrowserForm_Add(PAGE_OBJ(found)->s1, PAGE_OBJ(found)->s2);
                    memset(last, 0, sizeof(last));
                    strcpy(last, PAGE_OBJ(found)->s1);
                }
                break;
            case PAGE_OBJ_HIDDEN:
                if (strlen(last) != 0 && strcmp(PAGE_OBJ(found)->s1, last) == 0) {
                    continue;
                }
                method = BrowserForm_Add(PAGE_OBJ(found)->s1, PAGE_OBJ(found)->s2);
                memset(last, 0, sizeof(last));
                strcpy(last, PAGE_OBJ(found)->s1);
                break;
            case PAGE_OBJ_FORM:
                goto post_done; /* the next form: out of the loop */
            }
            if (method < 0) {
                return;
            }
        }
    /* Send it to the form's address (once the pictures are in) and wait for the answer. */
    post_done:
        gBrowserSub->activeObj = 0;
        gBrowserState->histDir = BHIST_NONE;
        SetNextURL(PAGE_OBJ(form)->s1);
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            To_ReqCancelWait(9);
            return;
        }
        BrowserReq_Post((char **)gBrowserWork->urlWork);
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 1;
#endif
        To_BodyMain_RcvSrc();
    }
}

/* Acts on the answer of a portal data page, by its kind (BrowserState.pageMode, the <CSV> block's kind), once its
   result is "OK":
     - a session answer (1 CSV_KIND_SESSION, 2 CSV_KIND_ACCOUNT) sends the connection id and the user id to the
       session address; returns 1.
     - the server list or a result (4 CSV_KIND_SERVERS, 5 CSV_KIND_RESULT) keeps the id typed and ends the portal;
       returns 0.
     - the menu and the portal's page (6 CSV_KIND_MENU, 7 CSV_KIND_PORTAL) return 2.
   Returns -1 when the result is not "OK", -2 when an id did not fit in the form, -9 for any other kind. Runs when a
   data page has been read (lay_out_arrived_page), and again when a failed one is tried once more (retry_page_load).
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 2 notes that it waits for an answer after sending.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Portal_HandleData (mh2-decomp, CC0): src/lobby/page_input.c, with Outbreak's second session kind
s8 Portal_HandleData(void) {
    s8 i;
    s32 added;

    /* Kinds 1, 2 and 4 need the result "OK" (kind 5 tests it and goes on anyway). */
    switch (gBrowserState->pageMode) {
    case 1:
    case 2:
    case 4:
        if (strncmp(gMmbbData->result, "OK", 2) != 0) {
            return -1;
        }
        break;
    case 5:
        strncmp(gMmbbData->result, "OK", 2);
        break;
    }
    switch (gBrowserState->pageMode) {
    case 1:
    case 2:
        /* Session answer: send the connection id and the user id (kind 1 uses the one typed when it differs). */
        clear_form_query();
        if (BrowserForm_Add(gConnectionIdField, gMmbbData->connectionId) < 0) {
            return -2;
        }
        switch (gBrowserState->pageMode) {
        case 1:
            if ((u8)gBrowserState->formLoginId[0] != 0 &&
                strcmp((char *)(u32)gBrowserState->formLoginId, gMmbbData->userId) != 0) {
                added = BrowserForm_Add(gUserIdField, gBrowserState->formLoginId);
            } else {
                added = BrowserForm_Add(gUserIdField, gMmbbData->userId);
            }
            if (added < 0) {
                return -2;
            }
            break;
        case 2:
            if (BrowserForm_Add(gUserIdField, gMmbbData->userId) < 0) {
                return -2;
            }
            break;
        }
        /* Send them, count the send, and wait for the answer on a black page. */
        SetNextURL(gMmbbData->sessionUrl);
        BrowserReq_Post((char **)gBrowserWork->urlWork);
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 1;
#endif
        gBrowserWork->startPosts++;
        To_BodyMain_RcvSrc();
        gBrowserState->bgColor = 0xFF000000;
        return 1;
    /* Server list or result: keep the id typed, count the servers (the count is not used afterwards) and end the
       portal. */
    case 4:
    case 5:
        if ((u8)gBrowserState->formLoginId[0] != 0 &&
            strcmp((char *)(u32)gBrowserState->formLoginId, gMmbbData->userId) != 0) {
            strcpy(gMmbbData->userId, gBrowserState->formLoginId);
        }
        for (i = 0; i < 10; i++) {
            if ((u8)gMmbbData->serverAddr[i][0] == 0) {
                break;
            }
        }
        To_QuitMain_Init(5);
        return 0;
    case 6:
    case 7:
        return 2;
    default:
        return -9;
    }
}

/* Texts this file uses. */
char gLinkExit[] = "mmbb://EXIT;";
char gLinkArgSeparator[] = ";";
char gAnchorMark[] = "#";

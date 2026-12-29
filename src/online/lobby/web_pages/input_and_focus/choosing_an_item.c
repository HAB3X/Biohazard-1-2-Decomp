/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > choosing_an_item.c */
/* NETWK.BIN: choosing an item of the browser's page.
   PageObj_Activate decides by the item's type whether it can take the focus. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "online_lobby_network_settings_decls.h"

s32 Page_ScrollToItem(u16 item, s32 scrollToIt);
int strcmp(const char *, const char *);

/* Gives the item the focus, and returns 1 from the caller when Page_ScrollToItem took it. */
#define FOLLOW_ITEM(item, scrollToIt) \
    gBrowserWork->cursorOnLink = 1; \
    if (scrollToIt) { \
        play_cursor_sound(); \
    } \
    if (Page_ScrollToItem(item, scrollToIt) != 0) { \
        return 1; \
    }

/* PageObj_Activate: tries to put the pointer of the lobby's web page viewer on one thing on the page.

   Only some things can be pointed at: links, buttons, boxes to type in. In: item, the thing's number; scrollToIt,
   not 0 to play the "cursor moved" sound and scroll the page so the thing shows (0 refuses a thing that is off the
   unscrolled view). The thing's type (the PAGE_OBJ_ list in capcom/browser.h, numbers below) decides: submit and
   reset buttons, page buttons, boxes to type in, password boxes, radio buttons and check boxes (types 3 to 7, 11 and
   12) always; a drop-down list (8) only for the list itself, once closed (its sub-kind 11, PAGE_SELECT_CLOSED), not
   its options; a picture (13) only when it is a picture with links on it (sub-kind 3, PAGE_IMG_MAP) or a form's
   picture button (5, PAGE_IMG_INPUT); struck-out or underlined text (17, 18) only when it leads somewhere; a link (2)
   unless it is the second half of the link just before it (same target). FOLLOW_ITEM also marks the pointer as on a
   link, even when the page does not move. Out: 1 when the pointer is now on the thing; 0 when not.
   Runs when the focus moves (Page_Navigate, with the sound and scroll) and when a page object is added (Draw_Cmd,
   without), to find which object the pointer can reach. */
s32 PageObj_Activate(u16 item, s32 scrollToIt) {
    BrowserObj *link = (BrowserObj *)gBrowserWork->pageObj[item];
    BrowserObj *prev;

    switch (link->kind) {
    case 13:
        switch (link->active) {
        case 3:
        case 5:
            FOLLOW_ITEM(item, scrollToIt);
        }
        return 0;
    case 17:
    case 18:
        if ((u8)*link->s1 != 0) {
            FOLLOW_ITEM(item, scrollToIt);
        }
        return 0;
    case 8:
        if (link->active != 11) {
            return 0;
        }
        /* fallthrough */
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        FOLLOW_ITEM(item, scrollToIt);
        return 0;
    case 2:
        prev = (BrowserObj *)gBrowserWork->pageObj[item - 1];
        if (prev != NULL && prev->active != 0 && strcmp(prev->s1, link->s1) == 0) {
            return 0;
        }
        FOLLOW_ITEM(item, scrollToIt);
        return 0;
    }
    return 0;
}

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > choosing_an_item.c */
/* NETWK.BIN: choosing an item of the browser's page.
   PageObj_Activate decides by the item's type whether it can take the focus.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_browser.h"
#include "online_lobby_network_settings_decls.h"

/* The members of a page item this file reads: the page object (BrowserObj in capcom/browser.h) seen another way. */
typedef struct {
    u8 kind;                        /* 0x00: the object's sub-kind (BrowserObj.active: PAGE_IMG_*, PAGE_SELECT_*) */
    u8 unk1;                        /* not read here (BrowserObj.visible) */
    u8 type;                        /* 0x02: the object's kind (BrowserObj.kind: PAGE_OBJ_*) */
    u8 unk3[0x60 - 3];              /* not read here */
    u8 *target;                     /* 0x60: where a link leads (BrowserObj.s1) */
} NetBsLink;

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
   without), to find which object the pointer can reach.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 PageObj_Activate(u16 item, s32 scrollToIt) {
    NetBsLink *link = (NetBsLink *)gBrowserWork->pageObj[item];
    NetBsLink *prev;

    switch (link->type) {
    case 13:
        switch (link->kind) {
        case 3:
        case 5:
            FOLLOW_ITEM(item, scrollToIt);
        }
        return 0;
    case 17:
    case 18:
        if (*link->target != 0) {
            FOLLOW_ITEM(item, scrollToIt);
        }
        return 0;
    case 8:
        if (link->kind != 11) {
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
        prev = (NetBsLink *)gBrowserWork->pageObj[item - 1];
        if (prev != NULL && prev->kind != 0 && strcmp((const char *)prev->target, (const char *)link->target) == 0) {
            return 0;
        }
        FOLLOW_ITEM(item, scrollToIt);
        return 0;
    }
    return 0;
}

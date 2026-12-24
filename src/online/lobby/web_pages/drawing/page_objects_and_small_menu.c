/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > page_objects_and_small_menu.c */
/* NETWK.BIN: two of the browser's draw tasks (BrowserObj.draw): the page's objects and a three-line menu.
   DlgPage_Draw draws the page: every item's background from the last to the first, then each item, shading the
   chosen one. DlgMenu_Draw draws the menu window. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "engine_text_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"



/* match: the game's code for the functions below comes out at optimisation level 4 only. */
#pragma optimization_level 4

/* The page's draw task: draws the items' backgrounds from the last one, then the items in order, shading the chosen
   one.
   File 1 JP/US + File 2 only. */
void DlgPage_Draw(BrowserObj *obj) {
    u16 i;
    BrowserObj *item;

    switch (obj->state) {
    case 0:
        return;
    case 1:
        break;
    case 99:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    if (gBrowserState->plain != 0) {
        return;
    }
    for (i = 499; i > 0; i--) {
        item = (BrowserObj *)gBrowserWork->pageObj[i];
        if (item != NULL && item->active != 0) {
            Page_DrawObjBack(item);
        }
    }
    for (i = 1; i < 500; i++) {
        item = (BrowserObj *)gBrowserWork->pageObj[i];
        if (item == NULL || item->active == 0) {
            break;
        }
        Page_DrawObj(item);
        if (gBrowserSub->activeObj == i) {
            f32 y = ((BrowserObj *)gBrowserWork->pageObj[i])->y - (f32)gBrowserState->y;
            f32 x = ((BrowserObj *)gBrowserWork->pageObj[i])->x - (f32)gBrowserState->x;

            Draw_RectClipped(0x400000FF, 1.0f + x, 1.0f + y,
                             ((BrowserObj *)gBrowserWork->pageObj[i])->w + (x - 2.0f),
                             ((BrowserObj *)gBrowserWork->pageObj[i])->h + (y - 1.0f));
        }
    }
    Page_DrawDropList(gBrowserSub->activeObj);
    Font_DoNothing();
}

/* DlgMenu_Draw: draws the small menu of the lobby's web browser. The online lobby shows pages from Capcom's
   server with a small web browser; this is the little window with three choices that the browser puts over a page
   ("Dlg" is short for dialog, a small window that asks something).

   What the player sees: a window 200 dots wide with three lines of text, and a thin box around the line the
   cursor is on.

   When the game runs it. Every frame while the window exists; the browser keeps a list of things to draw ("page
   objects") and this is the drawing job of one of them. `obj` is that object: where the window is and its state.

   The states (obj->state): 0 only the page behind is drawn, with its fade; 1 the window is drawn too; 99 the
   window is finished and its object is thrown away.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. File 1's European disc has no online play. */
void DlgMenu_Draw(BrowserObj *obj) {
    u8 i;
    f32 y;

    switch (obj->state) {
    case 0:
    case 1:
        /* Draw the page's frame and its fade behind the window. In state 0 that is all. */
        draw_page_frame_and_fade();
        if (obj->state == 0) {
            return;
        }
        break;
    case 99:
        /* The window is done: give its object back and count it as freed. */
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    /* The window's size, and its frame (which starts 20 dots above the first line). */
    obj->w = 200.0f;
    obj->h = 110.0f;
    drawDialogMenu(obj->x, obj->y - 20.0f, obj->x + obj->w, obj->y + obj->h);
    /* The three choices, 20 dots apart. Their words are lines 0 to 2 of the browser's text table 3. */
    for (i = 0; i < 3; i++) {
        y = 20.0f + obj->y + (s32)i * 20;
        Page_DrawTextLine(0, -1, 0, 20, 40.0f + obj->x, y, BsStrtblGet(3, i));
    }
    Font_DoNothing();
    /* The thin box around the choice the cursor is on (dlgCursor counts the choices from 1: the box sits one line
       lower for each). */
    y = obj->y + (gBrowserSub->dlgCursor * 20);
    Page_DrawThinFrame(-1, 40.0f + obj->x - 2.0f, y - 2.0f, 2.0f + (160.0f + obj->x), 2.0f + (20.0f + y));
}

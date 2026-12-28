/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > page_objects_and_small_menu.c */
/* NETWK.BIN: two of the lobby web browser's draw jobs (each page object, a thing the browser keeps and draws, has one
   in BrowserObj.draw). DlgPage_Draw draws the page: every item's background from the last to the first, then each item,
   shading the chosen one. DlgMenu_Draw draws the small three-line menu window over the page. Both run every frame; an
   object's state 0 is hidden, 1 drawn, 99 finished (the object is given back).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "engine_text_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"



/* match: the functions below rebuild the original only with the compiler's level 4 settings. */
#pragma optimization_level 4

/* Draws the web page the player is looking at, every frame: first every item's background (from item 499 down to 1, so
   the first items' backgrounds end on top), then the items themselves in order, with a faint see-through blue (colour
   0x400000FF: blue at a quarter strength) over the one the cursor has chosen, then any open drop-down list. Nothing is
   drawn on a plain page (one of the game's data pages, which set_csv_block_kind marks plain). State 0 draws nothing;
   99 gives the object back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgPage_Draw(BrowserObj *obj) {
    u16 i;
    BrowserObj *item;

    /* The object's state: 0 hidden, 1 drawn, 99 finished (give the object back and count it). */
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
    /* The backgrounds, last item first (item 0 is the page itself). */
    for (i = 499; i > 0; i--) {
        item = (BrowserObj *)gBrowserWork->pageObj[i];
        if (item != NULL && item->active != 0) {
            Page_DrawObjBack(item);
        }
    }
    /* The items in order, up to the first empty slot; the chosen one gets the shade, 1 dot inside its edges and shifted
       by the page's scroll. */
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
    /* An open drop-down list goes on top of everything. */
    Page_DrawDropList(gBrowserSub->activeObj);
    Font_DoNothing();
}

/* Draws the lobby web browser's small menu: a window 200 dots wide and 110 high with three choices (back to the page,
   leave, close; lines 0 to 2 of the browser's text table 3), and a thin box round the choice under the cursor. Runs
   every frame while the menu is open (the player opened it over a page). State 0 draws only the page's frame and fade
   behind it; 99 gives the object back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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
    obj->w = F1_US(200.0f, 210.0f);
    obj->h = 110.0f;
    drawDialogMenu(obj->x, obj->y - 20.0f, obj->x + obj->w, obj->y + obj->h);
    /* The three choices, 20 dots apart. Their words are lines 0 to 2 of the browser's text table 3. */
    for (i = 0; i < 3; i++) {
        y = 20.0f + obj->y + (s32)i * 20;
        Page_DrawTextLine(0, -1, 0, 20, F1_US(40.0f, 20.0f) + obj->x, y, BsStrtblGet(3, i));
    }
    Font_DoNothing();
    /* The thin box around the choice the cursor is on (dlgCursor counts the choices from 1: the box sits one line
       lower for each). */
    y = obj->y + (gBrowserSub->dlgCursor * 20);
    Page_DrawThinFrame(-1, F1_US(40.0f, 20.0f) + obj->x - 2.0f, y - 2.0f, 2.0f + (F1_US(160.0f, 190.0f) + obj->x), 2.0f
                       + (20.0f + y));
}

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > page_background.c */
/* NETWK.BIN: a web page's tiled background in the lobby's browser: finding it on the page, and drawing it. A page's
   <BODY> background image is one of the page's objects (things the browser keeps and draws). Every frame
   DlgBackImg_Update looks for it until the image has loaded (or failed), then copies its texture slot (where the loaded
   picture is kept) and size into the background's own object, which DlgBackImg_Draw draws: the browser's plain picture
   first, then the image repeated across the 640 by 448 screen.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"


/* The sizes of the loaded page textures, by slot. */
#define IMAGE_W(n) (gBrowserWork->texWidth[n])
#define IMAGE_H(n) (gBrowserWork->texHeight[n])

/* Finds the page's background image and takes its picture and size once it has loaded, every frame while a page is up.
   The background's own state: hidden while it waits or when there is no image (or it failed to load), drawn once it has
   loaded, finished (99) when the page closes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgBackImg_Update(BrowserObj *back) {
    u16 i;
    u8 used;
    NetBrowserWork *work;

    switch (gBrowserWork->dlgBackImgState) {
    case BDLG_BACK_FIND:
        /* Waiting: look through the page's objects, up to the first empty slot, for the <BODY> image. */
        back->state = 0;
        work = gBrowserWork;
        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
            BrowserObj *item = (BrowserObj *)work->pageObj[i];

            if (item == NULL || (used = item->active) == 0) {
                break;
            }
            if (item->kind == PAGE_OBJ_IMAGE && used == PAGE_IMG_BODY_BACK) {
                switch (item->sub) {
                case 0:
                case PAGE_IMG_REQUESTED:
                    /* Not loaded yet: look again next frame. */
                    return;
                case PAGE_IMG_LOADED:
                    /* Loaded: take its picture, its fixed flag (field) and its size, and show it. */
                    back->tex = item->tex;
                    back->field = ((BrowserObj *)gBrowserWork->pageObj[i])->field;
                    back->w = IMAGE_W(back->tex);
                    back->h = IMAGE_H(back->tex);
                    gBrowserWork->dlgBackImgState = BDLG_BACK_SHOWN;
                    return;
                case PAGE_IMG_FAILED:
                    /* Failed: no background. */
                    gBrowserWork->dlgBackImgState = BDLG_BACK_NONE;
                    return;
                }
            }
        }
        break;
    case BDLG_BACK_NONE:
        /* The background's state from here: none hidden, shown drawn, close finished. */
        back->state = 0;
        break;
    case BDLG_BACK_SHOWN:
        back->state = 1;
        break;
    case BDLG_BACK_CLOSE:
        back->state = 99;
        break;
    }
}

/* Draws the page's background every frame: the browser's plain picture over the whole screen first (unless the page's
   style has bit 0x200, PAGE_STYLE_NO_MSG_ICON, or the page is closing), then the image repeated across the 640 by 448
   screen. A fixed background (field set) stays put; otherwise it moves with the page's scroll. It stops after 512
   tiles.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgBackImg_Draw(BrowserObj *back) {
    f32 x;
    f32 y;
    u16 count;

    if (!((gBrowserState->style & 0x200) >> 9) && gBrowserWork->dlgBackImgState != BDLG_BACK_CLOSE) {
        Prim_DrawSprite(-1, PageTex_Get(1), 0, 0, 640, 448, 0, 0, 256, 224);
    }
    /* State 0 hidden, 1 drawn, 99 finished (give the object back and count it). */
    switch (back->state) {
    case 0:
        return;
    case 1:
        break;
    case 99:
        PageObj_Free(back);
        gBrowserWork->freedObjs++;
        return;
    }
    /* No picture in the slot: nothing to draw. */
    if (gBrowserWork->texHandle[back->tex] == 0) {
        return;
    }
    count = 0;
    /* The first row starts at the page's top margin, moved up by the scroll unless the background is fixed. */
    if (back->field != 0) {
        y = gBrowserState->marginTop;
    } else {
        y = gBrowserState->marginTop - (s16)gBrowserState->y % (s16)(back->y + back->h);
    }
    for (; y < 448.0f; y += back->h) {
        if (back->field != 0) {
            x = gBrowserState->marginLeft;
        } else {
            x = gBrowserState->marginLeft - (s16)gBrowserState->x % (s16)(back->x + back->w);
        }
        /* One row of tiles across the screen; at most 512 tiles in all. */
        for (; x < 640.0f; x += back->w) {
            if (++count > 512) {
                return;
            }
            Page_DrawImage(back->tex, x, y, back->w, back->h, 0, 0);
        }
    }
}

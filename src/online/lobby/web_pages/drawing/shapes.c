// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > shapes.c */
/* NETWK.BIN: draws the online lobby's web pages (the news, rankings and help pages the game shows from the server). A
   page is a list of objects (text, links, buttons, text boxes, images, tables and cells), each with its place on the
   page. The page view is the part of the page on screen; scrolling moves the page under it. This file draws the shapes
   the pages are made of: rectangles, lines, triangles, frames and pieces of the browser's pictures (its "textures": the
   pointer, buttons, boxes and scroll bars are cut from them), and then each page object.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_draw.c, src/lobby/browser_prims.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_dr.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "netwk_ver.h"
#include "capcom/common_9.h"
#include "capcom/net_mode.h"
#include "capcom/item_2.h"
#include "capcom/scene_2.h"
#include "capcom/em_2.h"
#include "capcom/player.h"
#include "capcom/save.h"
#include "capcom/pad_2.h"
#include "capcom/lobby_vobj.h"
#include "capcom/lobby_state.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "capcom/render_state.h"
#include "capcom/ee_stdarg.h"
#include "capcom/browser.h"
#include "capcom/window.h"
#include "capcom/text.h"
#include "capcom/texture.h"
#include "capcom/draw_helpers.h"
#include "capcom/font.h"
#include "netwk_browser.h"
#include "sprite2d.h"
#include "collection_f2.h"
#include "shapes_decls.h"

extern void (*gDrawCallbacks[])(void);
s32 chopLine(f32 *, f32 *, f32 *, f32 *);

/* BsDrawTriangle: Bs stands for lobby web browser.
   Draws a flat triangle of one colour (no picture) through three points, in screen pixels. Draw_TriClipped calls it
   when Page_DrawObjBack draws the edges of the page's tables and cells, every frame the page is drawn.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730030
// src: MH1 0x005E5D50
void BsDrawTriangle(u32 color, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2) {
    PrimTri tri;

    /* Lighting off (setting 1, RS_LIGHTING), so the colour shows as given. */
    BsSetRenderState(1, 0);
    tri.color = color;
    tri.x0 = x0;
    tri.y0 = y0;
    tri.x1 = x1;
    tri.y1 = y1;
    tri.x2 = x2;
    tri.y2 = y2;
    Prim_Tri(&tri);
}

/* Draws the browser each frame (Browser_RunFrame calls it): sets the drawing settings it uses, runs each drawing
   function on the frame's draw list in turn (the list TransSet fills; gDrawCallbackCount is how many), then lets
   things drawn later be hidden behind it again. The settings: see-through parts mix with what is behind; pixels that
   are fully see-through are not drawn at all (the alpha test: only see-through-ness above 0 passes); pictures are
   not smoothed; and nothing drawn writes its depth, so the browser's layers never hide each other by depth, only by
   order.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_browser_draw_callbacks(void) {
    void (**fn)(void);
    s32 n;

    begin_render_pass_once();
    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, 4);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_TEX_FILTER, 0x10000);
    flSetRenderState(RS_ZWRITE, 0);
    for (n = gDrawCallbackCount, fn = gDrawCallbacks; n != 0; n--, fn++) {
        (*fn)();
    }
    flSetRenderState(RS_ZWRITE, 1);
}

/* Draws a filled rectangle of one colour from its top left to its bottom right corner, each corner first kept on the
   640 by 448 screen. The page's boxes, cells, bars and the dimmed screen are drawn with it, every frame they show.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Code note: the colour comes first, as in the line functions; only in this order do the callers rebuild the
   original.

   @bug the top edge is cut back to 640 at most, not to 448 as the bottom edge is, so a rectangle that starts below the
   screen (between 448 and 640) is not pulled back onto it.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00725360
// src: MH1 0x005DBA80
void Draw_RectClipped(s32 color, f32 left, f32 top, f32 right, f32 bottom) {
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;

    x1 = left;
    y1 = top;
    x2 = right;
    y2 = bottom;
    if (x1 < 0.0f) {
        x1 = 0.0f;
    }
    if (y1 < 0.0f) {
        y1 = 0.0f;
    }
    if (!(x2 <= 640.0f)) {
        x2 = 640.0f;
    }
    if (!(y2 <= 448.0f)) {
        y2 = 448.0f;
    }
    if (!(x1 <= 640.0f)) {
        x1 = 640.0f;
    }
    if (!(y1 <= 640.0f)) {
        y1 = 640.0f;
    }
    if (x2 < 0.0f) {
        x2 = 0.0f;
    }
    if (y2 < 0.0f) {
        y2 = 0.0f;
    }
    Prim_DrawRect(color, x1, y1, x2, y2);
}

/* Draws a filled triangle of one colour through three points, unless it is off the screen: nothing is drawn when the
   third point is left of or above the screen, or the first point right of or below it. The points are not moved onto
   the screen. Page_DrawObjBack draws a cell border's corners with it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00725450
// src: MH1 0x005DBB70
void Draw_TriClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2) {
    if (x2 < 0.0f) {
        return;
    }
    if (y2 < 0.0f) {
        return;
    }
    if (!(x0 <= 640.0f)) {
        return;
    }
    if (!(y0 <= 448.0f)) {
        return;
    }
    BsDrawTriangle(color, x0, y0, x1, y1, x2, y2);
}

/* Draws one small mark from the browser's first picture at (x, y): the pointer (its active look when over something it
   can act on; both 3 pixels up and left of the point), a round option button (radio button) or a tick box, off or on.
   Other kinds draw nothing.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007254C0
void Page_DrawMark(u8 kind, f32 x, f32 y) {
    switch (kind) {
    case PAGE_WIDGET_POINTER:
        Prim_DrawSprite(-1, PageTex_Get(0), -3.0f + x, -3.0f + y, 32, 32, 193, 65, 224, 96);
        break;
    case PAGE_WIDGET_POINTER_ACTIVE:
        Prim_DrawSprite(-1, PageTex_Get(0), -3.0f + x, -3.0f + y, 32, 32, 161, 65, 192, 96);
        break;
    case PAGE_WIDGET_RADIO_OFF:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 224, 192, 240, 208);
        break;
    case PAGE_WIDGET_RADIO_ON:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 240, 192, 256, 208);
        break;
    case PAGE_WIDGET_CHECK_OFF:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 224, 208, 240, 224);
        break;
    case PAGE_WIDGET_CHECK_ON:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 240, 208, 256, 224);
        break;
    }
}

/* Draws one piece of the browser's look at (x, y), w wide and h high, cut from the browser's pictures and tinted by
   color (0: no tint): the status bar, a text box, a button (up or pressed), the scroll arrows, tracks and thumbs (the
   part you drag; drawn in three pieces when long enough), a closed drop-down list, and the image buttons' highlights.
   Nothing is drawn 32 or more pixels above the screen or below its bottom. The pointer draws nothing here
   (Page_DrawMark draws it). Most kinds use only one of w and h, or neither.
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 2 moved two of the image-button highlights' pieces.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Page_DrawWidget (mh2-decomp, CC0): src/lobby/browser_draw.c, with Outbreak's highlights and screen test
void Page_DrawWidget(u8 kind, f32 x, f32 y, f32 w, f32 h, s32 color) {
    /* Off the screen: nothing to draw. */
    if (y < -32.0f || !(y <= 448.0f)) {
        return;
    }
    if (color == 0) {
        color = -1;
    }
    switch (kind) {
    case PAGE_WIDGET_IMGBTN_1:
        /* The image buttons' highlights. */
#ifdef VERSION_F2
        Prim_DrawSprite(color, PageTex_Get(0), x - 2.0f, y - 1.0f, 22, 29, 42, 32, 65, 65);
#else
        Prim_DrawSprite(color, PageTex_Get(0), x - 2.0f, y - 1.0f, 22, 29, 42, 32, 59, 65);
#endif
        Prim_DrawSprite(color, PageTex_Get(0), 18.0f + x, y - 1.0f, 82, 29, 64, 32, 97, 65);
        Prim_DrawSprite(color, PageTex_Get(0), 100.0f + x, y - 1.0f, 16, 29, 112, 32, 129, 65);
        break;
    case PAGE_WIDGET_IMGBTN_2:
#ifdef VERSION_F2
        Prim_DrawSprite(color, PageTex_Get(0), x - 1.0f, y, 22, 32, 42, 32, 65, 65);
        Prim_DrawSprite(color, PageTex_Get(0), 19.0f + x, y, 222, 32, 64, 32, 97, 65);
#else
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 22, 32, 42, 32, 65, 65);
        Prim_DrawSprite(color, PageTex_Get(0), 20.0f + x, y, 220, 32, 64, 32, 97, 65);
#endif
        Prim_DrawSprite(color, PageTex_Get(0), 240.0f + x, y, 16, 32, 112, 32, 129, 65);
        break;
    case PAGE_WIDGET_IMGBTN_3:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, F1_US(221, 222), 30, 0, 192, 222, 223);
        break;
    case PAGE_WIDGET_IMGBTN_4:
        Prim_DrawSprite(color, PageTex_Get(1), x, y, 221, 30, 0, 0, 221, 30);
        break;
    case PAGE_WIDGET_BUTTON_PRESSED:
        /* Buttons, the text box and the status bar: a left end, a right end and a stretched middle. */
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 20, 20, 0, 64, 32, 96);
        Prim_DrawSprite(color, PageTex_Get(0), x + w - 20.0f, y, 20, 20, 32, 64, 64, 96);
        Prim_DrawSprite(color, PageTex_Get(0), 16.0f + x, y, w - 32.0f, 20, 16, 64, 32, 96);
        break;
    case PAGE_WIDGET_BUTTON:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 20, 20, 0, 96, 32, 128);
        Prim_DrawSprite(color, PageTex_Get(0), x + w - 20.0f, y, 20, 20, 32, 96, 64, 128);
        Prim_DrawSprite(color, PageTex_Get(0), 16.0f + x, y, w - 32.0f, 20, 16, 96, 32, 128);
        break;
    case PAGE_WIDGET_TEXT_BOX:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 20, 20, 0, 128, 32, 160);
        Prim_DrawSprite(color, PageTex_Get(0), x + w - 20.0f, y, 20, 20, 32, 128, 64, 160);
        Prim_DrawSprite(color, PageTex_Get(0), 4.0f + x, y, w - 4.0f, 20, 16, 128, 32, 160);
        break;
    case PAGE_WIDGET_STATUS_BAR:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 20, 20, 0, 160, 32, 192);
        Prim_DrawSprite(color, PageTex_Get(0), x + w - 20.0f, y, 20, 20, 32, 160, 64, 192);
        Prim_DrawSprite(color, PageTex_Get(0), x - 1.0f, y, w - 1.0f, 20, 16, 160, 32, 192);
        break;
    case PAGE_WIDGET_ARROW_UP:
        /* The scroll arrows; pressed, the same picture turned round. */
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 224, 64, 256, 96);
        break;
    case PAGE_WIDGET_ARROW_DOWN:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 224, 96, 256, 128);
        break;
    case PAGE_WIDGET_ARROW_LEFT:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 224, 128, 256, 160);
        break;
    case PAGE_WIDGET_ARROW_RIGHT:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 224, 160, 256, 192);
        break;
    case PAGE_WIDGET_ARROW_UP_PRESSED:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 256, 128, 224, 96);
        break;
    case PAGE_WIDGET_ARROW_DOWN_PRESSED:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 256, 96, 224, 64);
        break;
    case PAGE_WIDGET_ARROW_LEFT_PRESSED:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 256, 192, 224, 160);
        break;
    case PAGE_WIDGET_ARROW_RIGHT_PRESSED:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 256, 160, 224, 128);
        break;
    case PAGE_WIDGET_SELECT:
        /* A closed drop-down list: a text box with a down arrow at its right. */
        Page_DrawWidget(PAGE_WIDGET_TEXT_BOX, x, y, w, h, 0);
        Page_DrawWidget(PAGE_WIDGET_ARROW_DOWN, x + w - 16.0f, 1.0f + y, 16.0f, h, 0);
        break;
    case PAGE_WIDGET_SELECT_PRESSED:
        Page_DrawWidget(PAGE_WIDGET_TEXT_BOX, x, y, w, h, 0);
        Page_DrawWidget(PAGE_WIDGET_ARROW_DOWN_PRESSED, x + w - 16.0f, 1.0f + y, 16.0f, h, 0);
        break;
    case PAGE_WIDGET_VTHUMB:
        /* The scroll bars' thumbs and tracks; a long thumb as two ends and a stretched middle. */
        if (h < 32.0f) {
            Prim_DrawSprite(color, PageTex_Get(0), x, y, w, h, 96, 64, 128, 96);
            break;
        }
        Prim_DrawSprite(color, PageTex_Get(0), x, y, w, 16, 96, 64, 128, 79);
        Prim_DrawSprite(color, PageTex_Get(0), x, y + h - 16.0f, w, 16, 96, 80, 128, 96);
        Prim_DrawSprite(color, PageTex_Get(0), x, 16.0f + y, w, h - 32.0f, 96, 72, 128, 87);
        break;
    case PAGE_WIDGET_VTRACK:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, w, h, 128, 64, 160, 96);
        break;
    case PAGE_WIDGET_HTHUMB:
        if (w < 32.0f) {
            Prim_DrawSprite(color, PageTex_Get(0), x, y, w, h, 96, 64, 128, 96);
            break;
        }
        Prim_DrawSprite(color, PageTex_Get(0), x, y, 16, h, 96, 64, 111, 96);
        Prim_DrawSprite(color, PageTex_Get(0), x + w - 16.0f, y, 16, h, 112, 64, 128, 96);
        Prim_DrawSprite(color, PageTex_Get(0), 16.0f + x, y, w - 32.0f, h, 104, 64, 119, 96);
        break;
    case PAGE_WIDGET_HTRACK:
        Prim_DrawSprite(color, PageTex_Get(0), x, y, w, h, 64, 64, 96, 96);
        break;
    case PAGE_WIDGET_POINTER:
    case PAGE_WIDGET_POINTER_ACTIVE:
        break;
    }
}

/* Draws a loaded page picture whole at (x, y), stretched to w by h, in screen pixels. srcW and srcH are not used: the
   picture's own size is read from the browser's notes on the loaded pictures instead.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_DrawImage(u16 texSlot, f32 x, f32 y, f32 w, f32 h, s32 srcW, s32 srcH) {
    Prim_DrawSprite(-1, gBrowserWork->texHandle[texSlot], x, y, w, h, 0, 0, gBrowserWork->texWidth[texSlot],
                    gBrowserWork->texHeight[texSlot]);
}

/* Draws a dialog box's frame: four 32-pixel corners, with the edges and the middle stretched between them.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void drawDialogMenu(f32 x0, f32 y0, f32 x1, f32 y1) {
    f32 w = x1 - x0 - 64.0f;
    f32 h = y1 - y0 - 64.0f;
    f32 yt;

    Prim_DrawSprite(-1, PageTex_Get(0), x0, y0, 32, 32, 2, 2, 34, 34);
    Prim_DrawSprite(-1, PageTex_Get(0), 32.0f + x0, y0, w, 32, 34, 2, 40, 34);
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, y0, 32, 32, 34, 2, 2, 34);
    yt = 32.0f + y0;
    Prim_DrawSprite(-1, PageTex_Get(0), x0, yt, 32, h, 2, 24, 34, 40);
    Prim_DrawSprite(-1, PageTex_Get(0), 32.0f + x0, yt, w, h, 24, 24, 32, 32);
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, yt, 32, h, 34, 26, 2, 40);
    Prim_DrawSprite(-1, PageTex_Get(0), x0, y1 - 32.0f, 32, 32, 2, 34, 34, 2);
    Prim_DrawSprite(-1, PageTex_Get(0), 32.0f + x0, y1 - 32.0f, w, 32, 34, 34, 40, 2);
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, y1 - 32.0f, 32, 32, 34, 34, 2, 2);
}

/* Draws a vertical line one pixel wide: keeps the rectangle on the screen (chopLine) and, unless it is off it, draws it
   one pixel wider and taller.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Draw_VLineClipped(u32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (chopLine(&x0, &y0, &x1, &y1) != 0) {
        Prim_DrawRect(color, x0, y0, 1.0f + x1, 1.0f + y1);
    }
}

/* Draws a horizontal line one pixel high: keeps the rectangle from (x0, y0) to (x1, y1) on the screen (chopLine) and,
   unless it is off it, draws it one pixel taller. Every caller passes the same y twice.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00726550
// src: MH1 0x005DCEF0
void Draw_HLineClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (chopLine(&x0, &y0, &x1, &y1) != 0) {
        Prim_DrawRect(color, x0, y0, x1, 1.0f + y1);
    }
}

/* Draws a frame, thickness pixels thick, around a rectangle, kept inside the page view (the page's margins and its 584
   by 380 view); nothing is drawn when the top left corner is right of or below the view. It frames the object the
   cursor is on. Both branches of the style test are the same; the test stays as the game's code has it.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007265C0
void Page_DrawFrame(s32 color, s32 thickness, f32 x0, f32 y0, f32 x1, f32 y1) {
    BrowserState *pageState = gBrowserState;
    s16 left = pageState->marginLeft;
    s16 top;

    /* Keep the corners inside the margins. */
    if (x0 < left) {
        x0 = left;
    }
    top = pageState->marginTop;
    if (y0 < top) {
        y0 = top;
    }
    if (x1 > 640 - pageState->marginRight) {
        x1 = (s16)(640 - pageState->marginRight);
    }
    if (y1 > 448 - pageState->marginBottom) {
        y1 = (s16)(448 - pageState->marginBottom);
    }
    if ((pageState->style & PAGE_STYLE_STATUS_BAR) >> 2 && (pageState->style & PAGE_STYLE_VSCROLL) >> 1) {
        if (x0 > left + PAGE_VIEW_W - 1) {
            return;
        }
        if (y0 > top + PAGE_VIEW_H - 1) {
            return;
        }
        if (x1 > left + PAGE_VIEW_W) {
            x1 = (s16)(left + PAGE_VIEW_W);
        }
        if (y1 > top + PAGE_VIEW_H) {
            y1 = (s16)(top + PAGE_VIEW_H);
        }
    } else {
        if (x0 > left + PAGE_VIEW_W - 1) {
            return;
        }
        if (y0 > top + PAGE_VIEW_H - 1) {
            return;
        }
        if (x1 > left + PAGE_VIEW_W) {
            x1 = (s16)(left + PAGE_VIEW_W);
        }
        if (y1 > top + PAGE_VIEW_H) {
            y1 = (s16)(top + PAGE_VIEW_H);
        }
    }
    /* The four sides: top, right, bottom, left. */
    Prim_DrawRect(color, x0, y0, x1, y0 + thickness);
    Prim_DrawRect(color, x1 - thickness, y0, x1, y1);
    Prim_DrawRect(color, x0, y1 - thickness, x1, y1);
    Prim_DrawRect(color, x0, y0, x0 + thickness, y1);
}

/* Draws a one-pixel frame around a rectangle, its corners kept inside the page's margins. It frames the drop-down list,
   an image not yet loaded and the choice in the browser's menu box.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007268C0
void Page_DrawThinFrame(s32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    BrowserState *pageState = gBrowserState;

    if (x0 < pageState->marginLeft) {
        x0 = pageState->marginLeft;
    }
    if (y0 < pageState->marginTop) {
        y0 = pageState->marginTop;
    }
    if (x1 > 640 - pageState->marginRight) {
        x1 = (s16)(640 - pageState->marginRight);
    }
    if (y1 > 448 - pageState->marginBottom) {
        y1 = (s16)(448 - pageState->marginBottom);
    }
    Prim_DrawRect(color, x0, y0, x1, 1.0f + y0);
    Prim_DrawRect(color, x1 - 1.0f, y0, x1, y1);
    Prim_DrawRect(color, x0, y1 - 1.0f, x1, y1);
    Prim_DrawRect(color, x0, y0, 1.0f + x0, y1);
}

/* Keeps a rectangle (its corners at *x0, *y0 and *x1, *y1) on the 640 by 448 screen, moving its edges in place. Out: 1,
   or 0 when it lies wholly off the screen. The line functions call it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072AAF0
// src: MH1 0x005E0ED0
s32 chopLine(f32 *x0, f32 *y0, f32 *x1, f32 *y1) {
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    left = *x0;
    if (left < 0.0f) {
        *x0 = 0.0f;
    } else if (!(left <= 640.0f)) {
        return 0;
    }
    right = *x1;
    if (right < 0.0f) {
        return 0;
    }
    if (!(right <= 640.0f)) {
        *x1 = 640.0f;
    }
    top = *y0;
    if (top < 0.0f) {
        *y0 = 0.0f;
    } else if (!(top <= 448.0f)) {
        return 0;
    }
    bottom = *y1;
    if (bottom < 0.0f) {
        return 0;
    }
    if (!(bottom <= 448.0f)) {
        *y1 = 448.0f;
    }
    return 1;
}

/* Darkens the whole screen with a half see-through black rectangle, to dim the page behind a dialog
   (draw_page_frame_and_fade calls it).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072A590
// src: MH1 0x005E09D0
void drawScreenFilter(void) {
    Draw_RectClipped(BROWSER_DIM, 0.0f, 0.0f, 640.0f, 448.0f);
}

/* Draws a page object's background, before the objects themselves (DlgPage_Draw calls it for each object, last to
   first), when it lies on the page view: a table's colour and, with a border, a one-pixel raised edge (a bevel: light
   on two sides, dark on the other two); a cell's fill, or its border (a bevel, or one colour); a loaded background
   picture of a table or cell, repeated across it. The light edges are grey on a white page. Runs every frame the page
   is drawn.
   Name: from Monster Hunter 2's decomp.
   Code note: the order of the working values below, and the colour value used only for the first rectangle, are
   kept as they are so the code rebuilds the original.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00726C30
void Page_DrawObjBack(BrowserObj *pageObj) {
    f32 innerY;
    f32 x0;
    f32 innerX;
    f32 y0;
    f32 x;
    f32 y;
    f32 x1;
    f32 y1;
    s32 scrollX;
    s32 kind;
    s32 color; /* the test and the first rectangle; the others read pageObj->color again, as the game does */
    BrowserState *pageState;

    /* Only tables, cells and loaded cell backgrounds have a background. */
    kind = pageObj->kind;
    switch (kind) {
    case PAGE_OBJ_CELL:
    case PAGE_OBJ_TABLE:
        break;
    case PAGE_OBJ_IMAGE:
        if (pageObj->sub == PAGE_IMG_LOADED && pageObj->active == PAGE_IMG_CELL_BACK) {
            break;
        }
        /* falls through: any other image is not drawn here */
    default:
        return;
    }
    /* Skip it when it is off the page view; else turn its place into a place on screen. */
    pageState = gBrowserState;
    scrollX = pageState->x;
    x = pageObj->x;
    if (!(x <= (f32)(scrollX + 640 - pageState->marginRight))) {
        return;
    }
    if (x < (f32)scrollX - pageObj->w) {
        return;
    }
    y = pageObj->y;
    if (y < (f32)pageState->y - pageObj->h) {
        return;
    }
    if (!(y <= (f32)(pageState->y + 428))) {
        return;
    }
    x0 = x - (f32)scrollX;
    y0 = y - (f32)pageState->y;
    x1 = x0 + pageObj->w;
    y1 = y0 + pageObj->h;
    switch (kind) {
    case PAGE_OBJ_IMAGE:
        /* A background picture: repeat it across the object. */
        Page_TileImage(pageObj, pageObj->tex);
        return;
    case PAGE_OBJ_CELL:
        switch (pageObj->sub) {
        case PAGE_CELL_BORDER:
            /* A cell's border: no colour gives a bevel (corners cut with triangles), else one colour. */
            if (pageObj->field == 0) {
                return;
            }
            color = pageObj->color;
            if (color <= 0) {
                if (pageState->bgColor == -1) {
                    Draw_RectClipped(BROWSER_BEVEL_LIGHT, x0, y0, x0 + (f32)(u32)pageObj->field, y1);
                    Draw_RectClipped(BROWSER_BEVEL_LIGHT, x0, y0, x1, y0 + (f32)(u32)pageObj->field);
                } else {
                    Draw_RectClipped(-1, x0, y0, x0 + (f32)(u32)pageObj->field, y1);
                    Draw_RectClipped(-1, x0, y0, x1, y0 + (f32)(u32)pageObj->field);
                }
                Draw_RectClipped(BROWSER_BEVEL_DARK, x1 - (f32)(u32)pageObj->field, y0 + (f32)(u32)pageObj->field, x1,
                                 y1);
                Draw_RectClipped(BROWSER_BEVEL_DARK, x0 + (f32)(u32)pageObj->field, y1 - (f32)(u32)pageObj->field, x1,
                                 y1);
                Draw_TriClipped(BROWSER_BEVEL_DARK, x0, y1, x0 + (f32)(u32)pageObj->field, y1,
                                x0 + (f32)(u32)pageObj->field, y1 - (f32)(u32)pageObj->field);
                Draw_TriClipped(BROWSER_BEVEL_DARK, x1, y0, x1, y0 + (f32)(u32)pageObj->field,
                                x1 - (f32)(u32)pageObj->field, y0 + (f32)(u32)pageObj->field);
                return;
            } else {
                Draw_RectClipped(color | 0xFF000000, x0, y0, x0 + (f32)(u32)pageObj->field, y1);
                Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y0 + (f32)(u32)pageObj->field);
                Draw_RectClipped(pageObj->color | 0xFF000000, x1 - (f32)(u32)pageObj->field - 1.0f,
                                 y0 + (f32)(u32)pageObj->field, x1, y1);
                Draw_RectClipped(pageObj->color | 0xFF000000, x0 + (f32)(u32)pageObj->field,
                                 y1 - (f32)(u32)pageObj->field - 1.0f, x1, y1);
            }
            return;
        case PAGE_CELL_FILL:
            /* A cell's fill colour. */
            if (pageObj->color >= 0) {
                Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y1);
                return;
            }
            break;
        }
        break;
    case PAGE_OBJ_TABLE:
        /* A table: its colour, then its bevel when it has a border. */
        if (pageObj->color >= 0) {
            Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y1);
        }
        if (pageObj->field != 0) {
            innerY = 1.0f + y0;
            innerX = 1.0f + x0;
            Draw_HLineClipped(BROWSER_BEVEL_DARK, innerX, innerY, x0 - 1.0f + pageObj->w, innerY);
            Draw_VLineClipped(BROWSER_BEVEL_DARK, innerX, innerY, innerX, y0 - 1.0f + pageObj->h);
            if (gBrowserState->bgColor == -1) {
                Draw_VLineClipped(BROWSER_BEVEL_LIGHT, x1, y0, x1, y1);
                Draw_HLineClipped(BROWSER_BEVEL_LIGHT, x0, y1, x1, y1);
            } else {
                {
                    f32 rightX = x0 - 1.0f + pageObj->w;
                    Draw_VLineClipped(-1, rightX, y0 - 1.0f, rightX, y0 - 1.0f + pageObj->h);
                }
                {
                    f32 bottomY = y0 - 1.0f + pageObj->h;
                    Draw_HLineClipped(-1, x0 - 1.0f, bottomY, x0 - 1.0f + pageObj->w, bottomY);
                }
            }
        }
        break;
    }
}

/* Draws one page object when it lies on the page view (text may start up to 40 pixels above it), and notes whether it
   was drawn (visible). By kind: text; links and underlined text (links underlined when the page asks); struck-out text;
   buttons (drawn pressed until the press timer ends); text and password boxes (the text cut to the box, or asterisks);
   the closed drop-down list; lines across the page (rules); option buttons and tick boxes; pictures (the picture, or a
   frame with its text while it is not loaded). Page_DrawObjBack draws tables and cells.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00727440
void Page_DrawObj(BrowserObj *pageObj) {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 dotRight;
    f32 strikeY;
    u8 size;
    u16 fitLen;
    s32 selectState;
    char buf[640];

    /* Skip objects off the page view (tables and cells are drawn by Page_DrawObjBack). */
    pageObj->visible = 0;
    switch (pageObj->kind) {
    case PAGE_OBJ_IMAGE:
        if (pageObj->active == PAGE_IMG_CELL_BACK) {
            return;
        }
        if (pageObj->active > PAGE_IMG_BODY_BACK) {
            BrowserState *pageState = gBrowserState;
            s32 scrollX = pageState->x;

            if (!(pageObj->x <= (f32)(scrollX + 640 - pageState->marginRight))) {
                return;
            }
            if (pageObj->x < (f32)scrollX - pageObj->w) {
                return;
            }
            if (pageObj->y < (f32)pageState->y - pageObj->h) {
                return;
            }
            if (!(pageObj->y <= (f32)(pageState->y + 428))) {
                return;
            }
        }
        break;
    case PAGE_OBJ_CELL:
    case PAGE_OBJ_TABLE:
        return;
    default: {
        BrowserState *pageState = gBrowserState;
        s32 scrollX = pageState->x;

        if (!(pageObj->x <= (f32)(scrollX + 640 - pageState->marginRight))) {
            return;
        }
        if (pageObj->x < (f32)scrollX - pageObj->w) {
            return;
        }
        if (pageObj->y < (f32)(pageState->y - 40)) {
            return;
        }
        if (!(pageObj->y <= (f32)(pageState->y + 428))) {
            return;
        }
        break;
    }
    }
    /* On the view: note it, and turn its place into a place on screen. */
    pageObj->visible = 1;
    x0 = pageObj->x - (f32)gBrowserState->x;
    y0 = pageObj->y - (f32)gBrowserState->y;
    x1 = x0 + pageObj->w;
    y1 = y0 + pageObj->h;
    switch (pageObj->kind) {
    case PAGE_OBJ_TEXT:
        Page_DrawTextLine(pageObj->palette, pageObj->color, pageObj->field, pageObj->size, x0, y0, pageObj->s1);
        break;
    case PAGE_OBJ_LINK:
        /* A link: its text, underlined when the page asks. */
    case PAGE_OBJ_UNDERLINED:
        Page_DrawTextLine(pageObj->palette, pageObj->color, pageObj->field, pageObj->size, x0, y0, pageObj->s2);
        if ((gBrowserState->style & PAGE_STYLE_UNDERLINE_LINKS) >> 7) {
            Draw_RectClipped(pageObj->color | 0xFF000000, x0, y1 - 2.0f, x1, y1);
        }
        break;
    case PAGE_OBJ_SUBMIT:
        /* A button, up or pressed; a one-letter label sits further in. */
    case PAGE_OBJ_RESET:
    case PAGE_OBJ_BUTTON:
        if (gBrowserWork->pressTimer == 0) {
            pageObj->sub = 0;
        }
        switch (pageObj->sub) {
        case 0:
            Page_DrawWidget(PAGE_WIDGET_BUTTON, x0, y0, pageObj->w, pageObj->h, 0);
            if (strlen(pageObj->s1) == 1) {
                Page_DrawTextLine(pageObj->palette, -1, pageObj->field, pageObj->size, 6.0f + x0, 1.0f + y0,
                                  pageObj->s1);
            } else {
                Page_DrawTextLine(pageObj->palette, -1, pageObj->field, pageObj->size, 3.0f + x0, 1.0f + y0,
                                  pageObj->s1);
            }
            break;
        case 1:
            Page_DrawWidget(PAGE_WIDGET_BUTTON_PRESSED, x0, y0, pageObj->w, pageObj->h, 0);
            Page_DrawTextLine(pageObj->palette, -1, pageObj->field, pageObj->size, 3.0f + x0, 2.0f + y0, pageObj->s1);
            break;
        }
        break;
    case PAGE_OBJ_TEXT_INPUT:
        /* A text box: its text, cut to what fits. */
        Page_DrawWidget(PAGE_WIDGET_TEXT_BOX, x0, y0, pageObj->w, pageObj->h, 0);
        if (strlen(pageObj->s2) == 0) {
            break;
        }
        size = pageObj->size;
        fitLen = pageObj->w;
        if (fitLen < (u32)(size * (strlen(pageObj->s2) + 2)) >> 1) {
            fitLen = fitLen / (size / 2) - 2;
            memcpy(buf, pageObj->s2, fitLen);
            buf[fitLen] = 0;
            Page_DrawTextLine(pageObj->palette, -1, pageObj->field, pageObj->size, 4.0f + x0, 3.0f + y0, buf);
        } else {
            Page_DrawTextLine(pageObj->palette, -1, pageObj->field, size, 4.0f + x0, 3.0f + y0, pageObj->s2);
        }
        break;
    case PAGE_OBJ_PASSWORD:
        /* A password box: asterisks for any text. */
        Page_DrawWidget(PAGE_WIDGET_TEXT_BOX, x0, y0, pageObj->w, pageObj->h, 0);
        if (strlen(pageObj->s2) != 0) {
            Page_DrawTextLine(pageObj->palette, -1, pageObj->field, pageObj->size, 4.0f + x0, 3.0f + y0, "********");
        }
        break;
    case PAGE_OBJ_SELECT:
        /* A closed drop-down list with its chosen text; pressed until the press timer ends. */
        selectState = pageObj->active;
        if ((u32)(selectState - PAGE_SELECT_CLOSED) < 2) {
            if (selectState == PAGE_SELECT_CLOSED) {
                Page_DrawWidget(PAGE_WIDGET_SELECT, x0, y0, pageObj->w, pageObj->h, 0);
            } else {
                Page_DrawWidget(PAGE_WIDGET_SELECT_PRESSED, x0, y0, pageObj->w, pageObj->h, 0);
                if (gBrowserWork->pressTimer == 0) {
                    pageObj->active = PAGE_SELECT_CLOSED;
                }
            }
            Page_DrawTextLine(pageObj->palette, -1, pageObj->field, pageObj->size, 4.0f + x0, 2.0f + y0, pageObj->s1);
        }
        break;
    case PAGE_OBJ_RULE:
        /* A line across the page: a dot, one line, or a black line over a light one. */
        switch ((s16)pageObj->h) {
        case 2:
            if ((s16)pageObj->w == 2) {
                Draw_RectClipped(BROWSER_BLACK, x0, y0, 1.0f + x0, 1.0f + y0);
            } else {
                Draw_HLineClipped(BROWSER_BLACK, x0, y0, x1, y0);
            }
            break;
        case 4:
            if ((s16)pageObj->w == 2) {
                dotRight = 1.0f + x0;
                Draw_RectClipped(BROWSER_BLACK, x0, y0, dotRight, 1.0f + y0);
                Draw_RectClipped(BROWSER_BEVEL_LIGHT, x0, 2.0f + y0, dotRight, 3.0f + y0);
            } else {
                Draw_HLineClipped(BROWSER_BLACK, x0, y0, x1 - 2.0f, y0);
                Draw_HLineClipped(BROWSER_BEVEL_LIGHT, x0, y1 - 2.0f, x1 - 2.0f, y1 - 2.0f);
            }
            break;
        default:
            if ((s16)pageObj->w == 2) {
                Draw_RectClipped(BROWSER_BEVEL_LIGHT, x0, y0, 1.0f + x0, y1 - 2.0f);
            } else {
                Draw_HLineClipped(BROWSER_BLACK, x0, y0, x1, y0);
                Draw_HLineClipped(BROWSER_BEVEL_LIGHT, x0, y1 - 2.0f, x1, y1 - 2.0f);
                Draw_VLineClipped(BROWSER_BEVEL_LIGHT, x1, y0, x1, y1 - 2.0f);
                Draw_VLineClipped(BROWSER_BLACK, x0, y0, x0, y1 - 2.0f);
            }
            break;
        }
        break;
    case PAGE_OBJ_RADIO:
        if (pageObj->sub == 1) {
            Page_DrawMark(PAGE_WIDGET_RADIO_ON, x0, y0);
        } else {
            Page_DrawMark(PAGE_WIDGET_RADIO_OFF, x0, y0);
        }
        break;
    case PAGE_OBJ_CHECKBOX:
        if (pageObj->sub == 1) {
            Page_DrawMark(PAGE_WIDGET_CHECK_ON, x0, y0);
        } else {
            Page_DrawMark(PAGE_WIDGET_CHECK_OFF, x0, y0);
        }
        break;
    case PAGE_OBJ_IMAGE:
        /* A picture; not loaded yet: a frame with its text. */
        if (pageObj->sub == PAGE_IMG_LOADED && gBrowserWork->texHandle[pageObj->tex] != 0) {
            if (*(u8 *)pageObj->s2 != 0) {
                Page_DrawImage(pageObj->tex, x0, y0, pageObj->w, pageObj->h, gBrowserWork->texWidth[pageObj->tex],
                              gBrowserWork->texHeight[pageObj->tex]);
            }
        } else if (!(pageObj->field & 0x80)) {
            Page_DrawThinFrame(BROWSER_BLACK, x0, y0, x1 - 1.0f, y1 - 1.0f);
            Draw_VLineClipped(BROWSER_BEVEL_LIGHT, x1 - 2.0f, y0, x1 - 2.0f, y1);
            Draw_HLineClipped(BROWSER_BEVEL_LIGHT, x0, y1 - 2.0f, x1, y1 - 2.0f);
            if (pageObj->s3 != 0) {
                Page_DrawTextLine(pageObj->palette, -1, pageObj->field, pageObj->size, 4.0f + x0, 2.0f + y0,
                                  pageObj->s3);
            }
        }
        break;
    case PAGE_OBJ_STRUCK:
        /* Struck-out text: a line through the middle. */
        Page_DrawTextLine(pageObj->palette, pageObj->color, pageObj->field, pageObj->size, x0, y0, pageObj->s2);
        strikeY = y1 - (f32)(pageObj->size / 2);
        Draw_RectClipped(pageObj->color | 0xFF000000, x0, strikeY - 1.0f, x1, 2.0f + strikeY);
        if (strlen(pageObj->s1) != 0) {
            Draw_RectClipped(pageObj->color | 0xFF000000, x0, y1 - 2.0f, x1, y1);
        }
        break;
    }
}

/* The page object at index i of the page's list. */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])

/* How the drop-down list tests the pointer: on the list (left of its scroll bar), and against a row's edges. */
#ifdef VERSION_F2
#define ON_LIST(px) (!((px) <= x0) && ((px) <= x1 - 16.0f || (gBrowserSub->listCount < 11 && (px) < x1)))
#define BEFORE_EDGE(y, edge) ((y) <= (edge))
#define PAST_EDGE(y, edge) (!((y) < (edge)))
#define LIST_FITS (DROPLIST_ROWS + 1)
#else
#define ON_LIST(px) (!((px) <= x0) && (px) < x1 - 16.0f)
#define BEFORE_EDGE(y, edge) ((y) < (edge))
#define PAST_EDGE(y, edge) (!((y) <= (edge)))
#define LIST_FITS DROPLIST_ROWS
#endif
/* match: the drop-down list rebuilds the original only with the compiler's level 4 settings. */
#pragma optimization_level 4
/* Draws an open drop-down list (the select object at listObjIdx) while the player picks from it, every frame the list
   is open. It places the scroll thumb (the bar's movable block) by the first option shown (keeping both at the ends),
   draws the box above or below the field (whichever way the list opens), a blue bar on the row under the pointer, a
   scroll bar when there are over 10 options, and up to 10 options from the first shown, the chosen one on a green bar.
   Rows are 18 pixels tall.
   Name: worked out from what it does.

   How the games differ: File 2 counts the pointer as over the list up to its right edge when the list has no scroll
   bar, and counts a row's edge as part of the row.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00727F20
void Page_DrawDropList(s32 listObjIdx) {
    BrowserObj *selectObj;
    BrowserObj *option;
    u16 i;
    u16 j;
    u16 k;
    s32 rowCount;
    u16 selectIdx;
    f32 x0;
    f32 y0;
    f32 x1;
    s16 pointerX;
    s16 pointerY;
    s32 optionCount;

    /* Find the select object being picked from and its options after it. */
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
            break;
        }
        if (PAGE_OBJ(i)->kind == PAGE_OBJ_SELECT && gBrowserSub->activeObj == i) {
            selectIdx = i;
            optionCount = gBrowserSub->listCount;
            if (!optionCount) {
                return;
            }
            for (j = selectIdx + 1; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j)->kind != PAGE_OBJ_SELECT || !(PAGE_OBJ(j)->tex < 11) || PAGE_OBJ(j)->tex == 0) {
                    break;
                }
            }
            /* Place the scroll thumb by the first option shown, kept on the track. */
            gBrowserSub->thumbTop = (gBrowserSub->listTop - 1) * 144 / gBrowserSub->listCount + 18;
            gBrowserSub->thumbBottom = 1440 / gBrowserSub->listCount + gBrowserSub->thumbTop;
            gBrowserSub->thumbLen = gBrowserSub->thumbBottom - gBrowserSub->thumbTop;
            if (gBrowserSub->thumbBottom > 180) {
                gBrowserSub->thumbBottom = 180;
            }
            if (gBrowserSub->listCount > DROPLIST_ROWS) {
                if (gBrowserSub->thumbTop < 18) {
                    gBrowserSub->thumbTop = 18;
                    gBrowserSub->thumbBottom = gBrowserSub->thumbLen + 18;
                    gBrowserSub->listTop = 1;
                }
                if (gBrowserSub->thumbBottom > 162) {
                    gBrowserSub->thumbTop = 162 - gBrowserSub->thumbLen;
                    gBrowserSub->thumbBottom = 162;
                    gBrowserSub->listTop = gBrowserSub->listCount - 9;
                }
            }
            /* The field's place on screen. */
            selectObj = PAGE_OBJ(i);
            x0 = selectObj->x - (f32)gBrowserState->x;
            y0 = selectObj->y - (f32)gBrowserState->y;
            x1 = x0 + selectObj->w;
            /* The list opens upward: its box, the bar under the pointer, its scroll bar. */
            if (gBrowserSub->listUp != 0) {
                Draw_RectClipped(-1, x0, y0, x1, y0 - (f32)(PAGE_OBJ(j - 1)->tex * DROPLIST_ROW_H));
                Page_DrawThinFrame(BROWSER_BLACK, x0, y0, x1, y0 - (f32)(PAGE_OBJ(j - 1)->tex * DROPLIST_ROW_H));
                pointerX = gBrowserSub->cursorX;
                if (ON_LIST((f32)pointerX)) {
                    if ((f32)gBrowserSub->cursorY < y0) {
                        rowCount = PAGE_OBJ(j - 1)->tex + 1;
                        if (!((f32)gBrowserSub->cursorY <= y0 - (f32)(rowCount * DROPLIST_ROW_H))) {
                            for (k = 0; k < PAGE_OBJ(j - 1)->tex + 1; k++) {
                                if (!((f32)gBrowserSub->cursorY <= y0 - (f32)(k * DROPLIST_ROW_H)) &&
                                    BEFORE_EDGE((f32)gBrowserSub->cursorY, y0 - (f32)((k - 1) * DROPLIST_ROW_H))) {
                                    Draw_RectClipped(BROWSER_LIST_HOVER, x0, y0 - (f32)(k * DROPLIST_ROW_H), x1,
                                                     y0 - (f32)((k - 1) * DROPLIST_ROW_H));
                                    break;
                                }
                            }
                        }
                    }
                }
                if (optionCount > DROPLIST_ROWS) {
                    if (gBrowserSub->moveKind != BMOVE_LIST_UP) {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_UP, x1 - 16.0f, y0 - 180.0f, 16.0f, 20.0f, 0);
                    } else {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_UP_PRESSED, x1 - 16.0f, y0 - 180.0f, 16.0f, 20.0f, 0);
                        if (gBrowserWork->pressTimer == 0) {
                            gBrowserSub->moveKind = 0;
                        }
                    }
                    Page_DrawWidget(PAGE_WIDGET_VTRACK, x1 - 16.0f, y0 - 20.0f, 16.0f, -140.0f, 0);
                    if (gBrowserSub->moveKind != BMOVE_LIST_DOWN) {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_DOWN, x1 - 16.0f, y0 - 20.0f, 16.0f, 20.0f, 0);
                    } else {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_DOWN_PRESSED, x1 - 16.0f, y0 - 20.0f, 16.0f, 20.0f, 0);
                        if (gBrowserWork->pressTimer == 0) {
                            gBrowserSub->moveKind = 0;
                        }
                    }
                    Page_DrawWidget(PAGE_WIDGET_VTHUMB, x1 - 16.0f, y0 - 180.0f + (f32)gBrowserSub->thumbTop, 16.0f,
                                    (f32)(gBrowserSub->thumbBottom - gBrowserSub->thumbTop), 0);
                }
            } else {
                /* The list opens downward: the same below the field. */
                Draw_RectClipped(-1, x0, 20.0f + y0, x1, (20.0f + y0) + (f32)(PAGE_OBJ(j - 1)->tex * DROPLIST_ROW_H));
                Page_DrawThinFrame(BROWSER_BLACK, x0, 4.0f + (16.0f + y0), x1,
                                   (20.0f + y0) + (f32)(PAGE_OBJ(j - 1)->tex * DROPLIST_ROW_H));
                pointerX = gBrowserSub->cursorX;
                if (ON_LIST((f32)pointerX)) {
                    if (!((f32)gBrowserSub->cursorY <= (20.0f + y0))) {
                        rowCount = PAGE_OBJ(j - 1)->tex;
                        if ((f32)gBrowserSub->cursorY < (20.0f + y0) + (f32)(rowCount * DROPLIST_ROW_H)) {
                            /* The blue bar on the row under the pointer. */
                            for (k = 0; k < PAGE_OBJ(j - 1)->tex; k++) {
                                if (PAST_EDGE((f32)gBrowserSub->cursorY, (20.0f + y0) + (f32)(k * DROPLIST_ROW_H)) &&
                                    (f32)gBrowserSub->cursorY < (20.0f + y0) + (f32)((k + 1) * DROPLIST_ROW_H)) {
                                    Draw_RectClipped(BROWSER_LIST_HOVER, x0, (20.0f + y0) + (f32)(k * DROPLIST_ROW_H),
                                                     x1, (20.0f + y0) + (f32)((k + 1) * DROPLIST_ROW_H));
                                    break;
                                }
                            }
                        }
                    }
                }
                if (optionCount > DROPLIST_ROWS) {
                    if (gBrowserSub->moveKind != BMOVE_LIST_UP) {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_UP, x1 - 16.0f, 20.0f + y0, 16.0f, 20.0f, 0);
                    } else {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_UP_PRESSED, x1 - 16.0f, 20.0f + y0, 16.0f, 20.0f, 0);
                        if (gBrowserWork->pressTimer == 0) {
                            gBrowserSub->moveKind = 0;
                        }
                    }
                    Page_DrawWidget(PAGE_WIDGET_VTRACK, x1 - 16.0f, 20.0f + (20.0f + y0), 16.0f, 160.0f, 0);
                    if (gBrowserSub->moveKind != BMOVE_LIST_DOWN) {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_DOWN, x1 - 16.0f, 180.0f + (20.0f + y0) - 20.0f, 16.0f, 20.0f,
                                        0);
                    } else {
                        Page_DrawWidget(PAGE_WIDGET_ARROW_DOWN_PRESSED, x1 - 16.0f, 180.0f + (20.0f + y0) - 20.0f,
                                        16.0f, 20.0f, 0);
                        if (gBrowserWork->pressTimer == 0) {
                            gBrowserSub->moveKind = 0;
                        }
                    }
                    Page_DrawWidget(PAGE_WIDGET_VTHUMB, x1 - 16.0f, (20.0f + y0) + (f32)gBrowserSub->thumbTop, 16.0f,
                                    (f32)(gBrowserSub->thumbBottom - gBrowserSub->thumbTop), 0);
                }
            }
            /* The options, from the first shown, at most 10; the chosen one on a green bar. */
            k = 0;
            for (j = selectIdx + gBrowserSub->listTop; j < PAGE_OBJ_COUNT; j++) {
                option = PAGE_OBJ(j);
                if (option->kind != PAGE_OBJ_SELECT) {
                    return;
                }
                if (option->tex == 0) {
                    return;
                }
                k++;
                if (!(k < DROPLIST_ROWS + 1)) {
                    return;
                }
                if (gBrowserSub->listUp != 0) {
                    if (optionCount < LIST_FITS) {
                        if (option->tex == PAGE_OBJ(listObjIdx)->sub) {
                            Draw_RectClipped(BROWSER_LIST_CHOSEN, x0,
                                             y0 - (f32)((optionCount - k + 1) * DROPLIST_ROW_H),
                                             x0 + PAGE_OBJ(listObjIdx)->w,
                                             18.0f + (y0 - (f32)((optionCount - k + 1) * DROPLIST_ROW_H)));
                        }
                        Page_DrawTextLine(14, BROWSER_BLACK, 0, PAGE_OBJ(j)->size, 4.0f + x0,
                                          2.0f + y0 - (f32)((optionCount - (u16)k + 1) * DROPLIST_ROW_H),
                                          PAGE_OBJ(j)->s1);
                    } else {
                        if (option->tex == PAGE_OBJ(listObjIdx)->sub) {
                            Draw_RectClipped(BROWSER_LIST_CHOSEN, x0, y0 - (f32)((11 - k) * DROPLIST_ROW_H),
                                             x0 + PAGE_OBJ(listObjIdx)->w - 16.0f,
                                             18.0f + (y0 - (f32)((11 - k) * DROPLIST_ROW_H)));
                        }
                        Page_DrawTextLine(14, BROWSER_BLACK, 0, PAGE_OBJ(j)->size, 4.0f + x0,
                                          2.0f + y0 - (f32)((11 - (u16)k) * DROPLIST_ROW_H), PAGE_OBJ(j)->s1);
                    }
                } else {
                    if (optionCount < LIST_FITS) {
                        if (option->tex == PAGE_OBJ(listObjIdx)->sub) {
                            Draw_RectClipped(BROWSER_LIST_CHOSEN, x0, y0 + (f32)(k * DROPLIST_ROW_H),
                                             x0 + PAGE_OBJ(listObjIdx)->w,
                                             2.0f + (18.0f + (y0 + (f32)(k * DROPLIST_ROW_H))));
                        }
                    } else {
                        if (option->tex == PAGE_OBJ(listObjIdx)->sub) {
                            Draw_RectClipped(BROWSER_LIST_CHOSEN, x0, y0 + (f32)(k * DROPLIST_ROW_H),
                                             x0 + PAGE_OBJ(listObjIdx)->w - 16.0f,
                                             2.0f + (18.0f + (y0 + (f32)(k * DROPLIST_ROW_H))));
                        }
                    }
                    Page_DrawTextLine(14, BROWSER_BLACK, 0, PAGE_OBJ(j)->size, 4.0f + x0,
                                      2.0f + y0 + (f32)((u16)k * DROPLIST_ROW_H), PAGE_OBJ(j)->s1);
                }
            }
            break;
        }
    }
}

#pragma optimization_level reset

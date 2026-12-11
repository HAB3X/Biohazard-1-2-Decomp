/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_draw.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Draw_DimScreen drawScreenFilter
#define Prim_DrawTri BsDrawTriangle
#define Rect_ClipToScreen chopLine

#include "mh2/common.h"
#include "mh2/net_mode.h"
#include "mh2/item.h"
#include "mh2/scene.h"
#include "mh2/em.h"
#include "mh2/player.h"
#include "mh2/save.h"
#include "mh2/pad.h"
#include "mh2/lobby_vobj.h"
#include "mh2/lobby_state.h"
#include "mh2/lobby_globals.h"
#include "mh2/nethttp.h"
#include "mh2/render_state.h"

#include "mh2/ee_stdarg.h"
#include "mh2/browser.h"
#include "mh2/window.h"
#include "mh2/text.h"
#include "mh2/texture.h"
#include "mh2/draw_helpers.h"
#include "mh2/font.h"
#include "netwk_browser.h"

void *memcpy(void *dst, void *src, u32 n);
s32 strlen(const char *s);
void vsnprintf(char *buf, s32 size, const char *fmt, va_list ap);
void Font_Printf(const char *fmt, ...);

/*
 * Draws a filled rectangle in color from its top left to its bottom right
 * corner, each corner first clamped to the 640 x 448 screen (the top edge
 * is clamped to 640, not 448, as in the game's code). The colour is the
 * first parameter, as in the line draws: only in this order do the callers
 * set up their arguments as the game's code does.
 */
void initialize_render_state_if_flag_clear(void);
void flSetRenderState(s32, s32);
extern s32 D_0023C0A4;
extern void (*D_0068AD30[])(void);

void run_browser_draw_callbacks(void) {
    void (**fn)(void);
    s32 n;

    initialize_render_state_if_flag_clear();
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 4);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x63, 0x10000);
    flSetRenderState(0x6C, 0);
    for (n = D_0023C0A4, fn = D_0068AD30; n != 0; n--, fn++) {
        (*fn)();
    }
    flSetRenderState(0x6C, 1);
}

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

/*
 * Draws a filled triangle in color through the three points, unless it is
 * off the screen: nothing is drawn when the third point is left of or
 * above the screen, or the first point right of or below it. The points
 * are not clamped. Page_DrawObjBack draws a cell border's corners with it.
 */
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
    Prim_DrawTri(color, x0, y0, x1, y1, x2, y2);
}

/*
 * Draws one small mark from the browser's first texture at (x, y): the
 * pointer (PAGE_WIDGET_POINTER, or _POINTER_ACTIVE over something it can
 * act on; both 3 pixels up and left of the point), a radio button or a
 * check box, off or on. Other kinds draw nothing.
 */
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

void Page_DrawWidget(u8 kind, f32 x, f32 y, f32 w, f32 h, s32 color);

#pragma explicit_zero_data on
extern const char gPageEmptyText[1];
#pragma explicit_zero_data reset

void Page_DrawImage(u16 texSlot, f32 x, f32 y, f32 w, f32 h, s32 srcW, s32 srcH);

extern struct ListWin;
void ListPanel_DrawAlpha(struct ListWin *w, s8 *title, s32 sel, u8 alpha);

void BrowserDlg_DrawWindow(f32 x0, f32 y0, f32 x1, f32 y1);

/*
 * Clips the rectangle from (x0, y0) to (x1, y1) to the screen
 * (Rect_ClipToScreen) and, unless it is off the screen, draws it in color
 * one pixel taller. Every caller passes the same y twice, so it draws a
 * horizontal line one pixel high.
 */
s32 chopLine(f32 *, f32 *, f32 *, f32 *);

/* Draws page texture id whole at x, y, w by h. */
void draw_browser_dynamic_graphic_rectangle(u16 id, f32 x, f32 y, f32 w, f32 h) {
    Prim_DrawSprite(-1, D_0023C08C->texHandle[id], x, y, w, h, 0, 0, D_0023C08C->texWidth[id], D_0023C08C->texHeight[id]);
}

void Draw_VLineClipped(u32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (chopLine(&x0, &y0, &x1, &y1) != 0) {
        Prim_DrawRect(color, x0, y0, 1.0f + x1, 1.0f + y1);
    }
}

// src: MH2 0x00726550
// src: MH1 0x005DCEF0
void Draw_HLineClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (Rect_ClipToScreen(&x0, &y0, &x1, &y1) != 0) {
        Prim_DrawRect(color, x0, y0, x1, 1.0f + y1);
    }
}

void Page_DrawFrame(s32 color, s32 thickness, f32 x0, f32 y0, f32 x1, f32 y1);

void Page_DrawThinFrame(s32 color, f32 x0, f32 y0, f32 x1, f32 y1);

char *strchr(char *s, s32 c);

void Page_DrawTextLine(u8 unused, u32 color, u8 bold, u8 size, f32 x, f32 y, char *text);

void Page_Printf(const char *fmt, ...);

void Page_DrawObjBack(BrowserObj *pageObj);

void Page_DrawObj(BrowserObj *pageObj);

#pragma optimization_level 4

static inline BrowserWork *Browser_Work(void) {
    return gBrowserWork;
}

void Page_DrawDropList(s32 listObjIdx);
#pragma optimization_level reset

void Page_DrawFocus(BrowserObj *cursorObj);

extern s32 gTextOff;

void BrowserDlg_DrawMsgBox(BrowserObj *dlgObj);

s32 Str_Length(char *s);

void BrowserDlg_DrawYesNo(BrowserObj *dlgObj);

void BrowserDlg_DrawOk(BrowserObj *dlgObj);

s32 strcmp(char *a, char *b);

void BrowserDlg_DrawPortalTop(BrowserObj *dlgObj);

#pragma optimization_level 4

void Page_TileImage(BrowserObj *pageObj, u8 texSlot);
#pragma optimization_level reset

/*
 * Darkens the whole screen with a half-transparent black rectangle.
 * Browser_DrawOverlay calls it to dim the page behind a dialog.
 */
// src: MH2 0x0072A590
// src: MH1 0x005E09D0
void Draw_DimScreen(void) {
    Draw_RectClipped(BROWSER_DIM, 0.0f, 0.0f, 640.0f, 448.0f);
}

void Browser_DrawOverlay(void);

/*
 * Clips the rectangle with corners (*x0, *y0) and (*x1, *y1) to the 640 x 448
 * screen in place and returns 1, or returns 0 when it lies wholly off the
 * screen (its left edge right of the screen, its right edge left of it,
 * and so for the top and bottom). The left and top edges are clamped to
 * 0, the right to 640 and the bottom to 448. The line draws call it.
 */
// src: MH2 0x0072AAF0
// src: MH1 0x005E0ED0
s32 Rect_ClipToScreen(f32 *x0, f32 *y0, f32 *x1, f32 *y1) {
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    left = *x0;
    if (left < 0.0f) {
        *x0 = 0.0f;
        goto checkRight;
    }
    if (!(left <= 640.0f)) {
        return 0;
    }
checkRight:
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
        goto checkBottom;
    }
    if (!(top <= 448.0f)) {
        return 0;
    }
checkBottom:
    bottom = *y1;
    if (bottom < 0.0f) {
        return 0;
    }
    if (!(bottom <= 448.0f)) {
        *y1 = 448.0f;
    }
    return 1;
}

/* Draws the dialog frame: four 32 pixel corners and the stretched edges and middle between them. */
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
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, yt, 32, h, 34, 26, 2, 40);    Prim_DrawSprite(-1, PageTex_Get(0), x0, y1 - 32.0f, 32, 32, 2, 34, 34, 2);
    Prim_DrawSprite(-1, PageTex_Get(0), 32.0f + x0, y1 - 32.0f, w, 32, 34, 34, 40, 2);
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, y1 - 32.0f, 32, 32, 34, 34, 2, 2);
}

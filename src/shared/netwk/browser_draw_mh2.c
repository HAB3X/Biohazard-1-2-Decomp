/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_draw.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gBrowserState D_0023C090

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

void *memcpy(void *dst, void *src, u32 n);
s32 strlen(const char *s);
void vsnprintf(char *buf, s32 size, const char *fmt, va_list ap);
void Font_Printf(const char *fmt, ...);

void Draw_RectClipped(s32 color, f32 left, f32 top, f32 right, f32 bottom);

void Draw_TriClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2);

void Page_DrawMark(u8 kind, f32 x, f32 y);

void Page_DrawWidget(u8 kind, f32 x, f32 y, f32 w, f32 h, s32 color);

#pragma explicit_zero_data on
extern const char gPageEmptyText[1];
#pragma explicit_zero_data reset

void Page_DrawImage(u16 texSlot, f32 x, f32 y, f32 w, f32 h, s32 srcW, s32 srcH);

extern struct ListWin;
void ListPanel_DrawAlpha(struct ListWin *w, s8 *title, s32 sel, u8 alpha);

void BrowserDlg_DrawWindow(f32 x0, f32 y0, f32 x1, f32 y1);

void Draw_VLineClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1);

void Draw_HLineClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1);


/*
 * Draws a frame thickness pixels thick in color around the rectangle from
 * (x0, y0) to (x1, y1), clipped to the page view: the corners are kept
 * inside the page's margins and its 584 by 380 view, and nothing is
 * drawn when the top left corner lies right of or below the view. The
 * focus draws frame the focused object with it. Both branches of the
 * style test are the same; the test stays as the game's code has it.
 */
// src: MH2 0x007265C0
void Page_DrawFrame(s32 color, s32 thickness, f32 x0, f32 y0, f32 x1, f32 y1) {
    BrowserState *pageState = gBrowserState;
    s16 left = pageState->marginLeft;
    s16 top;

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
    Prim_DrawRect(color, x0, y0, x1, y0 + thickness);
    Prim_DrawRect(color, x1 - thickness, y0, x1, y1);
    Prim_DrawRect(color, x0, y1 - thickness, x1, y1);
    Prim_DrawRect(color, x0, y0, x0 + thickness, y1);
}


/*
 * Draws a one-pixel frame in color around the rectangle from (x0, y0) to
 * (x1, y1), its corners kept inside the page's margins. It frames the
 * drop-down list, an image not yet loaded and the choice in the browser's
 * menu box.
 */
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

char *strchr(char *s, s32 c);

void Page_DrawTextLine(u8 unused, u32 color, u8 bold, u8 size, f32 x, f32 y, char *text);

void Page_Printf(const char *fmt, ...);


/*
 * Draws a page object's background, before the objects themselves
 * (DlgPage_Draw calls it for each object, last to first), when it lies on
 * the page view: a table's colour and, with a border, a one-pixel bevel;
 * a cell's fill, or its border (a bevel of light and dark edges, or one
 * colour); a loaded table or cell background image, tiled. The light
 * edges are grey on a white page. The scroll x is declared before the
 * kind, and the colour local serves only the test and the first
 * rectangle: only so does the compiler assign registers as the game did.
 */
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
    s32 color; /* the test and the first rectangle; the others read e->color again, as the game does */
    BrowserState *pageState;

    kind = pageObj->kind;
    switch (kind) {
    case PAGE_OBJ_CELL:
    case PAGE_OBJ_TABLE:
        break;
    case PAGE_OBJ_IMAGE:
        if (pageObj->sub == PAGE_IMG_LOADED && pageObj->active == PAGE_IMG_CELL_BACK) {
            break;
        }
    default:
        return;
    }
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
        Page_TileImage(pageObj, pageObj->tex);
        return;
    case PAGE_OBJ_CELL:
        switch (pageObj->sub) {
        case PAGE_CELL_BORDER:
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
                Draw_RectClipped(BROWSER_BEVEL_DARK, x1 - (f32)(u32)pageObj->field, y0 + (f32)(u32)pageObj->field, x1, y1);
                Draw_RectClipped(BROWSER_BEVEL_DARK, x0 + (f32)(u32)pageObj->field, y1 - (f32)(u32)pageObj->field, x1, y1);
                Draw_TriClipped(BROWSER_BEVEL_DARK, x0, y1, x0 + (f32)(u32)pageObj->field, y1, x0 + (f32)(u32)pageObj->field, y1 - (f32)(u32)pageObj->field);
                Draw_TriClipped(BROWSER_BEVEL_DARK, x1, y0, x1, y0 + (f32)(u32)pageObj->field, x1 - (f32)(u32)pageObj->field, y0 + (f32)(u32)pageObj->field);
                return;
            } else {
                Draw_RectClipped(color | 0xFF000000, x0, y0, x0 + (f32)(u32)pageObj->field, y1);
                Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y0 + (f32)(u32)pageObj->field);
                Draw_RectClipped(pageObj->color | 0xFF000000, x1 - (f32)(u32)pageObj->field - 1.0f, y0 + (f32)(u32)pageObj->field, x1, y1);
                Draw_RectClipped(pageObj->color | 0xFF000000, x0 + (f32)(u32)pageObj->field, y1 - (f32)(u32)pageObj->field - 1.0f, x1, y1);
            }
            return;
        case PAGE_CELL_FILL:
            if (pageObj->color >= 0) {
                Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y1);
                return;
            }
            break;
        }
        break;
    case PAGE_OBJ_TABLE:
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

void Draw_DimScreen(void);

void Browser_DrawOverlay(void);

s32 Rect_ClipToScreen(f32 *x0, f32 *y0, f32 *x1, f32 *y1);

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > windows_and_scroll_bars.c */
/* NETWK.BIN: draws the lobby browser's dialog box, the status bar under the page, and the two scroll bars. (The online
   lobby shows web pages from Capcom's server in its own browser.)

   Each is an object (BrowserObj) with an update that picks its state and a draw that follows it; the browser runs both
   every frame. The dialog box is one object: its state says what it shows. BDLG_BOX_LOADING and _LOADING_SMALL are not
   dialogs but the pulsing loading mark (a strip at the bottom right in the small case); the other states are the real
   dialog layouts, drawn by their own functions. The status bar shows the page's title, the page's address or the text
   of what the pointer is on. The scroll bars draw an arrow at each end, a track and, when the page is larger than the
   view, the thumb (the part that shows where you are). Positions and sizes are in screen pixels (the screen is 640 by
   448).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "engine_text_decls.h"
#include "windows_and_scroll_bars_decls.h"

/* match: optimization level 4, as MH2's browser_dialogs.c (DlgVScroll_Draw matches only so; the rest at 3 and 4) */
#pragma optimization_level 4

/* The skin pieces of the scroll bars, as Page_DrawWidget takes them: the arrows
   (each with a pressed twin four on), the track and the thumb. */
#define SKIN_VSCROLL_UP 10
#define SKIN_VSCROLL_DOWN 11
#define SKIN_HSCROLL_LEFT 12
#define SKIN_HSCROLL_RIGHT 13
#define SKIN_VSCROLL_UP_PRESSED 14
#define SKIN_VSCROLL_DOWN_PRESSED 15
#define SKIN_HSCROLL_LEFT_PRESSED 16
#define SKIN_HSCROLL_RIGHT_PRESSED 17
#define SKIN_VSCROLL_TRACK 18
#define SKIN_VSCROLL_THUMB 19
#define SKIN_HSCROLL_TRACK 20
#define SKIN_HSCROLL_THUMB 21
#define SKIN_STATUS_BAR 6

#define SCROLL_BAR_WIDTH 16
#define VIEW_RIGHT 624              /* the right edge of the page view, where the vertical bar starts */

/* Picks the dialog box's state and rectangle from the kind of box asked for (NetBrowserWork.dlgBoxKind, BDLG_KIND_*):
   the loading mark, in the middle or small at the bottom right; one of the dialog layouts; or the end of the box
   (BOBJ_STATE_FREE). Kinds 9 and 10 (no name yet) give box state 6; every other kind not listed gives the message box,
   60 pixels in from each edge. Runs every frame while the browser is open. Name: from Monster Hunter 2's decomp (the
   code does what its DlgBox_Update does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgBox_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_NONE:
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            obj->state = BDLG_BOX_LOADING;
        } else {
            obj->state = BDLG_BOX_HIDDEN;
        }
        break;
    case BDLG_KIND_LOADING:
        obj->state = BDLG_BOX_LOADING;
        obj->x = 213.0f;
        obj->y = 128.0f;
        obj->w = 213.0f;
        obj->h = 128.0f;
        break;
    case BDLG_KIND_LOADING_SMALL:
        obj->state = BDLG_BOX_LOADING_SMALL;
        obj->x = 496 - gBrowserState->marginLeft;
        obj->y = 364 - gBrowserState->marginBottom;
        obj->w = 128.0f;
        obj->h = 64.0f;
        break;
    default:
        obj->state = BDLG_BOX_MESSAGE;
        obj->x = 60.0f;
        obj->y = 60.0f;
        obj->w = 640.0f - 2.0f * obj->x;
        obj->h = 448.0f - 2.0f * obj->y;
        break;
    case BDLG_KIND_REGISTER_ASK:
        obj->state = BDLG_BOX_YES_NO;
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case BDLG_KIND_REGISTER_INCOMPLETE:
        obj->state = BDLG_BOX_OK;
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case 9:
    case 10:
        obj->state = 6;     /* BDLG_BOX_* 6 has no name yet */
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case BDLG_KIND_EXIT:
        obj->state = BDLG_BOX_EXIT;
        obj->x = 130.0f;
        obj->y = 82.0f;
        obj->w = 380.0f;
        obj->h = 284.0f;
        break;
    case BDLG_KIND_CLOSE:
        obj->state = BOBJ_STATE_FREE;
        break;
    }
}

#ifdef VERSION_F2
#define GLOW_STEP 40
#else
#define GLOW_STEP 15
#endif

/* The dialog box's pulse: glow runs up to 255 and back down by GLOW_STEP a frame, glowDir giving the direction, so the
   box's edge brightens and dims. Name: worked out from what it does.

   How the games differ: File 2 steps by 40, File 1 by 15.

   Code note: it is written as an inline helper (its code is copied into DlgBox_Draw); as a separate function
   DlgBox_Draw would not rebuild the original.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline void PulseWindow(BrowserObj *obj) {
    switch (obj->glowDir) {
    default:
        return;
    case GLOW_RISING:
        if (obj->glow < 0xFF) {
            obj->glow += GLOW_STEP;
        } else {
            obj->glowDir = GLOW_FALLING;
        }
        break;
    case GLOW_FALLING:
        if (obj->glow > 0) {
            obj->glow -= GLOW_STEP;
        } else {
            obj->glowDir = GLOW_RISING;
        }
        break;
    }
}

#ifdef VERSION_F2
/* The loading mark's pulse in File 2: as PulseWindow, but glow never passes 255 or 0. Name: worked out from what it
   does.
   Called every frame while the loading mark shows.
   Games: File 2 only.
   Versions: Japanese. */
static inline void PulseWindowClamped(BrowserObj *obj) {
    s32 glow;

    switch (obj->glowDir) {
    default:
        return;
    case GLOW_RISING:
        if (obj->glow < 0xFF) {
            glow = obj->glow + GLOW_STEP;
            if (glow > 0xFF) {
                obj->glow = 0xFF;
            } else {
                obj->glow = glow;
            }
        } else {
            obj->glowDir = GLOW_FALLING;
        }
        break;
    case GLOW_FALLING:
        if (obj->glow > 0) {
            glow = obj->glow - GLOW_STEP;
            if (glow < 0) {
                obj->glow = 0;
            } else {
                obj->glow = glow;
            }
        } else {
            obj->glowDir = GLOW_RISING;
        }
        break;
    }
}
#endif

/* Draws the dialog box by its state (BDLG_BOX_*): nothing when hidden; the pulsing loading mark (states 1 and 2, a
   strip of the page texture, always at the same place near the bottom right whatever box DlgBox_Update set up); the
   five dialog layouts (states 3 to 7), each drawn by its own function while the box's glow pulses; or, in state
   BOBJ_STATE_FREE, frees the box and counts it in freedObjs. The loading mark keeps a frame counter that starts again
   after 600 frames (20 seconds); nothing else depends on it, so the mark shows the whole time.
   Runs every frame while the browser is open. Name: from Monster Hunter 2's decomp (the code does what its DlgBox_Draw
   does).

   How the games differ: File 2's loading mark uses PulseWindowClamped; File 1's uses PulseWindow.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgBox_Draw(BrowserObj *obj) {
    /* First the glow, for the dialog layouts. */
    switch (obj->state) {
    default:
        break;
    case BDLG_BOX_MESSAGE:
    case BDLG_BOX_YES_NO:
    case BDLG_BOX_OK:
    case 6:
    case BDLG_BOX_EXIT:
        PulseWindow(obj);
        break;
    }
    switch (obj->state) {
    default:
        return;
    case BDLG_BOX_HIDDEN:
        obj->blink = 0;
        break;
    case BDLG_BOX_LOADING:
    case BDLG_BOX_LOADING_SMALL:
        /* The loading mark: a 224 by 32 strip at (336, 362), as bright as the glow (grey from black to white). */
        if (obj->blink++ > 600) {
            obj->blink = 0;
        }
        if (obj->blink >= 0) {
            s32 shade;

#ifdef VERSION_F2
            PulseWindowClamped(obj);
#else
            PulseWindow(obj);
#endif
            shade = obj->glow;
            Prim_DrawSprite(shade << 16 | 0xFF000000 | shade << 8 | shade, PageTex_Get(0), 336, 362, 224, 32,
                            0, 224, 256, 256);
        }
        break;
    case BDLG_BOX_MESSAGE:
        BrowserDlg_DrawMsgBox(obj);
        break;
    case BDLG_BOX_YES_NO:
        BrowserDlg_DrawYesNo(obj);
        break;
    case BDLG_BOX_OK:
        BrowserDlg_DrawOk(obj);
        break;
    case 6:
        BrowserDlg_DrawQuestion(obj);
        break;
    case BDLG_BOX_EXIT:
        BrowserDlg_DrawPortalTop(obj);
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        break;
    }
}

/* Draws the vertical scroll bar at the view's right edge: its two arrows (each drawn pressed while held), its track
   and, when the page can scroll, its thumb, placed by how far down the page the view is. It draws only when the page
   has scroll bars and is not a plain page. Runs every frame while the browser is open. Name: from Monster Hunter 2's
   decomp (the code does what its DlgVScroll_Draw does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgVScroll_Draw(BrowserObj *obj) {
    s16 x;
    s16 length;

    /* Hidden draws nothing; freed frees the object. */
    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
    case BOBJ_STATE_FIRST_PRESSED:
    case BOBJ_STATE_SECOND_PRESSED:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    if (gBrowserState->plain == 0 && (gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) {
        x = VIEW_RIGHT - gBrowserState->marginRight;
        if (obj->state != BOBJ_STATE_FIRST_PRESSED) {
            Page_DrawWidget(SKIN_VSCROLL_UP, x, gBrowserState->marginTop, 16.0f, 16.0f, 0);
        } else {
            Page_DrawWidget(SKIN_VSCROLL_UP_PRESSED, x, gBrowserState->marginTop, 16.0f, 16.0f, 0);
        }
        Page_DrawWidget(SKIN_VSCROLL_TRACK, x, gBrowserState->marginTop + SCROLL_BAR_WIDTH, 16.0f, 380.0f, 0);
        /* The thumb: the view's place on the page, scaled to the bar's length (shorter with a status bar). */
        if (gBrowserState->vScroll != 0) {
            if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                length = PAGE_VIEW_H - gBrowserState->marginTop - gBrowserState->marginBottom;
            } else {
                length = 416 - gBrowserState->marginTop - gBrowserState->marginBottom;
            }
            gBrowserState->vThumbY = gBrowserState->marginTop + gBrowserState->y * length / gBrowserState->pageH + 14;
            Page_DrawWidget(SKIN_VSCROLL_THUMB, obj->x, gBrowserState->vThumbY, 16.0f, gBrowserState->vThumbLen, 0);
        } else {
            length = PAGE_VIEW_H - gBrowserState->marginTop - gBrowserState->marginBottom;
        }
        /* The down arrow, at the bar's end. */
        if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
            if (obj->state != BOBJ_STATE_SECOND_PRESSED) {
                Page_DrawWidget(SKIN_VSCROLL_DOWN, x, gBrowserState->marginTop + length + SCROLL_BAR_WIDTH,
                                16.0f, 16.0f, 0);
            } else {
                Page_DrawWidget(SKIN_VSCROLL_DOWN_PRESSED, x, gBrowserState->marginTop + length + SCROLL_BAR_WIDTH,
                                16.0f, 16.0f, 0);
            }
        } else {
            if (obj->state != BOBJ_STATE_SECOND_PRESSED) {
                Page_DrawWidget(SKIN_VSCROLL_DOWN, x, 432 - gBrowserState->marginBottom, 16.0f, 16.0f, 0);
            } else {
                Page_DrawWidget(SKIN_VSCROLL_DOWN_PRESSED, x, 432 - gBrowserState->marginBottom, 16.0f, 16.0f, 0);
            }
        }
    }
}

/* Draws the bar under the page (when the page has a status bar): the page item's title, or the word for "address" and
   the page's current address, or the item's status text (the text of what the pointer is on), by the object's state
   (BDLG_STATUS_TITLE, _URL, _TARGET). The texts are 20 or 16 pixels high. The bar itself is always drawn; its text is
   left out while the soft keyboard is open (its state 1, BDLG_INPUT_OPEN). Runs every frame while the browser is
   open. Name: from Monster Hunter 2's decomp (the code does what its DlgStatus_Draw does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgStatus_Draw(BrowserObj *obj) {
    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
    case BOBJ_STATE_FIRST_PRESSED:
    case BOBJ_STATE_SECOND_PRESSED:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    if (gBrowserState->plain == 0 && (gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
        Page_DrawWidget(SKIN_STATUS_BAR, obj->x, obj->y, obj->w, obj->h, 0);
        /* The text, unless the soft keyboard is open. */
        if (gBrowserWork->dlgInputState != 1) {
            NetBsItem *item = (NetBsItem *)gBrowserWork->pageObj[0];

            if (item != NULL) {
                switch (obj->state) {
                case BDLG_STATUS_TITLE:
                    if (item->title != NULL) {
                        Page_DrawTextLine(0xE, 0xFF000001, 0, 20, obj->x, obj->y, (char *)item->title);
                    }
                    break;
                case BDLG_STATUS_URL:
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 16, 2.0f + obj->x, 2.0f + obj->y, BsStrtblGet(4, 0));
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 16,
                                      72.0f + (2.0f + obj->x), 2.0f + obj->y, BsRouteCurrent());
                    break;
                case BDLG_STATUS_TARGET:
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 16,
                                      2.0f + obj->x, 2.0f + obj->y, (char *)item->text);
                    break;
                }
            }
            if (gBrowserSub->dlgMode == BDLG_MODE_PAGE) {
                Font_DoNothing();
            }
        }
    }

}

/* Draws the horizontal scroll bar under the view: its two arrows (each drawn pressed while held), its 584-pixel track
   and, when the page can scroll sideways, its thumb, placed by how far across the page the view is. It draws only when
   the page has scroll bars and is not a plain page. Runs every frame while the browser is open. Name: from Monster
   Hunter 2's decomp (the code does what its DlgHScroll_Draw does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgHScroll_Draw(BrowserObj *obj) {
    s16 y;

    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
    case BOBJ_STATE_FIRST_PRESSED:
    case BOBJ_STATE_SECOND_PRESSED:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    if (gBrowserState->plain == 0 && (gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) {
        y = gBrowserState->marginTop + PAGE_VIEW_H;
        if (obj->state != BOBJ_STATE_FIRST_PRESSED) {
            Page_DrawWidget(SKIN_HSCROLL_LEFT, obj->x, y, 16.0f, 16.0f, 0);
        } else {
            Page_DrawWidget(SKIN_HSCROLL_LEFT_PRESSED, obj->x, y, 16.0f, 16.0f, 0);
        }
        Page_DrawWidget(SKIN_HSCROLL_TRACK, 16.0f + obj->x, y, 584.0f, 16.0f, 0);
        if (gBrowserState->hScroll != 0) {
            gBrowserState->hThumbX = gBrowserState->marginRight
                                     + (gBrowserState->x * 552 / gBrowserState->pageW + SCROLL_BAR_WIDTH);
            Page_DrawWidget(SKIN_HSCROLL_THUMB, gBrowserState->hThumbX, y, gBrowserState->hThumbLen, 16.0f, 0);
        }
        if (obj->state != BOBJ_STATE_SECOND_PRESSED) {
            Page_DrawWidget(SKIN_HSCROLL_RIGHT, 588.0f, y, 16.0f, 16.0f, 0);
        } else {
            Page_DrawWidget(SKIN_HSCROLL_RIGHT_PRESSED, 588.0f, y, 16.0f, 16.0f, 0);
        }
    }
}

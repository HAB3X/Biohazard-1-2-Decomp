/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > drawing_the_focus.c */
/* NETWK.BIN: the marker on the web page item the player has picked (the item with the focus: the one a press of the
   confirm button acts on). Page_DrawFocus is where to start: an image button is marked by its own skin picture (a
   picture piece the browser keeps for each button shape), anything else by a frame that blinks.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "online_lobby_web_pages_drawing_decls.h"


/* Marks the item the player has picked on a lobby web page, every frame while the pointer is drawn: an image button
   gets its skin picture (by its shape, in the cursor's colour), anything else a frame 3 dots wide round it, cut off at
   the page's bottom margin. Colours are 0xAARRGGBB: 0xFF808080 is bright grey, 0xFF0A0A0A almost black.
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 1 swaps between the bright and the dark colour as the cursor's glow goes up and down, so
   the marker blinks; File 2 draws it, always bright, only while the glow is above 0.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 src/lobby/browser_draw.c Page_DrawFocus (mh2-decomp, CC0): the piece's switch and the calls
void Page_DrawFocus(BrowserObj *cursor) {
    BrowserObj *item;
    s32 idx;
    const BrowserState *state;
    u32 color;
    s8 piece;
    f32 limit;
    f32 top;
    f32 bottom;

    /* The colour from the cursor's glow (see "How the games differ"). */
#ifdef VERSION_F2
    if (cursor->glow <= 0) {
        return;
    }
    color = 0xFF808080;
#else
    if (cursor->glow > 0) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
#endif
    /* match: integer address arithmetic, as the original's code shows (each member's offset built with lui/ori and
       added, then a load at 0): the focus member is read through its address taken as a number, and the focus number
       is scaled in its own step and added to the table's address as a number. A plain pageObj[focus], or the same
       sums on u8 pointers, folds the big offsets into the loads and is 1 to 2 instructions short */
    idx = *(u16 *)((u32)&gBrowserWork->focus);
    idx *= 4;
    item = *(BrowserObj **)((u32)gBrowserWork->pageObj + idx);
    /* The item with the focus (gBrowserWork->focus picks it from the page's objects). */
    switch (item->kind) {
    case PAGE_OBJ_IMAGE:
        /* An image button, on a page without the status bar: its skin piece by the button's shape (low 4 bits of field;
           shape 1 with bit 0x10 uses piece 3), and the page's frame again on styled pages. */
        if (!((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2)) {
            switch (item->field & 0xF) {
            case 1:
                if ((item->field & 0x10) == 0x10) {
                    piece = PAGE_WIDGET_IMGBTN_3;
                } else {
                    piece = PAGE_WIDGET_IMGBTN_1;
                }
                break;
            case 2:
                piece = PAGE_WIDGET_IMGBTN_2;
                break;
            case 3:
                piece = PAGE_WIDGET_IMGBTN_3;
                break;
            case 4:
                piece = PAGE_WIDGET_IMGBTN_4;
                break;
            default:
                piece = 0;
                break;
            }
            if (piece) {
                Page_DrawWidget(
                    piece, item->x - gBrowserState->x, item->y - gBrowserState->y, 0.0f, 0.0f, color);
                if (gBrowserState->styleMode != 0) {
                    draw_page_frame_and_fade();
                }
                return;
            }
        }
        /* a button without a skin piece gets the frame too */
    case PAGE_OBJ_STRUCK:
    case PAGE_OBJ_UNDERLINED:
    case PAGE_OBJ_SUBMIT:
    case PAGE_OBJ_RESET:
    case PAGE_OBJ_BUTTON:
    case PAGE_OBJ_TEXT_INPUT:
    case PAGE_OBJ_PASSWORD:
    case PAGE_OBJ_SELECT:
    case PAGE_OBJ_RADIO:
    case PAGE_OBJ_CHECKBOX:
    case PAGE_OBJ_LINK:
    default:
        /* Anything else: the frame, from 1 dot above the item to 3 dots below it, cut at the bottom margin; nothing
           when the item starts below it. */
        state = gBrowserState;
        top = item->y - state->y - 1.0f;
        limit = 448 - state->marginBottom;
        if (top <= limit) {
            bottom = 3.0f + (item->y + item->h - state->y);
            if (!(bottom <= limit)) {
                bottom = limit;
            }
            Page_DrawFrame(color, 3, item->x - state->x - 1.0f, top,
                           3.0f + (item->x + item->w - state->x), bottom);
        }
        break;
    }
}

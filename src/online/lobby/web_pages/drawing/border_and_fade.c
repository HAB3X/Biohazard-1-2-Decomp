/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > border_and_fade.c */
/* NETWK.BIN: the lobby browser's frame around the page, and its fade. The frame has two looks: plain black borders, or
   a title bar with the page's title picture and its message buttons. A fade to or from black is drawn over whichever is
   shown. Places are pixels of the 640 by 448 screen; colours are written 0xAARRGGBB (how solid, then red, green, blue).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/html.h"
#include "capcom/browser.h"
#include "sce.h"
#include "online_lobby_web_pages_drawing_decls.h"



/* The sprites of the title bar's picture and of the two page buttons. */
#define BAR(x, y, w, h, u, v, uw, vh) Prim_DrawSprite(-1, PageTex_Get(2), x, y, w, h, u, v, uw, vh)
#define BUTTON(x, y, w, h, u, v, uw, vh) Prim_DrawSprite(-1, PageTex_Get(0), x, y, w, h, u, v, uw, vh)

/* Draws the frame around the page every frame the browser shows a page (from its steps, such as
   Browser_CloseAllDialogs): plain borders, or the title bar, the title picture for the page's look (its style mode,
   which Page_SetStyle sets: 0 no title bar) and the message buttons, then the screen filter (the page dimmed with
   half-see-through black, behind a menu or box) and any fade.
   Name: worked out from what it does.

   How the games differ: File 2's title bar draws one wide picture for each style (and has style 7); File 1 puts two or
   three pieces together.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_page_frame_and_fade(void) {
    BrowserState *state = gBrowserState;
    s16 bottom;
    s8 *fade;

    /* No title bar: four solid black borders the size of the page's margins (0xFF000001 is black too, a shade off;
       while the browser starts only top and bottom). */
    if (state->styleMode == 0) {
        if (state->plain != 0) {
            Draw_RectClipped(0xFF000000, 0.0f, 0.0f, 640.0f, state->marginTop);
            Draw_RectClipped(0xFF000000, 0.0f, gBrowserState->marginTop, gBrowserState->marginLeft,
                             448 - gBrowserState->marginBottom);
            Draw_RectClipped(0xFF000000, 0.0f, 448 - gBrowserState->marginBottom, 640.0f, 448.0f);
            Draw_RectClipped(0xFF000000, 640 - gBrowserState->marginRight, gBrowserState->marginTop, 640.0f,
                             448 - gBrowserState->marginBottom);
        } else {
            Draw_RectClipped(0xFF000001, 0.0f, 0.0f, 640.0f, state->marginTop);
            Draw_RectClipped(0xFF000001, 0.0f, 448 - gBrowserState->marginBottom, 640.0f, 448.0f);
            if (gBrowserState->initMode == 0) {
                Draw_RectClipped(0xFF000001, 0.0f, gBrowserState->marginTop, gBrowserState->marginLeft,
                                 448 - gBrowserState->marginBottom);
                Draw_RectClipped(0xFF000001, 640 - gBrowserState->marginRight, gBrowserState->marginTop, 640.0f,
                                 448 - gBrowserState->marginBottom);
            }
        }
    } else {
        /* The title bar: the bar's picture stretched along the top and bottom margins. */
        BAR(0, 0, 640, state->marginTop, 224, 0, 240, 16);
        bottom = gBrowserState->marginBottom;
        BAR(0, (s16)(448 - bottom), 640, bottom, 224, 0, 240, 16);
#ifdef VERSION_F2
        switch (gBrowserState->styleMode) {
        case 0:
            break;
        case 1:
            BAR(32, 23, 112, 24, 0, 48, 112, 72);
            break;
        case 2:
        case 3:
            BAR(32, 23, 256, 24, 0, 112, 256, 136);
            break;
        case 4:
        case 5:
            BAR(32, 23, 256, 24, 0, 136, 256, 160);
            break;
        case 7:
            BAR(32, 23, 256, 24, 0, 160, 256, 184);
            break;
        case 6:
            BAR(32, 23, 112, 24, 120, 48, 248, 72);
            break;
        }
#else
        switch (gBrowserState->styleMode) {
        case 0:
            break;
        case 1:
            BAR(32, 23, 112, 24, 0, 48, 112, 72);
            break;
        case 2:
        case 3:
            BAR(32, 23, 144, 24, 0, 0, 144, 24);
            BAR(184, 23, 112, 24, 0, 48, 112, 72);
            switch (gBrowserState->styleMode) {
            case 2:
                BAR(304, 31, 136, 16, 0, 88, 136, 104);
                break;
            case 3:
                BAR(304, 31, 96, 16, 0, 72, 96, 88);
                break;
            }
            break;
        case 4:
        case 5:
            BAR(32, 23, 176, 24, 0, 24, 176, 48);
            BAR(212, 23, 112, 24, 0, 48, 112, 72);
            switch (gBrowserState->styleMode) {
            case 4:
                BAR(332, 31, 136, 16, 0, 88, 136, 104);
                break;
            case 5:
                BAR(332, 31, 96, 16, 0, 72, 96, 88);
                break;
            }
            break;
        case 6:
            BAR(32, 23, 112, 24, 120, 48, 248, 72);
            break;
        }
#endif
        /* A page with the message buttons: lit when the page has a message (gBrowserState->msg), else plain. */
        if ((gBrowserState->style & PAGE_STYLE_MSG_ICON) >> 8) {
            if (strlen(gBrowserState->msg) != 0) {
                BUTTON(480, 30, 72, 24, 128, 128, 224, 160);
                BUTTON(552, 30, 24, 24, 160, 0, 192, 32);
            } else {
                BUTTON(480, 30, 72, 24, 128, 96, 224, 128);
                BUTTON(552, 30, 24, 24, 160, 0, 192, 32);
            }
        }
    }
    /* The screen filter, which dims the page: only on a page without the pointer, and only while something is up over
       it. With the menu hidden (0), the soft keyboard waiting (2) and no box (box kind 1), the page is not dimmed. */
    if (!(gBrowserState->style & PAGE_STYLE_POINTER)
        && (gBrowserWork->dlgMenuState != 0 || gBrowserWork->dlgInputState != 2 || gBrowserWork->dlgBoxKind != 1)) {
        drawScreenFilter();
    }
    /* The fade, a step a frame: from black (fade counts down to 0; 16 is full black) or to black (fade counts up to 0
       from below; -16 is clear). */
    if (gBrowserState->initMode != 0) {
        fade = &gBrowserState->fade;
        if (*fade > 0) {
            (*fade)--;
            Draw_RectClipped((gBrowserState->fade * 0xFF / 16) << 24, 0.0f, 0.0f, 640.0f, 448.0f);
        } else if (*fade < 0) {
            (*fade)++;
            Draw_RectClipped((gBrowserState->fade * 0xFF / 16 + 0xFF) << 24, 0.0f, 0.0f, 640.0f, 448.0f);
        }
    }
}

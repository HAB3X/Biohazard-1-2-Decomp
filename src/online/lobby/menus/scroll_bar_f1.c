/* FILE 1 JP/US ONLY | online > lobby > menus > scroll_bar_f1.c */
/* NETWK.BIN, File 1: the scroll bar at the right edge of the lobby's lists. Lobby_RunScrollBar is a widget task: every
   frame it sizes the bar by the share of the list's rows that are shown at once and puts it where the list's top row
   is, easing by the part of a row the list has scrolled (in hundredths). File 2's twin is Lobby_RunScrollBar in
   option_screen_f2.c; it reads the same values from gLobbySelection under other member names.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "online_lobby_menus_f1_decls.h"
#include "scroll_bar_f1_decls.h"

#define SCROLL_BAR_X 599            /* its left edge, in screen pixels */
#define SCROLL_BAR_START_Y 48       /* where it starts before its first frame */
#define SCROLL_BAR_WIDTH 16
#define SCROLL_TRACK_TOP 72         /* the top of the track the bar moves in */
#define SCROLL_TRACK_HEIGHT 304     /* the track's height; the bar is that times the share of rows shown */
#define SCROLL_BAR_START_HEIGHT 144

/* Lobby_RunScrollBar: draws the scroll bar at the right edge of the lobby's lists.

   What the player sees: a bar whose length shows how much of the list fits on screen and whose place shows how far
   down the list is scrolled; it glides as the list scrolls. When the game runs it: once a frame while a list is up
   (the lobby's widget tables in lobby_ptr_tables_f1.c start it).
   In: w, the bar (one of the lobby's "widgets", things it runs every frame). Step 0 (first frame) places the bar and
   carries straight on into step 1. Step 1, every frame: the bar's length is the track's height (304 dots) times rows
   shown over rows in all (the whole track when everything fits). Its top is the track's top (72) plus one step for
   each row scrolled past, less the part of a row the list is still sliding through (in hundredths of a row).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. File 2's twin is Lobby_RunScrollBar in option_screen_f2.c.
   Not in the PAL release. */
void Lobby_RunScrollBar(NetWidget *w) {
    f32 r;
    s32 n;
    s16 step;
    s16 h;
    s32 cur;
    u32 mx;

    switch (w->step) {
    case 0:
        w->step++;
        w->x = SCROLL_BAR_X;
        w->y = SCROLL_BAR_START_Y;
        w->flags |= 0x200;           /* draw it at its own size (below), not its picture's size */
        /* The bar's width and height in dots. Then on into step 1. */
        w->unk3C = SCROLL_BAR_WIDTH;
        w->unk3E = SCROLL_BAR_START_HEIGHT;
        /* fallthrough */
    case 1:
        /* cur: the rows shown at once; mx: the rows in the whole list. The bar's height is the share of the list
           shown. */
        cur = D_0062EB09[0];
        mx = D_00633E24[0];
        /* Every row fits on screen at once: the bar fills the whole track.
           Code note: the test is written mx <= cur to rebuild the original's instructions. */
        if ((s32)mx <= cur) {
            r = 1.0f;
        } else {
            r = (f32)cur / (f32)mx;
        }
        n = mx - cur;
        h = SCROLL_TRACK_HEIGHT * r;
        if (n <= 0) {
            step = 0;
        } else {
            step = (SCROLL_TRACK_HEIGHT - h) / (s16)n;
        }
        /* Its place: step dots for each row scrolled past (the number of the top row shown), less the part of a
           row the list is still sliding through (in hundredths of a row). */
        w->y = (f32)(step * D_0062EB06[0] + SCROLL_TRACK_TOP) - D_0062EB14[0] / 100.0f * step;
        w->unk3E = h;
        break;
    }
}

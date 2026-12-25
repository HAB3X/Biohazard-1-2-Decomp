// cc: mwcps2-3.0b52-030722 -O4,p
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > centring_and_page_height.c */
/* NETWK.BIN: the offset that centres a line, and the page's bottom.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z116.c, src/lobby/f/lb_z90.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/html.h"

/* set_MAX_Y_SIZE: keeps track of how tall a lobby web page is, so it can be scrolled. In: pen, the place where the
   layout has just put something. If its bottom edge is lower than the lowest so far, it becomes the page's bottom.
   Only on the pass that draws; the earlier measuring pass is ignored.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x006018C0
void set_MAX_Y_SIZE(HtmlPen *pen) {
    s32 bottom;

    if (gHtml->measure == HTML_PASS_DRAW) {
        bottom = pen->h + pen->y;
        if (gHtml->bottom < bottom) {
            gHtml->bottom = bottom;
        }
    }
}

/* get_center_data: works out how far to move a line of a web page to the right so it sits in the middle. In: line,
   the line. Out: half the room left over beside the line, while a <CENTER> tag or a centred <DIV> is open; 0
   otherwise, or when the line fills the width. Runs as the browser places each line, picture, box or link outside a
   table (Layout_PlaceRun, Layout_Image, Layout_SelectEnd, Layout_Anchor and wrap_before_item call it); the player sees
   centred text. Name: from Monster Hunter 1's symbols.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x00602900
u16 get_center_data(HtmlLine *line) {
    s32 offset;
    s32 room;

    offset = 0;
    if (gHtml->center != 0) {
        room = gHtml->width - gHtml->indent;
        if (line->w < room) {
            offset = (room - line->w) / 2;
        }
    }
    return offset;
}

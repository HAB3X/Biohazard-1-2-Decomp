/* FILE 2 ONLY | online > lobby > rooms and floors > room_header_f2.c */
/* NETWK.BIN, File 2: the room header widget (File 1's draw_header_label in the shared
   online_front_end_small.c draws one text, without the player's own line).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_lobby_screens.h"
#include "room_header_f2_decls.h"

s32 PlazaTable_GetEntryBar(s32);

/* draw_header_label: draws the heading at the top of a lobby screen.

   What the player sees: the screen's title in large letters; on a room's screen also a line naming the plaza the
   player chose and, for a plaza with a play limit, a line with the number of tries that limit allows. When the game
   runs it: every frame while the heading is up. In: w, the heading (one of the lobby's "widgets", things it runs
   every frame). Step 0 (first frame) looks up which heading this is in the game's list of headings, by the heading
   kind its maker passed (for example 5 for the plaza menu); 0 there ends the heading at once. The heading's number
   also carries three on/off marks, added to it as 0x8000, 0x4000 and 0x2000: 0x8000 a room's heading, 0x4000 a title
   from the table of titles, 0x2000 a heading whose picture is not drawn. Any of the three hides the heading's picture
   (drawn goes to 0). Then step 0 runs on into step 1. Step 1 draws it each frame: with mark 0x8000 the room's text and
   the plaza lines; with 0x4000 the title (the rest of the number, below 0x100, picks which). Step 2 ends the heading.
   Places and letter sizes are in dots.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. File 1's draw_header_label (online_front_end_small.c) draws one text only. */
void draw_header_label(NetWidget *w) {
    char buf[128];
    u16 id;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        id = f2_D_005DE0B0[w->index];
        w->pic = id;
        if (id == 0) {
            release_overlay_callback_record(w);
            break;
        }
        if ((u16)w->pic & 0x8000 || (u16)w->pic & 0x4000 || (u16)w->pic & 0x2000) {
            w->drawn = 0;
        }
        w->unk34 = -0x1A;           /* -26: a widget setting whose use is not known yet */
        /* fallthrough: on into step 1 */
    case 1:
        /* A room's heading: its text in 30-dot letters, then the plaza's line in 20-dot letters (the plaza's name as
           the server sent it, and its name from the plaza settings), and for a plaza with a play limit the tries it
           allows, in 16-dot letters. */
        if ((u16)w->pic & 0x8000) {
            ui_draw_set_size(0x1E);
            ui_draw_set_color(0);
            draw_lobby_text(0x30, 0x10, 2, D_008B90AC);
            ui_draw_set_size(0x14);
            sprintf(buf, f2_D_005F1358, f2_D_0062CAE0 + (ClassInfo_by39[0] - 1) * 0x15C + 0x18,
                    PlazaTable_GetName((ClassInfo_by39[0] - 1) & 0xFFFF));
            draw_lobby_text(0x30, 0x30, 0, buf);
            if (PlazaTable_GetEntryBar((ClassInfo_by39[0] - 1) & 0xFFFF) & 0xFF) {
#if defined(NETFRONT_REGIONAL)
                sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0]);
#else
                sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0], *D_005DCDA0[0]);
#endif
                ui_draw_set_size(0x10);
                draw_lobby_text(F2_WEST(0x1D0, 0x178), 0x30, 0, buf);
            }
        /* A title: 28-dot letters. */
        } else if ((u16)w->pic & 0x4000) {
            ui_draw_set_size(0x1C);
            ui_draw_set_color(0);
            draw_lobby_text(0x20, 0x10, 2, D_005DCFE0[(u8)w->pic]);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

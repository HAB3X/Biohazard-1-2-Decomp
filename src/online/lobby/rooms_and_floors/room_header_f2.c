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

   What the player sees: the screen's title in large letters; on a room's screen also a line naming the area the
   player chose and, for some areas, a line with a count. When the game runs it: once a frame while the heading is
   up. In: w, the heading (one of the lobby's "widgets", things it runs every frame). Step 0 (first frame) looks up
   which heading this is in a table; 0 there ends the heading at once. Step 1 draws it each frame: when the heading's
   number has bit 0x8000 set, the room's text and the area lines; when it has bit 0x4000, one title from the table of
   titles. Step 2 ends the heading.

   Games: File 2 only.
   Versions: Japanese. File 1's draw_header_label (online_front_end_small.c) draws one text only. */
void draw_header_label(NetWidget *w) {
    char buf[128];
    u16 id;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        id = f2_D_005DE0B0[w->unk3];
        w->pic = id;
        if (id == 0) {
            release_overlay_callback_record(w);
            break;
        }
        if ((u16)w->pic & 0x8000 || (u16)w->pic & 0x4000 || (u16)w->pic & 0x2000) {
            w->drawn = 0;
        }
        w->unk34 = -0x1A;
    case 1:
        if ((u16)w->pic & 0x8000) {
            ui_draw_set_size(0x1E);
            ui_draw_set_color(0);
            draw_lobby_text(0x30, 0x10, 2, D_008B90AC);
            ui_draw_set_size(0x14);
            sprintf(buf, f2_D_005F1358, f2_D_0062CAE0 + (ClassInfo_by39[0] - 1) * 0x15C + 0x18,
                    PlazaTable_GetName((ClassInfo_by39[0] - 1) & 0xFFFF));
            draw_lobby_text(0x30, 0x30, 0, buf);
            if (PlazaTable_GetEntryBar((ClassInfo_by39[0] - 1) & 0xFFFF) & 0xFF) {
                sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0], *D_005DCDA0[0]);
                ui_draw_set_size(0x10);
                draw_lobby_text(0x1D0, 0x30, 0, buf);
            }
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

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > menu_page_lines.c */
/* NETWK.BIN: the fixed text lines of the online menu pages.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "engine_text_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "menu_page_lines_decls.h"

/* draw_menu_page_lines: writes the fixed lines of text on one of the online menu's 13 pages.

   In: page, which page. Each page has a table of lines: where each goes, its letter size and its colour (0 to 4),
   and its text. A line whose across-position is -1 is centred. On page 1 two lines are greyed out (colour 4) when
   their option cannot be chosen: line 1 when D_0035EEEE is 0, and line 2 when no log-in name is saved.

   match: the line's text is read at its byte offset in the page's list (`off = i * 4`, worked out with the row),
   which is how the original has i * 4 ready before page 1's tests and the list's address only after them; with
   `D_005E67F0[page][i]` the index and the row's registers change places.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void draw_menu_page_lines(u32 page) {
    NetPageRow *row;
    char *text;
    s32 i;
    s32 off;
    s16 x;
    s16 y;
    s16 size;
    s16 color;

    switch (page) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        for (i = 0; i < D_005E6740[page]; i++) {
            row = &D_005E6700[page][i];
            x = row->x;
            y = row->y;
            size = row->size;
            color = row->color;
            off = i * 4;
            text = *(char **)((u8 *)D_005E67F0[page] + off);
            if (x == -1) {
                x = ncm_center_x((u8 *)text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(D_005E6AA0[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    case 1:
        for (i = 0; i < D_005E6740[page]; i++) {
            row = &D_005E6700[page][i];
            x = row->x;
            y = row->y;
            size = row->size;
            color = row->color;
            off = i * 4;
            if (i == 1) {
                if (D_0035EEEE[0] == 0) {
                    color = 4;
                }
            } else if (i == 2) {
                if (gDefaultLoginId[0] == 0) {
                    color = 4;
                }
            }
            text = *(char **)((u8 *)D_005E67F0[page] + off);
            if (x == -1) {
                x = ncm_center_x((u8 *)text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(D_005E6AA0[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    }
}

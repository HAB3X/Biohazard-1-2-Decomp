/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > menu_page_lines.c */
/* NETWK.BIN: the fixed text lines of the online menu pages. */
#include "common.h"
#include "engine_text_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "menu_page_lines_decls.h"

/* One line's place and look. */


#ifdef NON_MATCHING /* right length, 28 of 177 words differ: a0/a1 swap in the first loop's row loads */
/* Draws a page's lines. On page 1 the lines of options the player does not have are greyed.
   File 1 JP/US + File 2 only.
   Draft note (perm-check, 2026-12-24): page 1's colour read first (from the permuter farm) 31 -> 28, both games;
   the same order in the first loop too is 41; reading the text before page 1's if chain is 94.
   File 1 JP/US + File 2 only. */
void draw_menu_page_lines(u32 page) {
    NetPageRow *row;
    char *text;
    s32 i;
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
            text = D_005E67F0[page][i];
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
            color = row->color;
            x = row->x;
            y = row->y;
            size = row->size;
            if (i == 1) {
                if (D_0035EEEE[0] == 0) {
                    color = 4;
                }
            } else if (i == 2) {
                if (gDefaultLoginId[0] == 0) {
                    color = 4;
                }
            }
            text = D_005E67F0[page][i];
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
#endif

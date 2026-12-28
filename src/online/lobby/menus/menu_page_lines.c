/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > menu_page_lines.c */
/* NETWK.BIN: the fixed text lines of the online menu pages.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "engine_text_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "menu_page_lines_decls.h"

/* draw_menu_page_lines: writes the fixed lines of text on one of the online menu's 13 pages.

   In: page, which page. Each page has a count of lines (gNetPageLineCounts), a table of where each line goes with
   its letter size and its colour (gNetPageLines), and the lines' texts (gNetPageTexts). A line whose across-place
   is -1 is centred. The colours (0 to 4; anything higher is drawn as 4) come from gNetTextColours. On page 1 two
   lines are greyed out (colour 4) when their option cannot be chosen: line 1 when a mark of the network settings
   screens is 0 (not named yet; the same mark puts the network menu's cursor on its second line), and line 2 when no
   log-in name is saved.
   Runs every frame while one of the network settings menu's pages is on screen (draw_net_screens); the player sees
   the page's fixed lines.

   Code note: the text is found by counting 4 bytes a line into the page's list of texts (off), as the original
   does; written the plain way the steps come out in another order.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_menu_page_lines(u32 page) {
    NetPageRow *row;
    char *text;
    s32 i;
    s32 off;
    s16 x;
    s16 y;
    s16 size;
    s16 color;

    /* Every page but page 1: draw each line as its table says. */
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
#ifdef VERSION_F1_US    /* US File 1 has four more pages */
    case 13:
    case 14:
    case 15:
    case 16:
#endif
        for (i = 0; i < gNetPageLineCounts[page]; i++) {
            row = &gNetPageLines[page][i];
            x = row->x;
            y = row->y;
            size = row->size;
            color = row->color;
            off = i * 4;
            text = *(char **)((u8 *)gNetPageTexts[page] + off);
            /* Centre it if asked, set the letter size, the place and the colour, and write it. */
            if (x == -1) {
                x = ncm_center_x((u8 *)text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(gNetTextColours[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    /* Page 1: the same, but lines 1 and 2 go grey when their option cannot be chosen. */
    case 1:
        for (i = 0; i < gNetPageLineCounts[page]; i++) {
            row = &gNetPageLines[page][i];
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
            text = *(char **)((u8 *)gNetPageTexts[page] + off);
            if (x == -1) {
                x = ncm_center_x((u8 *)text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(gNetTextColours[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    }
}

// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_draw_item_page_text_f2.c */
/* The words of File 2's item page. */

#include "common.h"
#include "menu_draw_item_page_text_f2.h"

/* Writes the name of an item of the page.
   File 2 only. */
static inline void write_item_name(char *out, InvCell *cell) {
    if (cell->name == NULL) {
        if (cell->fromScene == 0) {
            sprintf(out, D_0070DD60, cell->content);
        } else {
            sprintf(out, D_0070DD70, cell->content);
        }
    } else {
        sprintf(out, D_0070DD80, cell->name);
    }
}

/* Draws the words of the item page: the name and number of the chosen item, what is offered, and the question about it.
   File 2 only. */
void Menu_DrawItemPageText(void) {
    char text[256];
    char count[256];
    s32 y;
    s32 hasOffer;
    InvCell *offered;
    InvCell *picked;
    InvCell *other;
    s32 cursor;

    if (gUiScreen->wordsWait != 0) {
        gUiScreen->wordsWait--;
        return;
    }
    y = 0x14A;
    set_font_square_size(0x14);
    offered = &gUiScreen->offeredCell;
    hasOffer = gUiScreen->offeredCell.present & 1;
    if (is_item_page_ready() != 1) {
        if (hasOffer) {
            if (gUiScreen->canTake == 0) {
                return;
            }
            set_active_font_cursor_xy(0x9A, y);
            set_active_font_packed_rgba(0x80508080);
            write_item_name(text, offered);
            draw_text_at_cursor(text);
            y += 0x14;
        }
        if ((picked = gItemCellA[0]) == NULL) {
            return;
        }
        cursor = gUiScreen->itemCursor[gUiScreen->sel];
        if ((picked->present & 1) && gItemCursor[0] != cursor) {
            if (picked->name != NULL) {
                write_item_name(text, picked);
                if (!hasOffer && item_shows_count(picked->flags, picked->content) == 1) {
                    set_active_font_packed_rgba(0x80808080);
                    set_active_font_cursor_xy(0x9A, y);
                    if (is_countable_item(picked->content) == 1) {
                        sprintf(count, D_0070DD88, get_inventory_action_help_text_unchecked(0x12), picked->count);
                    } else {
                        sprintf(count, D_0070DD90, get_inventory_action_help_text_unchecked(0xD), picked->count);
                    }
                    draw_text_at_cursor(count);
                }
            } else {
                strcpy(text, D_0070DDA0);
            }
            if (gItemMessageShown[0] != 0) {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(text);
                other = gItemCellB[0];
                if (other != NULL && other->name != NULL) {
                    sprintf(text, D_0070DDA8, other->name);
                    set_active_font_cursor_xy(0x9A, y + 0x14);
                    set_active_font_packed_rgba(0x80508080);
                    draw_text_at_cursor(text);
                    set_active_font_cursor_xy(0x9A, y + 0x14);
                    set_active_font_packed_rgba(0x80808080);
                    if (gItemPopupKind[0] == 9) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(0x14));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(0x10));
                    }
                } else {
                    set_active_font_cursor_xy(0x9A, y);
                    set_active_font_packed_rgba(0x80808080);
                    if (gItemPopupKind[0] == 9) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(0x15));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(0x11));
                    }
                }
                return;
            }
            if (hasOffer) {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80808080);
                if (D_00723F96[0] != 0) {
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                    if (D_00491354[0] >= 2) {
                        if (D_00723F97[0] == 0) {
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                            draw_text_at_cursor(D_0070DDB0);
                            set_active_font_packed_rgba(0x80000080);
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                            set_active_font_packed_rgba(0x80808080);
                        } else {
                            set_active_font_packed_rgba(0x80000080);
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                            set_active_font_packed_rgba(0x80808080);
                            draw_text_at_cursor(D_0070DDB0);
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                        }
                    }
                } else if (test_same_content_inventory_pair(picked, offered) != 0) {
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                } else {
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xA));
                }
                set_active_font_cursor_xy(0x9A, y + 0x14);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(text);
            } else {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(text);
            }
        } else {
            set_active_font_cursor_xy(0x9A, y);
            if (hasOffer) {
                set_active_font_packed_rgba(0x80808080);
                draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xB));
            } else {
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(D_0070DDB8);
            }
        }
        if ((D_00720BE1[0] == 1 && D_00720BE2[0] == 0) ||
            (D_00720BE1[0] == 2 && (D_00720BE2[0] == 0 || D_00720BE2[0] == 2))) {
            if (picked->present != 0 && picked->text != NULL) {
                set_active_font_cursor_xy(0x9A, y + 0x28);
                set_active_font_packed_rgba(0x80808080);
                if (D_00723EE0[0] == 0) {
                    draw_text_at_cursor(picked->text);
                }
            }
        }
        set_active_font_cursor_xy(0x9A, y);
        set_active_font_packed_rgba(0x80808080);
    } else {
        picked = gItemCellA[0];
        if (picked == NULL) {
            return;
        }
        if (picked->present & 1) {
            if (picked->name != NULL) {
                write_item_name(text, picked);
            } else {
                strcpy(text, D_0070DDA0);
            }
        }
        set_active_font_cursor_xy(0x9A, 0x14A);
        set_active_font_packed_rgba(0x80508080);
        draw_text_at_cursor(text);
    }
}

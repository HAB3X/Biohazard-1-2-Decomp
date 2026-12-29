/* FILE 1 ONLY | menus > inventory map and files > menu_draw_item_page_text_f1.c */
/* The words at the bottom of File 1's item page. File 2's copy is menu_draw_item_page_text_f2.c. */

#include "common.h"
#include "menu_ver.h"
#include "ver.h"
#include "sce.h"
#include "options.h"
#include "ctrl.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "menu_draw_item_page_text_f1_decls.h"

/* Where the item's description starts, from the left. */
#ifdef VERSION_F1_PAL
#define PAL_INFO_TEXT_X 0x98
#else
#define PAL_INFO_TEXT_X 0x9A
#endif

/* Writes a cell's name into buf: its words, or, without them, its number (in one of two forms). match: written out in
   each place, as in the original. */
#define FORMAT_CELL_NAME(buf, c) \
    do { \
        if ((c)->name == NULL) { \
            if ((c)->fromScene == 0) { \
                sprintf(buf, D_0070DD60, (c)->content); \
            } else { \
                sprintf(buf, D_0070DD70, (c)->content); \
            } \
        } else { \
            sprintf(buf, D_0070DD80, (c)->name); \
        } \
    } while (0)

/* Draws the bottom info area of the item screen: the picked item's name, the highlighted item's name, count or
   ammo, the combine or exchange prompt (including the yes/no choice), and the item's description line. */
void Menu_DrawItemPageText(void) {
    char buf1[256];
    char buf2[256];
    InvCell *held;
    s32 y;
    s32 hasHeld;
    InvCell *sel;
    InvCell *c;
    s32 cnt;
    s32 part;

    if (gUiScreen->wordsWait != 0) {
        gUiScreen->wordsWait--;
        return;
    }
    y = 0x14A;
    set_font_square_size(20);
    held = &gUiScreen->offeredCell;
    hasHeld = gUiScreen->offeredCell.present & 1;
    if (is_item_page_ready() != 1) {
        if (hasHeld != 0) {
            if (gUiScreen->canTake == 0) {
                return;
            }
            set_active_font_cursor_xy(0x9A, y);
            set_active_font_packed_rgba(0x80508080);
            FORMAT_CELL_NAME(buf1, held);
            draw_text_at_cursor(buf1);
            y += 20;
        }
        if ((sel = gItemCellA[0]) == NULL) {
            return;
        }
        cnt = gUiScreen->itemCount[gUiScreen->sel];
        if ((sel->present & 1) && gItemCursor[0] != cnt) {
            if (sel->name != NULL) {
                FORMAT_CELL_NAME(buf1, sel);
                if (hasHeld == 0 && item_shows_count(sel->flags, sel->content) == 1) {
                    set_active_font_packed_rgba(0x80808080);
                    set_active_font_cursor_xy(0x9A, y);
                    if (is_countable_item(sel->content) == 1) {
                        sprintf(buf2, D_0070DD88, get_inventory_action_help_text_unchecked(18), sel->count);
                    } else {
                        sprintf(buf2, D_0070DD90, get_inventory_action_help_text_unchecked(13), sel->count);
                    }
                    draw_text_at_cursor(buf2);
                }
            } else {
                strcpy(buf1, D_0070DDA0);
            }
            if (gItemMessageShown[0] != 0) {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(buf1);
                if (gItemCellB[0] != NULL && gItemCellB[0]->name != NULL) {
                    sprintf(buf1, D_0070DDA8, gItemCellB[0]->name);
                    set_active_font_cursor_xy(0x9A, y + 20);
                    set_active_font_packed_rgba(0x80508080);
                    draw_text_at_cursor(buf1);
                    set_active_font_cursor_xy(0x9A, y + 20);
                    set_active_font_packed_rgba(0x80808080);
                    if (gItemPopupKind[0] == 9) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(20));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(16));
                    }
                } else {
                    set_active_font_cursor_xy(0x9A, y);
                    set_active_font_packed_rgba(0x80808080);
                    if (gItemPopupKind[0] == 9) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(21));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(17));
                    }
                }
                return;
            }
            if (hasHeld != 0) {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80808080);
                if (D_00723F96[0] != 0) {
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                    if (D_0048C014[0] >= 2) {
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
                } else {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
                    /* These discs draw the item's name under the prompt only when the prompt is no question, and for
                       the items 0x190 to 0x1C1 only say that the two cannot go together. */
                    if (test_same_content_inventory_pair((InvEntry *)sel, (InvEntry *)held) != 0) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                        set_active_font_cursor_xy(0x9A, y + 20);
                        set_active_font_packed_rgba(0x80508080);
                        draw_text_at_cursor(buf1);
                    } else if (sel->content < 0x190 || sel->content >= 0x1C2) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(10));
                        set_active_font_cursor_xy(0x9A, y + 20);
                        set_active_font_packed_rgba(0x80508080);
                        draw_text_at_cursor(buf1);
                    } else {
                        set_active_font_cursor_xy(0x9A, y);
                        set_active_font_packed_rgba(0x80808080);
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(11));
                    }
#else
                    if (test_same_content_inventory_pair((InvEntry *)sel, (InvEntry *)held) != 0) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(10));
                    }
#endif
                }
#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)
                set_active_font_cursor_xy(0x9A, y + 20);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(buf1);
#endif
            } else {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(buf1);
            }
        } else {
            set_active_font_cursor_xy(0x9A, y);
            if (hasHeld != 0) {
                set_active_font_packed_rgba(0x80808080);
                draw_text_at_cursor(get_inventory_action_help_text_unchecked(11));
            } else {
                set_active_font_packed_rgba(0x80508080);
#ifndef VERSION_F1_PAL
#ifndef VERSION_F1_PAL
                draw_text_at_cursor(D_0070DDB8);
#endif
#endif
            }
        }
        part = D_00720BE1[0];
        if ((part == 1 && D_00720BE2[0] == 0) ||
            (part == 2 && (D_00720BE2[0] == 0 || D_00720BE2[0] == 2))) {
            if (sel->present != 0 && sel->text != NULL) {
                set_active_font_cursor_xy(PAL_INFO_TEXT_X, y + 40);
                set_active_font_packed_rgba(0x80808080);
                if (D_00723EE0[0] == 0) {
                    draw_text_at_cursor(sel->text);
                }
            }
        }
        set_active_font_cursor_xy(0x9A, y);
        set_active_font_packed_rgba(0x80808080);
    } else {
        c = gItemCellA[0];
        if (c != NULL) {
            if (c->present & 1) {
                if (c->name != NULL) {
                    FORMAT_CELL_NAME(buf1, c);
                } else {
                    strcpy(buf1, D_0070DDA0);
                }
            }
            set_active_font_cursor_xy(0x9A, 0x14A);
            set_active_font_packed_rgba(0x80508080);
            draw_text_at_cursor(buf1);
        }
    }
}

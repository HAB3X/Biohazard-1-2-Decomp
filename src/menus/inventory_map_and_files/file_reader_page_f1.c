/* FILE 1 ONLY | menus > inventory map and files > file_reader_page_f1.c */
/* GAME.BIN (File 1 only): the in-game menu's file pages (the documents found in the scenario: their list and the reader
   that shows one, page by page), the special item list page, and the virus percentage counter. File 2's versions have
   another layout. Places are in pixels on the 640 by 448 screen.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "capcom/render_state.h"
#include "ctrl_bits.h"
#include "world_state.h"
#include "uiscreen.h"
#include "options.h"
#include "enemy.h"
#define TEXT_LENGTH(s) strlen(s)
#include "actor_step.h"
#include "gamedecl.h"
#include "inventory_screens_f2.h"
#include "item_msg_bg.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "capcom/lobby_a.h"
#include "inventory_map_and_files_f1_decls.h"

/* A 12-byte entry of the UI atlas tables (draw_ui_sprites). */

extern s8 D_00720BA4[];
extern u8 *D_0023BFB4;

s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);
void set_font_square_size(s32 n);
void set_active_font_packed_rgba(u32 rgba);
f32 Player_GetVirusPercent(void);
s32 fptodp(f32 v);
s32 strlen(void *s);
void String_CopyInverted();

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
/* Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the
   <c0> and <c1> colour tags, and the arrows for the neighbouring pages.
   SLES_515.89 and the US discs: the letters are one size in every language, and the body is walked to its end
   mark.
   Games: File 1 only.
   Versions: The USA and PAL releases only. */
void draw_file_text_page(void) {
    /* match: the disc's code needs this order of the locals */
#ifdef VERSION_F1_US
    s32 chars;      /* the US discs count the letters, as the Japanese disc does */
#endif
    char line[256];
    s32 ty;
    char *dst;
    s32 start;
    u32 len;
    s32 *entry;
    s32 i;
    s32 end;
    u8 *base;
    s32 x;
    s32 n;
    char *src;
    char text[256];
#ifdef VERSION_F1_US
    s32 pos;
#endif

    base = D_0023BFB4;
    entry = gUiScreen->pages;
    for (i = 0; i < gUiScreen->page; i++) {
        entry++;
    }
    if (i == gUiScreen->pageCount - 1) {
        end = (s32)gUiScreen->bankEnd - (s32)base;
    } else {
        end = entry[1];
    }
    start = entry[0];
    len = end - start;
    if (len < 0x100) {
        set_active_font_draw_order(-2);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_palette_index(0);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x8C, 0x9C);
        sprintf(line, D_0070DDF8, gUiScreen->title);
        draw_text_at_cursor(line);
        set_font_square_size(0x14);
        x = 0x1D8;
        sprintf(line, D_0070DE00, gUiScreen->page + 1, gUiScreen->pageCount);
        n = TEXT_LENGTH(line) - 3;
        if (n > 0) {
            x -= n * 10;
        }
        set_active_font_cursor_xy(x, 0x80);
        draw_text_at_cursor(line);
        memcpy(line, (u8 *)(start + (s32)base), len);   /* match: the offset is added first */
        line[len] = 0;
        set_font_square_size(0x14);
        x = 0x82;
        if (gOptions.language == 0) {
            x = 0x8C;
            ty = 0xB8;
        } else {
            ty = 0xB8;
        }
        String_CopyInverted(line, text);
        set_active_font_cursor_xy(x, ty);
        set_active_font_packed_rgba(0x80808080);
#ifdef VERSION_F1_US
        src = text;
        line[0] = 0;
        dst = line;
        chars = strlen(src);
        for (pos = 0; pos < chars; pos++) {
#else
        line[0] = 0;
        dst = line;
        src = text;
        while (*src != 0) {
#endif
            if (*src == '\n') {
                *dst = 0;
                draw_text_at_cursor(line);
                ty += 0x14;
                set_active_font_cursor_xy(x, ty);
                line[0] = 0;
                dst = line;
                src++;
            } else if (*src == '<') {
                if (src[1] == 'c' && src[3] == '>') {
                    *dst = 0;
                    draw_text_at_cursor(line);
                    line[0] = 0;
                    dst = line;
                    if (src[2] == '0') {
                        set_active_font_packed_rgba(0x80808080);
                    } else {
                        set_active_font_packed_rgba(0x80008000);
                    }
                    src += 4;
                } else {
                    *dst = *src;
                    src++;
                    dst++;
                }
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
        *dst = 0;
        draw_text_at_cursor(line);
        if (gUiScreen->page != 0) {
            draw_ui_sprites(D_006FF188, 1, -1);
        }
        if (gUiScreen->page != gUiScreen->pageCount - 1) {
            draw_ui_sprites(D_006FF194, 1, -1);
        }
    }
}
#else

/* Draws the open file's text page: the title, the page counter ("2/5"), then the page's text with its line breaks and
   colour tags (<c0> grey, <c1> green), and the arrows when there is a page before or after. Runs every frame while a
   file is open in the menu (draw_file_reader_page). Pages longer than 255 bytes (about 127 Japanese letters) are not
   drawn. The text is 20 dots a line in Japanese, 18 in other languages. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the USA and PAL releases. */
void draw_file_text_page(void) {
    char line[256];
    char text[256];
    char *dst;
    s32 start;
    u32 len;
    s32 *entry;
    s32 i;
    s32 end;
    u8 *base;
    s32 x;
    s32 y;
    s32 n;
    char *src;
    s32 height;
    s32 pos;
    s32 chars;
    s32 tx;
    s32 ty;

    /* The line height: 20 pixels in Japanese (language 0), 18 otherwise. */
    if (gOptions.language == 0) {
        height = 0x14;
    } else {
        height = 0x12;
    }
    base = D_0023BFB4;
    /* Find this page's text in the file: from its start to the next page's start (or the end of the text bank). */
    entry = gUiScreen->pages;
    for (i = 0; i < gUiScreen->page; i++) {
        entry++;
    }
    if (i == gUiScreen->pageCount - 1) {
        end = (s32)gUiScreen->bankEnd - (s32)base;
    } else {
        end = entry[1];
    }
    start = entry[0];
    len = end - start;
    if (len < 0x100) {
        set_active_font_draw_order(-2);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_palette_index(0);
        set_font_square_size(height);
        set_active_font_cursor_xy(0x90, 0x88);
        /* The title, then the page counter at the top right. */
        sprintf(line, D_0070DDF8, gUiScreen->title);
        draw_text_at_cursor(line);
        if (gOptions.language == 0) {
            set_font_square_size(height);
            x = 0x1D8;
            y = 0x80;
        } else {
            set_font_square_size(height - 2);
            x = 0x1D8;
            y = 0x78;
        }
        sprintf(line, D_0070DE00, gUiScreen->page + 1, gUiScreen->pageCount);
        n = strlen(line) - 3;
        if (n > 0) {
            x -= n * (height / 2);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
        /* Copy the page's text out and turn it the right way (String_CopyInverted). */
        memcpy(line, (u8 *)(start + (s32)base), len);   /* match: the place in the text is added first, as the
                                                           original. */
        line[len] = 0;
        set_font_square_size(height);
        tx = 0x80;
        if (gOptions.language == 0) {
            tx = 0x8C;
            ty = 0xB8;
        } else {
            ty = 0xB8;
        }
        String_CopyInverted(line, text);
        set_active_font_cursor_xy(tx, ty);
        set_active_font_packed_rgba(0x80808080);
        src = text;
        line[0] = 0;
        dst = line;
        chars = strlen(src);
        /* Draw the text a run at a time: a line break moves down a line; <c0> and <c1> change the colour. A 4-letter
           tag counts as one step of this loop, so the loop goes 3 bytes past the text's end for each tag. */
        for (pos = 0; pos < chars; pos++) {
            if (*src == '\n') {
                *dst = 0;
                draw_text_at_cursor(line);
                ty += height;
                set_active_font_cursor_xy(tx, ty);
                line[0] = 0;
                dst = line;
                src++;
            } else if (*src == '<') {
                if (src[1] == 'c' && src[3] == '>') {
                    *dst = 0;
                    draw_text_at_cursor(line);
                    line[0] = 0;
                    dst = line;
                    if (src[2] == '0') {
                        set_active_font_packed_rgba(0x80808080);
                    } else {
                        set_active_font_packed_rgba(0x80008000);
                    }
                    src += 4;
                } else {
                    *dst = *src;
                    src++;
                    dst++;
                }
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
        *dst = 0;
        draw_text_at_cursor(line);
        /* The arrows to the pages before and after. */
        if (gUiScreen->page != 0) {
            draw_ui_sprites(D_006FF188, 1, -1);
        }
        if (gUiScreen->page != gUiScreen->pageCount - 1) {
            draw_ui_sprites(D_006FF194, 1, -1);
        }
    }
}
#endif

/* Draws the file list page each frame while it is up (draw_item_file_pages): the frame, then the open file (its icon
   and text page) when one is open (menu step 3), or else up to six file names from the scenario's file texts, from
   the scroll place, with the selection bars on the chosen row and the scroll arrows. A file shows only when it has
   been found, or when the game's switch 0x5B (a developer setting) is on. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_file_reader_page(void) {
    UiSprite s;
    u8 text[256];
    UiSprite *q;
    s16 *py;
    s32 j;
    s32 size;
    s32 shown;
    u8 *base;
    s32 *p;
    s16 *ys;
    s32 i;
    s32 count;

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    i = count_sprites(q) - 1;
    draw_ui_sprites(q, i, -1);
    q += i;
    s = *q;
    s.x = D_0023B20C;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_006FF060, count_sprites(D_006FF060), -1);
    /* A file is open: its icon and its text page. */
    if (gMenu.step == 3) {
        append_file_icon_sprite(gUiScreen->unk3108);
        enqueue_file_icon_packet();
        draw_file_text_page();
        return;
    }
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p != NULL) {
        set_font_square_size(0x14);
        count = p[0];
        ys = D_006FF160;
        shown = 0;
        i = 0;
        py = &s.y;
        p++;
        /* Each file in the bank: the found ones count; those from the scroll place are drawn, six at most, with the
           bars on the chosen row. */
        for (; i < count; i++) {
            size = *p;
            if (disabled_feature_query_zero(0x5B) != 0 || FlagBank_Test(i) != 0) {
                if (shown >= gUiScreen->scroll) {
                    if (shown > gUiScreen->scroll + 5) {
                        break;
                    }
                    decode_message_text_range(text, base, p[2], p[3]);
                    set_active_font_cursor_xy(0x90, *ys++);
                    draw_text_at_cursor((char *)text);
                    if (shown == gUiScreen->row + gUiScreen->scroll) {
                        for (j = 0; j < 3; j++) {
                            s = D_006FF1B0[j];
                            *py = D_006FF1E0[gUiScreen->row];
                            draw_ui_sprites(&s, 1, -1);
                        }
                    }
                }
                shown++;
            }
            p = (s32 *)(base + size);
        }
        /* The arrows: up when the list is scrolled, down when there are more files below. */
        if (gUiScreen->scroll != 0) {
            draw_ui_sprites(D_006FF170, 1, -1);
        }
        if (shown < gUiScreen->entryCount && shown != 0) {
            draw_ui_sprites(D_006FF17C, 1, -1);
        }
    }
}


/* Draws the chosen player's virus percentage at the bottom right of the item screen ("12.34%"), as picture digits: the
   whole part 14 by 24 dots, the dot and the fraction 10 by 16. Runs every frame while the item screen is up. Not
   drawn when the player's status mark 0x1000 (not named yet) is on, or the four number pictures (picture slots 0x2600
   to 0x2603) are not loaded. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Inventory_DrawVirusPercent(void) {
    UiSprite s;
    u8 text[32];
    s32 len;
    s32 i;
    s32 x;
    s32 dot;
    s16 *px;
    s16 *pw;
    s16 *ph;
    s16 *py;
    s32 d;
    s32 pad;
    s8 c;

    if (D_0048C024[0] == 0 && !(D_00477974[gGamePlayerNo[0]].flags & 0x1000)) {
        flSetRenderState(RS_ZWRITE, 1);
        if (gMenuDrawRegistered[0] == 0) {
            queue_menu_background(1);
        }
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        /* Find the four number pictures; without them draw nothing. */
        D_00723EB4[0] = rescache_lookup_current(0x2600);
        D_00723EB8[0] = rescache_lookup_current(0x2601);
        D_00723EBC[0] = rescache_lookup_current(0x2602);
        D_00723EC0[0] = rescache_lookup_current(0x2603);
        if (D_00723EB4[0] == 0 || D_00723EB8[0] == 0 || D_00723EBC[0] == 0 || D_00723EC0[0] == 0) {
            return;
        }
        draw_ui_sprites(D_006FEDEC, 1, -1);
        /* The percentage as text, right-aligned in 6 places (14 pixels each). */
        sprintf(text, D_0070DE08, fptodp(Player_GetVirusPercent()));
        len = TEXT_LENGTH(text);
        x = 0x214;
        pad = 6 - len;
        if (pad > 0) {
            x += pad * 0xE;
        }
        s.kind = 0;
        dot = 0;
        s.flip = 0;
        i = 0;
        px = &s.x;
        pw = &s.w;
        ph = &s.h;
        py = &s.y;
        /* match: the picture's settings are written through pointers set before the loop, as the original. */
        /* Each digit as a picture (picture 0x26 + the digit; the dot is 0x30); after the dot they are smaller. Then the
           % sign (picture 0x31). */
        for (; i < len; i++) {
            c = text[i];
            if (c == '.') {
                d = 0xA;
                dot = 1;
            } else {
                d = c - '0';
            }
            s.id = d + 0x26;
            *px = x;
            if (dot == 0) {
                *pw = 0xE;
                *ph = 0x18;
                *py = 0x190;
            } else {
                *pw = 0xA;
                *ph = 0x10;
                *py = 0x198;
            }
            draw_ui_sprites(&s, 1, -1);
            if (dot == 0) {
                x += 0xE;
            } else {
                x += 0xA;
            }
        }
        s.id = 0x31;
        *px = x;
        draw_ui_sprites(&s, 1, -1);
        flSetRenderState(RS_ZWRITE, 1);
    }
}

/* update_file_reader_page: the file list and the file reader, one frame at a time.

   What the player sees. The third page of the in-game menu: the list of files (the documents found in the scenario).
   Six rows fit on screen; up and down move the highlight and scroll the list. Confirm opens the highlighted file to
   read; left and right then turn its pages, and cancel goes back to the list.

   When the game runs it. Once every frame while this page of the menu is open (gameplay_ui_update_dispatch calls
   it). Name: worked out from what it does.

   The steps (MenuListStep, kept in gMenu.step):
     0 SET_UP   count the files found, highlight the first row          -> 1
     1 WAIT     nothing to show until a file is found; cancel closes    -> 2
     2 BROWSE   move the highlight, scroll, change page, open or close  -> 3
     3 SHOWN    a file is open: turn its pages; cancel goes back        -> 2

   It is the twin of update_special_item_list_page (special_item_list_page.c). Two things differ: the count comes
   from count_found_files and is taken once, at step 0; and step 3 can turn pages. File 2's version of this page is
   update_file_pages_menu (item_screen_f2.c).

   Nothing comes out: the function changes the menu's memory and plays the menu sounds.
   Games: File 1 only.
   Versions: Japanese. */
void update_file_reader_page(void) {
    u8 *row_ptr;
    s16 *scroll_ptr;
    u32 repeat;
    s16 *scroll_ptr2;
    UiScreen *list2;
    u8 *row_ptr2;
    UiScreen *list;
    s32 step;
    Menu *menu = &gMenu;

    /* The menu shuts by itself when the character whose items are shown can no longer use it. Then there is nothing
       to do. */
    if (close_menu_if_not_usable() != 1) {
        step = menu->step;
        /* While waiting or browsing, the two page buttons ask for the menu's next or previous page. */
        if (step == MENULIST_STEP_WAIT || step == MENULIST_STEP_BROWSE) {
            if (menu->pressed & CTRL_MENU_NEXT_PAGE) {
                menu->changePage = MENU_PAGE_NEXT;
                return;
            }
            if (menu->pressed & CTRL_MENU_PREV_PAGE) {
                menu->changePage = MENU_PAGE_PREVIOUS;
                return;
            }
        }
        switch (step) {
        default:
            return;
        case MENULIST_STEP_SET_UP:
            /* Step 0: the highlight goes to the first row of an unscrolled list, and the files found are counted.
               D_00720BA4 is a mark all three list pages set here; what reads it is not known. Nor is the use of
               unk3074 and unk3075. */
            D_00720BA4[0] = 1;
            gUiScreen->unk3074 = 0;
            gUiScreen->unk3075 = 0;
            gUiScreen->row = 0;
#ifdef VERSION_F1_PAL
            *((u8 *)gUiScreen + MENU_AT(0x3077)) = 0xFF;    /* SLES_515.89: no file open yet */
#endif
            gUiScreen->entryCount = (u8)count_found_files();
            gUiScreen->scroll = 0;
            menu->step++;
            return;
        case MENULIST_STEP_WAIT:
            /* Step 1: with a file to show, go on to browsing. With none, the close button and cancel shut the
               menu. */
            if (gUiScreen->entryCount != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
            }
            break;
        case MENULIST_STEP_BROWSE:
            /* Step 2: the player is looking through the list. repeat holds the directions pressed this frame, and
               again every so often while one is held down. */
            repeat = menu->repeat;
            /* match: the row and the scroll are written through pointers of their own, and the list is read as its
               own type; without both the code comes out different from the game's. */
            if (repeat & CTRL_MENU_UP) {
                /* Up: move the highlight up a row; on the top row, scroll the list up by one instead. Each plays
                   the cursor sound. */
                list = (UiScreen *)gUiScreen;
                row_ptr = &list->row;
                if (list->row != 0) {
                    *row_ptr = list->row - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                scroll_ptr = &list->scroll;
                if (list->scroll != 0) {
                    *scroll_ptr = list->scroll - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
            }
            if (repeat & CTRL_MENU_DOWN) {
                /* Down: above the bottom row the highlight moves down, unless it is already on the last file. On
                   the bottom row the list scrolls down, unless its last file is showing. */
                list2 = (UiScreen *)gUiScreen;
                row_ptr2 = &list2->row;
                if (list2->row != MENULIST_LAST_ROW) {
                    if (list2->row != list2->entryCount - 1) {
                        *row_ptr2 = list2->row + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scroll_ptr2 = &list2->scroll;
                    if (list2->scroll + MENULIST_LAST_ROW != list2->entryCount - 1) {
                        *scroll_ptr2 = list2->scroll + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            /* The close button or cancel shuts the menu. */
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
                return;
            }
            /* Confirm opens the highlighted file at its first page (step 3), with the confirm sound. The file's
               place in the whole list is its row on screen plus the rows scrolled past. */
            if (menu->pressed & CTRL_CONFIRM) {
                gUiScreen->page = 0;
                menu->step++;
                open_found_file(gUiScreen->row + gUiScreen->scroll);
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case MENULIST_STEP_SHOWN:
            /* Step 3: a file is open. The close button shuts the menu; cancel goes back to the list (step 2) with
               the "back" sound. */
            if (menu->pressed & CTRL_MENU_CLOSE) {
                close_status_menu();
                return;
            }
            if (menu->pressed & CTRL_MENU_CANCEL) {
                menu->step--;
                request_bank_zero_sound_event_one();
                return;
            }
            /* Right turns to the next page, unless this is the last one. Sound 10 is the page turn. */
            if (menu->repeat & CTRL_MENU_RIGHT) {
                if (gUiScreen->page != gUiScreen->pageCount - 1) {
                    gUiScreen->page++;
                    play_bank_sound_default(10, 0);
                    return;
                }
            }
            /* Left turns back a page, unless this is the first one. */
            if (menu->repeat & CTRL_MENU_LEFT) {
                if (gUiScreen->page != 0) {
                    gUiScreen->page--;
                    play_bank_sound_default(10, 0);
                }
            }
            break;
        }
    }
}

#ifdef VERSION_F1_PAL
extern s16 gListTabPlaces[];            /* 0x6F2AA0: the three tabs' x, then their widths */
extern s16 gListTabLabelWidths[];       /* 0x6F2AB0: each tab's label width in each of the six languages */
#endif

/* Draws the special item list page each frame: the frame, then either the chosen item's name and description (menu step
   3) or up to six names from the scroll place with the selection bars on the chosen row, and the scroll arrows. Without
   the game's switch 0x5B (a developer setting), the list holds only the items found. Runs each frame while the page is
   up (draw_item_file_pages). Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_special_item_list_page(void) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    /* match: the disc's code needs this order of the locals */
    UiSprite s;
    UiSprite *q;
    s32 id;
    s32 count;
    s32 k;
    s32 i;
    s32 j;
    s16 *ys;
    s16 *py;
#else
    UiSprite s;
    UiSprite *q;
    s16 *py;
    s32 id;
    s32 count;
    s32 k;
    s32 i;
    s32 j;
    s16 *ys;
#endif
#ifdef VERSION_F1_PAL
    s16 *pw;
    s16 *px;
    s32 x;
    s32 lang;
    s16 *place;
#endif

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    count = count_sprites(q) - 1;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 draws the frame piece by piece: every second piece is a tab's label, which it centres in the
       tab for the chosen language. */
    i = 0;
    pw = &s.w;
    px = &s.x;
    for (; i < count; i++) {
        s = *q;
        q++;
        if (i % 2 != 0) {
            k = i / 2;
            lang = gOptions.language;
            place = &gListTabPlaces[k];
            x = place[0];
            x += (0x50 - gListTabLabelWidths[lang + k * 6]) / 2;
            *pw = place[3];
            *px = x;
        }
        draw_ui_sprites(&s, 1, -1);
    }
    s = *q;
    *px = D_0023B20A;
#else
    draw_ui_sprites(q, count, -1);
    q += count;
    s = *q;
    s.x = D_0023B20A;
#endif
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_006FF060, count_sprites(D_006FF060), -1);
    /* An item is open: its name and description. */
    if (gMenu.step == 3) {
        id = gUiScreen->row + gUiScreen->scroll;
        if (disabled_feature_query_zero(0x5B) == 0) {
            id = gWorldState.files[id];
        }
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x8C, 0x8C);
        draw_text_at_cursor((char *)SpecialItem_CopyName(id));
        set_active_font_cursor_xy(0x8C, 0xB4);
        draw_text_at_cursor((char *)copy_special_item_description(id));
    } else {
        /* The list: six names at most from the scroll place. */
        if (gUiScreen->entryCount == 0) {
            return;
        }
        set_font_square_size(0x14);
        ys = D_006FF160;
        k = 0;
        count = gUiScreen->entryCount;
        i = gUiScreen->scroll;
        py = &s.y;
        for (; i < count; k++, i++) {
            if (k < 6 && i < count) {
                set_active_font_cursor_xy(0x90, *ys++);
                if (disabled_feature_query_zero(0x5B) != 0) {
                    draw_text_at_cursor((char *)SpecialItem_CopyName(i));
                } else {
                    draw_text_at_cursor((char *)SpecialItem_CopyName(gWorldState.files[i]));
                }
                if (k == gUiScreen->row) {
                    for (j = 0; j < 3; j++) {
                        s = D_006FF1B0[j];
                        *py = D_006FF1E0[gUiScreen->row];
                        draw_ui_sprites(&s, 1, -1);
                    }
                }
            }
        }
        /* The arrows: up when the list is scrolled, down when there are more below. */
        if (gUiScreen->scroll != 0) {
            draw_ui_sprites(D_006FF170, 1, -1);
        }
        if (k > 6) {
            draw_ui_sprites(D_006FF17C, 1, -1);
        }
    }
    draw_menu_border();
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
}

u8 D_0070DDF8[7] = "\201u%s\201v";   /* 「%s」: the title in quotation marks */

/* FILE 1 ONLY | menus > inventory map and files > file_reader_page_f1.c */
/* GAME.BIN (File 1 only): the file reader page of the in-game menu and the virus percentage counter. File 2's
   versions have another layout. */

#include "common.h"
#include "uiscreen.h"
#include "options.h"
#include "enemy.h"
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

#define LIST ((ListView *)gUiScreen)

extern u16 D_0048BE02[];
extern FileListMenu D_00720BE0;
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

/* Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the
   <c0> and <c1> colour tags, and the arrows for the neighbouring pages.
   File 1 only. */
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

    if (gOptions.language == 0) {
        height = 0x14;
    } else {
        height = 0x12;
    }
    base = D_0023BFB4;
    entry = LIST->pages;
    for (i = 0; i < LIST->page; i++) {
        entry++;
    }
    if (i == LIST->page_count - 1) {
        end = (s32)LIST->bank_end - (s32)base;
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
        sprintf(line, D_0070DDF8, LIST->title);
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
        sprintf(line, D_0070DE00, LIST->page + 1, LIST->page_count);
        n = strlen(line) - 3;
        if (n > 0) {
            x -= n * (height / 2);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
        memcpy(line, (u8 *)(start + (s32)base), len);   /* match: the offset is added first */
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
        if (LIST->page != 0) {
            draw_ui_sprites(D_006FF188, 1, -1);
        }
        if (LIST->page != LIST->page_count - 1) {
            draw_ui_sprites(D_006FF194, 1, -1);
        }
    }
}

/* Draws the file reader page: the frame, then the open file's icon and text, or else up to six names from the
   text bank at D_0023BFB4 with the selection bars on the chosen row and the scroll arrows.
   File 1 only. */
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
    if (D_00720BE0.step == 3) {
        append_file_icon_sprite(LIST->unk3108);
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
        for (; i < count; i++) {
            size = *p;
            if (disabled_feature_query_zero(0x5B) != 0 || FlagBank_Test(i) != 0) {
                if (shown >= LIST->scroll) {
                    if (shown > LIST->scroll + 5) {
                        break;
                    }
                    decode_message_text_range(text, base, p[2], p[3]);
                    set_active_font_cursor_xy(0x90, *ys++);
                    draw_text_at_cursor((char *)text);
                    if (shown == LIST->row + LIST->scroll) {
                        for (j = 0; j < 3; j++) {
                            s = D_006FF1B0[j];
                            *py = D_006FF1E0[LIST->row];
                            draw_ui_sprites(&s, 1, -1);
                        }
                    }
                }
                shown++;
            }
            p = (s32 *)(base + size);
        }
        if (LIST->scroll != 0) {
            draw_ui_sprites(D_006FF170, 1, -1);
        }
        if (shown < LIST->count && shown != 0) {
            draw_ui_sprites(D_006FF17C, 1, -1);
        }
    }
}


/* Draws the selected player's virus percentage as sprite digits, unless the player's flag 0x1000 is set or the
   item message textures are missing.
   File 1 only. */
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
        flSetRenderState(0x6C, 1);
        if (gMenuDrawRegistered[0] == 0) {
            queue_menu_background(1);
        }
        flSetRenderState(0x6C, 0);
        set_blend_mode(4, 5);
        D_00723EB4[0] = rescache_lookup_current(0x2600);
        D_00723EB8[0] = rescache_lookup_current(0x2601);
        D_00723EBC[0] = rescache_lookup_current(0x2602);
        D_00723EC0[0] = rescache_lookup_current(0x2603);
        if (D_00723EB4[0] == 0 || D_00723EB8[0] == 0 || D_00723EBC[0] == 0 || D_00723EC0[0] == 0) {
            return;
        }
        draw_ui_sprites(D_006FEDEC, 1, -1);
        sprintf(text, D_0070DE08, fptodp(Player_GetVirusPercent()));
        len = strlen(text);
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
        /* match: the sprite's members are written through pointers set before the loop. */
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
        flSetRenderState(0x6C, 1);
    }
}

/* Runs one step of the file reader page: sets the list up (step 0), waits for its entries (1), moves the selection
   and scrolls after row 5 and opens the chosen file (2), and turns the pages of the open file (3).
   File 1 only. */
void update_file_reader_page(void) {
    u8 *row_ptr;
    s16 *scroll_ptr;
    u32 repeat;
    s16 *scroll_ptr2;
    ListView *list2;
    u8 *row_ptr2;
    ListView *list;
    s32 step;
    FileListMenu *menu = &D_00720BE0;

    if (close_menu_if_not_usable() != 1) {
        step = menu->step;
        if (step == 1 || step == 2) {
            if (menu->pressed & 0x400) {
                menu->turn = 1;
                return;
            }
            if (menu->pressed & 0x800) {
                menu->turn = 2;
                return;
            }
        }
        switch (step) {
        default:
            return;
        case 0:
            D_00720BA4[0] = 1;
            LIST->unk3074 = 0;
            LIST->unk3075 = 0;
            LIST->row = 0;
            LIST->count = (u8)count_found_files();
            LIST->scroll = 0;
            menu->step++;
            return;
        case 1:
            if (LIST->count != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
            }
            break;
        case 2:
            repeat = menu->repeat;
            if (repeat & 1) {
                list = LIST;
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
            if (repeat & 2) {
                list2 = LIST;
                row_ptr2 = &list2->row;
                if (list2->row != 5) {
                    if (list2->row != list2->count - 1) {
                        *row_ptr2 = list2->row + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scroll_ptr2 = &list2->scroll;
                    if (list2->scroll + 5 != list2->count - 1) {
                        *scroll_ptr2 = list2->scroll + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x20) {
                LIST->page = 0;
                menu->step++;
                open_found_file(LIST->row + LIST->scroll);
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case 3:
            if (menu->pressed & 0x8000) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x10) {
                menu->step--;
                request_bank_zero_sound_event_one();
                return;
            }
            if (menu->repeat & 8) {
                if (LIST->page != LIST->page_count - 1) {
                    LIST->page++;
                    play_bank_sound_default(0xA, 0);
                    return;
                }
            }
            if (menu->repeat & 4) {
                if (LIST->page != 0) {
                    LIST->page--;
                    play_bank_sound_default(0xA, 0);
                }
            }
            break;
        }
    }
}

/* Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of
   the list from the scroll position with the selection bars and the scroll arrows.
   File 1 only. */
void draw_special_item_list_page(void) {
    UiSprite s;
    UiSprite *q;
    s16 *py;
    s32 id;
    s32 count;
    s32 k;
    s32 i;
    s32 j;
    s16 *ys;

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    count = count_sprites(q) - 1;
    draw_ui_sprites(q, count, -1);
    q += count;
    s = *q;
    s.x = D_0023B20A;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_006FF060, count_sprites(D_006FF060), -1);
    if (D_00720BE0.step == 3) {
        id = LIST->row + LIST->scroll;
        if (disabled_feature_query_zero(0x5B) == 0) {
            id = D_0048BE02[id];
        }
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x8C, 0x8C);
        draw_text_at_cursor((char *)SpecialItem_CopyName(id));
        set_active_font_cursor_xy(0x8C, 0xB4);
        draw_text_at_cursor((char *)copy_special_item_description(id));
    } else {
        if (LIST->count == 0) {
            return;
        }
        set_font_square_size(0x14);
        ys = D_006FF160;
        k = 0;
        count = LIST->count;
        i = LIST->scroll;
        py = &s.y;
        for (; i < count; k++, i++) {
            if (k < 6 && i < count) {
                set_active_font_cursor_xy(0x90, *ys++);
                if (disabled_feature_query_zero(0x5B) != 0) {
                    draw_text_at_cursor((char *)SpecialItem_CopyName(i));
                } else {
                    draw_text_at_cursor((char *)SpecialItem_CopyName(((GameFlags *)&D_0048AC10)->files[i]));
                }
                if (k == LIST->row) {
                    for (j = 0; j < 3; j++) {
                        s = D_006FF1B0[j];
                        *py = D_006FF1E0[LIST->row];
                        draw_ui_sprites(&s, 1, -1);
                    }
                }
            }
        }
        if (LIST->scroll != 0) {
            draw_ui_sprites(D_006FF170, 1, -1);
        }
        if (k > 6) {
            draw_ui_sprites(D_006FF17C, 1, -1);
        }
    }
    draw_menu_border();
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}

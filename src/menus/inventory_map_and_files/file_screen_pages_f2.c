/* FILE 2 ONLY | menus > inventory map and files > file_screen_pages_f2.c */
/* The file pages (File 2): draw_file_reader_page, draw_special_item_list_page and the virus percentage. */
#include "common.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "object.h"
#include "uiscreen.h"
#include "options.h"
#include "enemy.h"
#include "actor_step.h"
#include "gamedecl.h"
#include "item_msg_bg.h"
#include "caterpillar_init_f1.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "capcom/lobby_a.h"


extern u8 D_00720BE0[];
extern u8 *D_0023BFB4;
s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);
void set_font_square_size(s32 n);
void set_active_font_packed_rgba(u32 rgba);
s32 fptodp(f32 v);
s32 strlen(void *s);

/* Draws the file reader page: the frame, then the open file's icon and text (page 3), or else up to six file titles
   taken from the scenario's document pack (the text bank D_0023BFB4) with the selection bars on the chosen row and
   the scroll arrows.
   File 2 only. */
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
    s.x = D_24A214;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_0073FE70, count_sprites(D_0073FE70), -1);
    if (D_00720BE0[0] == 3) {
        append_file_icon_sprite(gUiScreen->unk3108);
        enqueue_file_icon_packet();
        func_006C5F60();
        return;
    }
    if (D_0076A6B8[0] != 0) {
        p = (s32 *)D_0023BFB4;
        base = (u8 *)p;
        if (p != NULL) {
            set_font_square_size(0x14);
            count = p[0];
            ys = D_0073FF70;
            shown = 0;
            i = 0;
            py = &s.y;
            p++;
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
                                s = D_0073FFC0[j];
                                *py = D_0073FFF0[gUiScreen->row];
                                draw_ui_sprites(&s, 1, -1);
                            }
                        }
                    }
                    shown++;
                }
                p = (s32 *)(base + size);
            }
            if (gUiScreen->scroll != 0) {
                draw_ui_sprites(D_0073FF80, 1, -1);
            }
            if (shown < gUiScreen->entryCount && shown != 0) {
                draw_ui_sprites(D_0073FF8C, 1, -1);
            }
        }
    }
}


/* Draws the item message background (unless gMenuDrawRegistered is set), then the local player's virus percentage as
   sprite digits, unless the player's flag 0x1000 is set or one of the four textures is missing.
   File 2 only. */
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

    if (D_00491364[0] == 0 && !(gPlayers[gGamePlayerNo[0]].flags & 0x1000)) {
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
        draw_ui_sprites(D_0073FBFC, 1, -1);
        sprintf(text, D_00755258, fptodp(Player_GetVirusPercent()));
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
        for (; i < len; i++) {
            c = text[i];
            if (c == 0x2E) {
                d = 0xA;
                dot = 1;
            } else {
                d = c - 0x30;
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

/* Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of the
   list from the scroll position, with the selection bars and the scroll arrows. Unlike the reader page it takes the
   names and descriptions from the message table (copy_file_title_text, copy_file_description_text).
   File 2 only. */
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
    s.x = D_24A212;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_0073FE70, count_sprites(D_0073FE70), -1);
    if (D_00720BE0[0] == 3) {
        id = gUiScreen->row + gUiScreen->scroll;
        if (disabled_feature_query_zero(0x5B) == 0) {
            id = D_00491166[id];
        }
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x8C, 0x6C);
        draw_text_at_cursor((char *)copy_file_title_text(id));
        set_active_font_cursor_xy(0x8C, 0x94);
        draw_text_at_cursor((char *)copy_file_description_text(id));
    } else {
        if (gUiScreen->entryCount == 0) {
            return;
        }
        set_font_square_size(0x14);
        ys = D_0073FF70;
        k = 0;
        count = gUiScreen->entryCount;
        i = gUiScreen->scroll;
        py = &s.y;
        for (; i < count; k++, i++) {
            if (k < 6 && i < count) {
                set_active_font_cursor_xy(0x90, *ys++);
                if (disabled_feature_query_zero(0x5B) != 0) {
                    draw_text_at_cursor((char *)copy_file_title_text(i));
                } else {
                    /* match: the address is D_00491166[i]; by that name one instruction differs */
                    draw_text_at_cursor((char *)copy_file_title_text(*(u16 *)((u8 *)&D_0048AC10 + (i << 1) + 0x12F6)));
                }
                if (k == gUiScreen->row) {
                    for (j = 0; j < 3; j++) {
                        s = D_0073FFC0[j];
                        *py = D_0073FFF0[gUiScreen->row];
                        draw_ui_sprites(&s, 1, -1);
                    }
                }
            }
        }
        if (gUiScreen->scroll != 0) {
            draw_ui_sprites(D_0073FF80, 1, -1);
        }
        if (k > 6) {
            draw_ui_sprites(D_0073FF8C, 1, -1);
        }
    }
    draw_menu_border();
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}

// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > file_reader_page_f2.c */
/* File 2's file reader: a page of the open file. */

#include "common.h"
#include "inventory_screens_f2.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "files_background.h"
#include "item_msg_bg.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "menus_collection_decls.h"
#include "menus_collection_f2_decls.h"

extern u8 *D_0024B224;              /* the bank of the files' texts */
extern char D_00755248[];           /* how the title is written */
extern char D_00755250[];           /* and the page's number */
extern u32 D_00740AF0[];            /* the colours of <c0>, <c1>, ... */
extern UiSprite D_0073FF98[];       /* the arrow to the page before */
extern UiSprite D_0073FFA4[];       /* and to the next */

void decode_ff_xor_message_string();

/* Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the
   <c0> and <c1> colour tags, and the arrows for the neighbouring pages.
   File 2 only. */
void FileReader_DrawTextPageF2(void) {
    char line[256];
    char text[256];
    s32 chars;
    s32 start;
    s32 ty;
    u32 len;
    char *dst;
    u8 *base;
    char *src;
    s32 x;
    s32 pos;
    s32 *entry;
    s32 i;
    s32 end;
    s32 y;
    s32 n;
    s32 tx;

    base = D_0024B224;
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
        set_active_font_cursor_xy(0x8C, 0x7C);
        sprintf(line, D_00755248, gUiScreen->title);
        draw_text_at_cursor(line);
        set_font_square_size(0x14);
        x = 0x1D8;
        y = 0x60;
        sprintf(line, D_00755250, gUiScreen->page + 1, gUiScreen->pageCount);
        n = strlen(line) - 3;
        if (n > 0) {
            x -= n * (10);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
        memcpy(line, (u8 *)(start + (s32)base), len);   /* match: the offset is added first */
        line[len] = 0;
        set_font_square_size(0x14);
        tx = 0x8C;
        ty = 0x98;
        decode_ff_xor_message_string(line, text);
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
                ty += 0x14;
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
                    n = src[2] - '0';
                    set_active_font_packed_rgba(D_00740AF0[n]);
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
            draw_ui_sprites(D_0073FF98, 1, -1);
        }
        if (gUiScreen->page != gUiScreen->pageCount - 1) {
            draw_ui_sprites(D_0073FFA4, 1, -1);
        }
    }
}

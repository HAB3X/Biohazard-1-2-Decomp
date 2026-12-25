/* FILE 2 ONLY | menus > inventory map and files > file_screen_pages_f2.c */
/* File 2's file pages of the in-game menu: the file reader page (the documents found in the scenario), the file list
   page, and the virus percentage drawn with them. Places are screen pixels (640 by 448).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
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


extern u8 *D_0023BFB4;
s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);
void set_font_square_size(s32 n);
void set_active_font_packed_rgba(u32 rgba);
s32 fptodp(f32 v);
s32 strlen(void *s);

/* Draws the file reader page, every frame while it is up: the frame, then the open file's icon and text (page step 3),
   or else up to six file titles taken from the scenario's document pack, only the ones found (the game keeps a found
   mark for each), with the selection bars on the chosen row and the scroll arrows. The menu's page drawing calls it.
   Name: worked out from what it does.
   Games: File 2 only.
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
    /* The frame (its last piece moved across to a place the game keeps) and the page's pictures. */
    q = D_006FEAD0;
    i = count_sprites(q) - 1;
    draw_ui_sprites(q, i, -1);
    q += i;
    s = *q;
    s.x = D_24A214;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_0073FE70, count_sprites(D_0073FE70), -1);
    /* A file is open: its icon and text, and nothing else. */
    if (gMenu.step == 3) {
        append_file_icon_sprite(gUiScreen->unk3108);
        enqueue_file_icon_packet();
        FileReader_DrawTextPageF2();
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
            /* Each document found (all of them with the developer switch 0x5B on), from the scroll place, six at most.
               */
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
            /* The up arrow when scrolled down; the down arrow when more follow. */
            if (gUiScreen->scroll != 0) {
                draw_ui_sprites(D_0073FF80, 1, -1);
            }
            if (shown < gUiScreen->entryCount && shown != 0) {
                draw_ui_sprites(D_0073FF8C, 1, -1);
            }
        }
    }
}


/* Draws two things: the item screen's background (unless the menu's own drawing job is already set up), then the local
   player's virus percentage as digit pictures, right-aligned to end near 616 dots across, with the "%" picture after
   it. The percentage is left out while a menu setting (D_00491364, not named yet) is on or the player's status mark
   0x1000 (not named yet) is on, or when one of the four menu pictures (picture slots 0x2600 to 0x2603) is missing.
   Runs every frame while the item screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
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

    if (D_00491364[0] == 0 && !(gPlayers[gGamePlayerNo[0]].flags & 0x1000)) {
        flSetRenderState(RS_ZWRITE, 1);
        if (gMenuDrawRegistered[0] == 0) {
            queue_menu_background(1);
        }
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        /* The four menu textures; stop if one is missing. */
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
        /* Each digit 14 by 24 pixels at y 400; after the decimal point the digits are 10 by 16 at y 408. */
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
        flSetRenderState(RS_ZWRITE, 1);
    }
}

/* Draws the special item list page (the special items the player has found), every frame while it is up: the frame,
   then either the chosen item's name and description (page step 3) or up to six names of the list from the scroll
   place, with the selection bars and the scroll arrows. Unlike the file reader page (draw_file_reader_page, above) it
   takes the names and descriptions from the message table (copy_file_title_text, copy_file_description_text). The
   menu's page drawing calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
    /* An entry is open: its name at (140, 108) and its description under it. */
    if (gMenu.step == 3) {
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
        /* The list: six names from the scroll place, the bars on the chosen row. */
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
                    /* match: this place is D_00491166[i]; written by that name the code comes out different */
                    draw_text_at_cursor((char *)copy_file_title_text(gWorldState.files[i]));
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
    /* The border. */
    draw_menu_border();
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
}

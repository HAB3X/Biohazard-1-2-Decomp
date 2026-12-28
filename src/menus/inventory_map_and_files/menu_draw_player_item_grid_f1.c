/* FILE 1 ONLY | menus > inventory map and files > menu_draw_player_item_grid_f1.c */
/* A player's panel on File 1's item screen: the name and the pockets. */

#include "common.h"
#include "menu_ver.h"
#include "capcom/render_state.h"
#include "map_view.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "inventory_screens_f2.h"
#include "partner_ai.h"
#include "engine_sound_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_decls.h"
#include "shared_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "map_state.h"
#include "enemy_ai.h"
#include "game_player_decls.h"
#include "menus_collection_f1_decls.h"
#include "game_items_inventory_decls.h"
#include "enums/character.h"
#include "item_screen_icons_f1_decls.h"

extern u32 D_00723EB4[];            /* the icon texture */
extern u8 gItemSelecting[];

/* Draws a player's panel on the item screen, in panel slot `slot`: the player's name and its pockets, two to a row (a
   cell flagged 0x80 takes a whole row), marking the cursor's cells when the panel is the one shown. The local player
   in storage mode gets the room's storage instead (nine cells to a step for character 7).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Menu_DrawPlayerItemGrid(s32 player, s32 slot) {
    s32 rows2;
    s32 col;
    DrawObjFull *o;
    CursorMark *mark2;
    s32 row;
    s32 rows;
    s32 i;
    InvCell *c;
    CursorMark *mark;
    s32 on;
    u8 n;

    o = &gPlayers[player];
    c = gUiScreen->items[player];
    mark = &D_00723EC8;
    mark2 = &D_00723ED4;

    set_font_square_size(15);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    if (strlen((u8 *)gUiScreen->names[player]) != 0) {
        set_active_font_cursor_xy(D_0023B220[slot], 0x3A);
        draw_text_at_cursor((u8 *)gUiScreen->names[player]);
    }
    if (gItemSelecting[0] != 1 || player != gGamePlayerNo[0]) {
        n = gUiScreen->itemCursor[player];
        rows = n / 2;
        if (n % 2 != 0) {
            rows++;
        }
        flSetRenderState(4, D_00723EB4[0]);
        set_font_square_size(0x12);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80508080);
        if (player == gUiScreen->sel) {
            mark->on = 0;
            mark2->on = 0;
        }
        for (row = 0, i = 0; row < rows; row++) {
            for (col = 0;; col++, c++) {
                on = 0;
                if (player == gUiScreen->sel) {
                    if (player == gUiScreen->sel && i == gUiScreen->cursor) {
                        on = 1;
                        mark->on = on;
                        mark->player = player;
                        mark->cell = c;
                    }
                    if (((UiTail *)gUiScreen)->unk3038 == 2 && gUiScreen->slot == i) {
                        on = 1;
                        mark2->on = on;
                        mark2->player = player;
                        mark2->cell = c;
                    }
                }
                draw_item_icon_entry(col, D_006FF150[i % 2 + slot * 2], D_0023B210[i / 2], (u8 *)c, on,
                                     player == gUiScreen->sel);
                i++;
                if ((col == 0 && (c->present & 0x80)) || col == 1) {
                    break;
                }
            }
            c++;
        }
        draw_local_extra_storage_icon(o);
        return;
    }
    rows2 = (D_006FFC21[o->character * 2] - 1) / 2;
    flSetRenderState(4, D_00723EB4[0]);
    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80508080);
    c = gUiScreen->storage;
    c++;
    if (o->character != CHARACTER_CINDY) {
        for (row = 0, i = 0; row < rows2; row++) {
            for (col = 0;; col++, c++) {
                on = 0;
                if (i == gUiScreen->cursor) {
                    on = 1;
                    mark->on = on;
                    mark->player = player;
                    mark->cell = c;
                }
                draw_item_icon_entry(col, D_006FF150[i % 2 + slot * 2], D_0023B210[i / 2], (u8 *)c, on, 1);
                i++;
                if (col == 1) {
                    break;
                }
            }
            c++;
        }
    } else {
        for (row = 0, i = 0; row < rows2; row++) {
            for (col = 0;; col++) {
                on = 0;
                if (i == gUiScreen->cursor) {
                    on = 1;
                    mark->on = on;
                    mark->player = player;
                    mark->cell = c;
                }
                draw_item_icon_entry(col, D_006FF150[i % 2 + slot * 2], D_0023B210[i / 2], (u8 *)c, on, 1);
                c += 9;
                i++;
                if (col == 1) {
                    break;
                }
            }
        }
    }
}

/* FILE 1 ONLY | menus > inventory map and files > menu_border_f1.c */
/* File 1's menu border (four black rectangles around the screen) and the character name and help text of the item
   screen. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "actor_step.h"
#include "menus_inventory_map_and_files_decls.h"
#include "gamedecl.h"
#include "capcom/lobby_a.h"
#include "inventory_map_and_files_f1_decls.h"
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} ScreenRect;
u8 *get_default_character_name_unchecked(u8 id);
u8 *get_alternate_character_name(s32 id);
u8 *strcpy(u8 *d, u8 *s);
s32 strlen(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);

/* Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen.
   File 1 only. */
void draw_menu_border(void) {
    ScreenRect r;

    flSetRenderState(0x6C, 0);
    set_blend_mode(4, 5);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x10;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    r.x0 = 0;
    r.y0 = 0x1B0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x10;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    r.x0 = 0x270;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    flSetRenderState(0x6C, 1);
}

/* After an item was given or used on the confirm screens: shows the chosen player's character name followed by
   inventory help text 0x13 (or 0x16 when mode is set) as a centred message.
   File 1 only. */
void show_item_use_message(u8 *o, u8 mode) {
    u8 name[64];
    u16 sel = FIELD(o, u16, 0xBB4);
    s32 id;
    s32 x;
    s32 len;

    if (sel == 0) {
        strcpy(name, get_default_character_name_unchecked(o[0xB98]));
    } else {
        id = find_npc_model_name_index(sel - 1);
        if (id >= 0) {
            strcpy(name, get_alternate_character_name(id));
        } else {
            name[0] = 0;
        }
    }
    if (mode == 0) {
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x13));
    } else {
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x16));
    }
    len = strlen(D_00720890);
    x = (0x280 - len * 10) / 2;
    create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720890);
}

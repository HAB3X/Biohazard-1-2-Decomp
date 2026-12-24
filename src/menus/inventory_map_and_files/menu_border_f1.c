/* FILE 1 ONLY | menus > inventory map and files > menu_border_f1.c */
/* File 1's menu border (four black rectangles around the screen) and the character name and help text of the item
   screen.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "capcom/render_state.h"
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

/* draw_menu_border: draws the black frame round the in-game menu: four solid black bars 16 dots thick along the top,
   bottom, left and right of the 640 by 448 screen. Writing to the depth buffer is switched off while they are drawn
   and back on after.
   Games: File 1 only.
   Versions: Japanese. */
void draw_menu_border(void) {
    ScreenRect r;

    flSetRenderState(RS_ZWRITE, 0);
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
    flSetRenderState(RS_ZWRITE, 1);
}

/* show_item_use_message: after an item has been given to or used on someone, shows a line such as "<name> ..."
   centred near the bottom of the screen.

   In: o, the player's character; mode, 0 for one wording (the menu's help text 0x13) and anything else for the other
   (0x16). The name is the chosen character's: the character's own name when no other was picked (the value at 0xBB4
   is 0), else the picked partner's name. The line is centred, 10 dots a letter, at 380 down.

   Games: File 1 only.
   Versions: Japanese. */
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

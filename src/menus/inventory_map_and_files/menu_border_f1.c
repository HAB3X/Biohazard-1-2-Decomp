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
   bottom, left and right of the 640 by 448 screen (screen places in dots, written in hex below: 0x280 is 640,
   0x1C0 is 448, 0x1B0 is 432, 0x270 is 624, 0x10 is 16). The depth record (the graphics chip's note of how near each
   dot is, which decides what hides what) is not written while the bars are drawn, so they hide nothing drawn later.
   Name: worked out from what it does.
   Runs each frame a menu page is drawn (the item, file and options pages).
   Games: File 1 only.
   Versions: Japanese. */
void draw_menu_border(void) {
    ScreenRect r;

    /* Stop writing depth, and set how the bars mix with what is behind them (blend mode 4, 5). */
    flSetRenderState(RS_ZWRITE, 0);
    set_blend_mode(4, 5);
    /* The top bar: across the whole width, the top 16 dots. Colour 0xFF000000: solid black. */
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x10;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    /* The bottom bar: the last 16 dots (432 to 448). */
    r.x0 = 0;
    r.y0 = 0x1B0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    /* The left bar: the first 16 dots across, top to bottom. */
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x10;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    /* The right bar: the last 16 dots across (624 to 640). */
    r.x0 = 0x270;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    /* Depth writing back on. */
    flSetRenderState(RS_ZWRITE, 1);
}

#ifdef VERSION_F1_US
extern u8 gItemUseLineFormatUs[];
#endif

/* After an item has been given to or used on someone, shows a line with that character's name followed by one of two
   of the menu's help texts, centred near the bottom of the screen, for 3 seconds. The texts' words are not read yet.
   Runs when the player confirms on an item's give or use screen (run_item_confirm_screen_a and _b).

   In: o, the character; mode, 0 for help text number 19 (0x13), anything else for number 22 (0x16). The name: the
   character's own (by its character number) when it wears its own look (its look number is 0), else the name that
   goes with the other look (the look number minus 1). The line is centred, 10 dots a letter,
   at 380 dots down.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void show_item_use_message(u8 *o, u8 mode) {
    u8 name[64];
    u16 sel = FIELD(o, u16, 0xBB4);
    s32 id;
    s32 x;
    s32 len;

    /* The name: the character's own, or the one for its other look (empty when that look has no name). */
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
    /* Into the menu's line of text (D_00720890): a new line, then the name, then the text (pattern D_0070DC78). */
    if (mode == 0) {
#ifdef VERSION_F1_US
        /* The US text of this line starts with the words and ends with the name and a full stop. It has a format
           of its own, in front of the shared one. */
        sprintf(D_00720890, gItemUseLineFormatUs, get_inventory_action_help_text_unchecked(0x13), name);
#else
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x13));
#endif
    } else {
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x16));
    }
    /* Centre it on the 640-dot screen and show it at 380 down (0x17C), in 20-dot letters (0x14), for 90 frames (0x5A,
       3 seconds at 30 a second): create_text_message_unless_suppressed takes how long to show it, then the letter
       size. */
    len = strlen(D_00720890);
    x = (0x280 - len * 10) / 2;
    create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720890);
}

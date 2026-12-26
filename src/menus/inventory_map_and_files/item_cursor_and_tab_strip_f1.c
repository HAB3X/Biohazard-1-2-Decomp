/* FILE 1 ONLY | menus > inventory map and files > item_cursor_and_tab_strip_f1.c */
/* File 1: a part of the in-game item menu that is still a draft: the strip of three column backgrounds at the top
   (draw_screen_tab_strip). It sits under NON_MATCHING (C that does not yet rebuild the original bytes) with a note on
   what differs; the build uses the original machine code instead.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "files_background.h"
#include "item_msg_bg.h"
#include "caterpillar_init_f1.h"
#include "engine_starting_up_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "game_setup.h"
#include "inventory_map_and_files_f1_decls.h"

/* A sprite of the item message window's background (0x24 bytes). */
typedef struct {
    s16 x;                  /* 0x00 */
    s16 y;                  /* 0x02 */
    u8 pad4[0x1C];
    void **uvSlots;         /* 0x20 */
} BgSprite;

extern BgBlock *gFilesBackground;
extern u8 D_00723F9E;           /* the chosen column */
/* Draws the strip at the top of the item message window: the three columns' backgrounds, then the chosen column's
   highlight over it, all 28 pixels down, and moves the background's scrolling picture on. Runs every frame while the
   menu's background is queued for drawing (queue_menu_background).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
/* Not matching yet: 61 of its words differ, only in which of the processor's working places (registers) hold the
   values; the original copies the two picture templates 4 bytes at a time. Next step: copy them as nine 4-byte words
   in a loop.
   File 1 only. */
#ifdef NON_MATCHING
void draw_screen_tab_strip(void) {
    BgBlock *bg = gFilesBackground;
    BgSprite spr;
    s32 i;

    /* The three column backgrounds, each 7 pixels right of its column's x. */
    spr = *(BgSprite *)D_006FFAA4;
    for (i = 0; i < 3; i++) {
        spr.x = D_0023B208[i] + 7;
        spr.y = 0x1C;
        append_background_sprite((FileBgSprite *)&spr);
    }
    /* The chosen column's highlight (D_00723F9E is the chosen column), then the scrolling picture. */
    spr = *(BgSprite *)D_006FFAC8;
    spr.uvSlots = (void **)&bg->slots[0];
    spr.x = D_0023B208[D_00723F9E] + 7;
    spr.y = 0x1C;
    append_background_sprite((FileBgSprite *)&spr);
    write_background_scroll_uv((FilesBackground *)bg, (s64 *)bg->slots[bg->uvSlot]);
}
#endif
#undef MATS_SLOT

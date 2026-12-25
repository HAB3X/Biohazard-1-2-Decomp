/* BOTH GAMES | menus > inventory map and files > item_msg_step_background.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "item_msg_bg.h"
#include "map_state.h"
#include "menus_inventory_map_and_files_types.h"
#include "menus_inventory_map_and_files_decls.h"

/* The four layers cover the whole screen. set_files_background_draw_list
   fills in the second layer's UV slots when the background is loaded. */
FileBgSprite D_006FF860[4] = {
    { 0, 0, 640, 512, 0, 0, 512, 512, 0xFFFFFF00, 0x80FFFFFF, 0, 6, 0, 0, 1, 0, 1, 0, NULL },
    { 0, 0, 640, 512, 0, 0, 256, 256, 0xFFFFFF00, 0x20FFFFFF, 1, 0, 0, 0, 1, 1, 2, 1, NULL },
    { 0, 0, 640, 512, 0, 0, 512, 512, 0xFFFFFF00, 0x80FFFFFF, 0, 4, 0, 0, 1, 0, 1, 0, NULL },
    { 0, 0, 640, 512, 0, 0, 512, 512, 0xFFFFFF00, 0x10FFFFFF, 0, 5, 0, 0, 1, 0, 3, 0, NULL },
};

/* Drawn last when there is a packet to submit. */
FileBgSprite D_006FFB40 = {
    0, 0, 640, 512, 0, 0, 16, 16, 0xFFFFFF00, 0x80FFFFFF, 0, 12, 0, 0, 0, 0, 3, 0, NULL,
};

extern MapState gMapScreen;

/* The item message window's background (its picture scrolls by scroll, a 0x200 wide wrap). */

/* match: declared without a prototype, as the original callers see it (the arguments are passed as plain ints). */

extern FileBgTint *gFilesBackground;

extern u8 D_00723F9E[];

/* queue_menu_background: draws the moving backdrop behind the in-game menu.

   What the player sees: behind the item, file and map pages there is a dark, slowly drifting pattern in four
   see-through layers. On the item page a small spark also runs round the frame.
   When the game runs it: once a frame while the menu is open.
   How it works: the game does not draw straight to the screen. It writes a list of drawing commands (a "packet")
   and hands the list to the graphics hardware (through the channel called VIF1), which draws it a moment later.
   Because the hardware may still be reading last frame's list, there are two lists, used in turn ("sides").
   In: onlySpark, 1 to draw just the spark, anything else for the whole backdrop.
   Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void queue_menu_background(s32 onlySpark) {
    ItemMsgBgDraw *bg = (ItemMsgBgDraw *)gFilesBackground;  /* the backdrop's notes; NULL (nothing) if not loaded */
    s32 i;
    FileBgSprite *spr;
    u64 *uv;        /* the place in the list where the scrolling layer's picture position is written */
    s32 v0;
    s32 v1;
    u32 *p;

    if (bg != NULL) {
        /* The backdrop is drawn only when video memory is laid out for the menu (kind 1). Otherwise just note that
           the menu's page is not being drawn (gMapScreen.shown). */
        if (gOptionsVramKind[0] != 1) {
            gMapScreen.shown = 0;
        } else {
            /* While the menu's page is being drawn, a spark-only call draws nothing. */
            if (gMapScreen.shown != 0) {
                if (onlySpark == 1) {
                    return;
                }
            }
            if (onlySpark == 1) {
                /* Just the spark: func_006AAE20 (a draft not matched yet, files_and_map_f1.c) adds the frame's four
                   small pictures to the list, among them the one for the virus level and the spark. */
                func_006AAE20();
            } else {
                /* Drift: move the pattern 2 steps a frame, wrapping round at 2,048 (0x800). */
                bg->scroll -= 2;
                if (bg->scroll < 0) {
                    bg->scroll += 0x800;
                }
                /* Add the four layers to the list, then write the drift into the scrolling layer's picture
                   position (the second edge 6,144 steps, 0x1800, on from the first). When D_00281DB4 is 0 the
                   drift is halved: 0 is the screen mode that draws half the lines (as files_and_map_2.c notes). */
                for (i = 0, spr = D_006FF860; i < 4; i++, spr++) {
                    append_background_sprite(spr);
                }
                uv = bg->uv[bg->side];
                if (uv != NULL) {
                    v0 = bg->scroll;
                    v1 = v0 + 0x1800;
                    if (D_00281DB4[0] == 0) {
                        v0 >>= 1;
                        v1 >>= 1;
                    }
                    uv[0] = (s64)v0 << 16;
                    uv[2] = ((s64)v1 << 16) | 0x1800;
                }
                /* On the item pages (menu page 1; D_00723F9E is gMenu.page under its older name): the first page
                   also gets its own extras (func_006AA210, not named yet) and the frame's small pictures, and every
                   page gets the row of tabs along the top. */
                if (gOpenMenuPage[0] == 1) {
                    switch (D_00723F9E[0]) {
                    case 0:
                        func_006AA210(onlySpark);
                        func_006AAE20();
                        break;
                    case 1:
                    case 2:
                        break;
                    }
                    draw_screen_tab_strip();
                    advance_background_scroll((ItemMsgBg *)bg);
                }
            }
            /* If anything was added to the list: add one last small sprite, write the list's end mark
               (0xF0000000) and hand the list to the graphics hardware. */
            if (bg->count != 0) {
                append_background_sprite(&D_006FFB40);
                p = bg->cur;
                p[0] = 0xF0000000;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
                flPS2DmaAddQueue(bg->tag[bg->side] & 0x0FFFFFFF, (DmaQueue *)flPs2VIF1Control);
            }
        }
        /* Swap to the other list for next frame and start it empty. */
        bg->side ^= 1;
        bg->cur = bg->buf[bg->side];
        bg->count = 0;
    }
}

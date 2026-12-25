/* FILE 1 ONLY | menus > inventory map and files > item_cursor_and_tab_strip_f1.c */
/* File 1: two parts of the in-game item menu that are still drafts: where the item cursor sits on screen
   (place_inventory_cursor) and the strip of three column backgrounds at the top (draw_screen_tab_strip). Each sits
   under NON_MATCHING (C that does not yet rebuild the original bytes) with a note on what differs; the build uses the
   original machine code instead.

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

/* One row of the in-game item menu's lists (0x98 bytes); bit 7 of its first byte makes it a double-width entry. */
typedef struct {
    u8 flags;
    u8 pad1[0x97];
} ItemMenuRow;

/* The item menu's state as the cursor placement reads it: twelve rows for each of four players, then two more rows. */
typedef struct {
    u8 pad0[0x20];
    ItemMenuRow rows[51];   /* 0x20 */
    u8 pad1E68[0x3109 - 0x1E68];
    u8 itemCursor[4];       /* 0x3109: per player, the item cursor */
} ItemMenu;

#define LIST_X(n) ((s16)(D_006FFC80[n][0] - 2))
#define LIST_Y(n) ((s16)(D_006FFC80[n][1] + 0x30))
#define ROW_STEP 0x34
/* Works out where the item menu's cursor sits on screen, in pixels, for entry `entry` of player `player`'s list, and
   stores it with the entry's double-width mark (an item that takes a whole row) in one of the menu's two cursor
   records (`second` picks which).
   `which` picks the list: 0 the player's own items, 1 and 2 the two extra rows. Each entry is 0x34 (52) pixels on
   from the one before, two to a row; a double-width entry takes a whole row. The player's list sits lower the more
   other players in the same room come before them. Runs while the item menu is open, each time the cursor moves.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
/* Not matching yet: 221 of its words differ, only in which of the processor's working places (registers) hold the
   values. The three list cases repeat the same counting loop, which the original writes out each time, cutting its
   numbers to 16 bits each time. Next step: write the loops out and keep x and y as 16-bit locals.
   File 1 only. */
#ifdef NON_MATCHING
void place_inventory_cursor(u8 entry, u8 *outEntry, s32 player, s32 which, s32 second) {
    ItemMenu *menu;
    ItemMenuRow *row;
    s16 before = 0;
    s16 x;
    s16 y;
    s32 firstX;
    s32 count;
    s32 col;
    s32 i;
    u32 p;

    /* Count the other players in this room that come before `player`: each one moves the list down a place. */
    if (player != gGame.playerNo) {
        for (p = 0; p < gCharacterCount; p++) {
            if (p == gGame.playerNo) {
                continue;
            }
            if (test_any_room_owner_by_session_mode(p) == 1 && gOptionsScenario[1] == gPlayers[p].room) {
                before++;
            }
            if (p == player) {
                break;
            }
        }
    }

    menu = (ItemMenu *)gUiScreen;
    count = (u8)entry;
    /* The player's own list: entries 4 and on sit by the item cursor; the first four are counted out row by row. */
    if (which == 0) {
        row = &menu->rows[player * 12];
        x = LIST_X(before);
        y = LIST_Y(before);
        firstX = x;
        if (count >= 4) {
            row = &menu->rows[player * 12];
            x = LIST_X(0) + ROW_STEP;
            y = LIST_Y(0) + (s16)((menu->itemCursor[player] >> 1) * ROW_STEP + 4);
        } else {
            col = 0;
            for (i = 0; i < count; i++) {
                if (row->flags & 0x80) {
                    x = firstX;
                    y += ROW_STEP;
                    col += 2;
                } else {
                    if ((col & 1) == 0) {
                        x += ROW_STEP;
                    } else {
                        x = firstX;
                        y += ROW_STEP;
                    }
                    col++;
                }
                row++;
            }
        }
    } else if (which == 1) {
        /* Extra row 1 (row 49): beside the item cursor. */
        row = &menu->rows[49];
        x = LIST_X(0) + ROW_STEP;
        y = LIST_Y(0) + (s16)((menu->itemCursor[player] >> 1) * ROW_STEP + 4);
    } else {
        /* Extra row 2 (row 50): counted out from the first list's corner, as above. */
        row = &menu->rows[50];
        x = LIST_X(0);
        y = LIST_Y(0);
        firstX = x;
        col = 0;
        for (i = 0; i < count; i++) {
            if (row->flags & 0x80) {
                x = firstX;
                y += ROW_STEP;
                col += 2;
            } else {
                if ((col & 1) == 0) {
                    x += ROW_STEP;
                } else {
                    x = firstX;
                    y += ROW_STEP;
                }
                col++;
            }
            row++;
        }
    }

    /* Store the entry, its double-width mark and the place in the first or second cursor record; the second also
       marks itself in use (its byte 35, not named yet). */
    if (second == 0) {
        D_00720B80[0xC] = entry;
        D_00720B80[0xD] = (row->flags & 0x80) ? 1 : 0;
        *(s16 *)&D_00720B80[0xE] = x;
        *(s16 *)&D_00720B80[0x10] = y;
    } else {
        D_00720B80[0x12] = entry;
        D_00720B80[0x13] = (row->flags & 0x80) ? 1 : 0;
        *(s16 *)&D_00720B80[0x14] = x;
        *(s16 *)&D_00720B80[0x16] = y;
        D_00720B80[0x23] = 1;
    }
    *outEntry = entry;
}
#endif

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

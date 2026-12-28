/* FILE 2 ONLY | menus > inventory map and files > obtained_item_notice_f2.c */
/* The "obtained item" notice (File 2): show_local_player_obtained_item_text, and get_open_file_page which a script
   condition reads.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "item_msg_bg.h"
#include "engine_not_sorted_yet_decls.h"
#include "capcom/lobby_a.h"
#include "inventory_map_and_files_f2_decls.h"

extern u8 D_00723F9E[];

extern u8 D_00720BE5[];
extern u8 D_00720790[];
u8 *get_item_name_text(s32 item);
u8 *get_inventory_action_help_text_unchecked(s32 id);
u8 *strcpy(u8 *dst, u8 *src);
void split_text_at_tag(u8 *label, u8 *fit, u8 *fmt);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);

/* get_open_file_page: says which file (document) the player is reading in the in-game menu, and which page of it. A
   level's script asks this, so that reading a certain page can set something off. Out: the file's number times
   65,536 plus the page number, while a file is open on the files page; otherwise -1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_open_file_page(void) {
    s32 r = -1;

    /* The menu's screen exists and a menu page is open (func_006AC490, files_and_map.c). */
    if (gUiScreen != NULL && func_006AC490() != 0) {
        /* Page 1 (the files and map page), its part 2 (D_00723F9E: the files), at its reading step (3). */
        if (gOpenMenuPage[0] == 1) {
            if (D_00723F9E[0] == 2 && gMenu.step == 3) {
                /* The file open (unk3077, not named yet) in the top half, the page in the bottom. */
                r = (gUiScreen->unk3077 << 16) | gUiScreen->page;
            }
        }
    }
    return r;
}

/* Puts the line "Obtained <item>" on screen for 3 seconds when this console's player gets an item. Runs when a player
   takes or swaps an item from the room (Item_PickUpFromRoom, Item_SwapRoomItemAndLog). In: item, the item; slot,
   which player got it. Nothing is shown for another player's item, or while the item screen is in its mode 16 (the
   mode is_item_page_ready, files_and_map_2.c, waits for; what the player sees then is not known yet). The line is built
   from the menu's "obtained" text (help text number 27, 0x1B) and the item's name, centred (10 dots a letter on the
   640-dot screen) at 380 dots down.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void show_local_player_obtained_item_text(s32 item, u8 slot) {
    u8 labelBuf[64];
    u8 fitBuf[64];
    u8 *name;
    s32 x;
    s32 len;

    if (slot == gGamePlayerNo[0] && D_00720BE5[0] != 0x10) {
        /* Empty the menu's line of text (D_00720790, 256 bytes), and get the item's name and the "obtained" text. */
        D_00720790[0] = 0;
        name = get_item_name_text(item);
        strcpy(labelBuf, get_inventory_action_help_text_unchecked(0x1B));
        /* The text has a mark, <I>, where the item's name goes: split it there and put the name between the two
           halves (the pattern "%s%s%s" joins three texts). */
        split_text_at_tag(labelBuf, fitBuf, D_00755088);
        sprintf(D_00720790, D_00755090, labelBuf, name, fitBuf);
        /* Centre it, and show it at 380 down (0x17C), in 20-dot letters (0x14), for 90 frames (0x5A, 3 seconds at 30
           a second): create_text_message_unless_suppressed takes how long to show it, then the letter size. */
        len = count_text_cells_by_encoding(D_00720790);
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}

u8 D_00755088[4] = "<I>";   /* stands for the item's picture */

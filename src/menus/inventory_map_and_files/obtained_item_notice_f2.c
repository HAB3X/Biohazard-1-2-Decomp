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
   65,536 plus the page number, while a file is open on the files page (menu page 1, sub-page 2, at its reading step
   3); otherwise -1.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_open_file_page(void) {
    s32 r = -1;

    if (gUiScreen != NULL && func_006AC490() != 0) {
        if (gOpenMenuPage[0] == 1) {
            if (D_00723F9E[0] == 2 && gMenu.step == 3) {
                r = (gUiScreen->unk3077 << 16) | gUiScreen->page;
            }
        }
    }
    return r;
}

/* show_local_player_obtained_item_text: puts the line "Obtained <item>" on screen when this console's player gets an
   item. In: item, the item; slot, which player got it. Nothing is shown for another player's item, or when
   D_00720BE5 is 0x10. The line is built from the menu's "obtained" text (help text 0x1B) and the item's name,
   centred (10 dots a letter on the 640-dot screen) at 380 down.
   Games: File 2 only.
   Versions: Japanese. */
void show_local_player_obtained_item_text(s32 item, u8 slot) {
    u8 labelBuf[64];
    u8 fitBuf[64];
    u8 *name;
    s32 x;
    s32 len;

    if (slot == gGamePlayerNo[0] && D_00720BE5[0] != 0x10) {
        D_00720790[0] = 0;
        name = get_item_name_text(item);
        strcpy(labelBuf, get_inventory_action_help_text_unchecked(0x1B));
        split_text_at_tag(labelBuf, fitBuf, D_00755088);
        sprintf(D_00720790, D_00755090, labelBuf, name, fitBuf);
        len = count_text_cells_by_encoding(D_00720790);
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}

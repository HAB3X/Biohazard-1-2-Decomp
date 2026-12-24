/* BOTH GAMES | menus > inventory map and files > file_list_page.c */
/* GAME.BIN: the file list page's update step. */

#include "common.h"
#include "world_state.h"
#include "uiscreen.h"
#include "object.h"
#include "gamedecl.h"
#include "inventory_screens_f2.h"
#include "engine_sound_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "menus_inventory_map_and_files_types.h"

/* The list the page scrolls through, reached through gUiScreen. */
typedef struct {
    u8 pad0[0x3074];
    s8 unk3074;
    s8 unk3075;
    u8 row;             /* 0x3076: the selected row of the visible window (0 to 5) */
    u8 pad3077[3];
    s16 count;          /* 0x307A: the number of entries */
    s16 scroll;         /* 0x307C: the first entry of the visible window */
    u8 pad307E;
    s8 unk307F;
} FileListView;

extern FileListMenu gMenu;


/* Runs one step of the file list page: sets the list up (step 0), waits for its entries (1), moves the selection
   and scrolls after row 5 (2), and goes back or on with the other buttons (3).
   Both games. */
void update_special_item_list_page(void) {
    u8 *rowUp;
    s16 *scrollUp;
    u32 repeat;
    s16 *scrollDown;
    FileListView *listDown;
    u8 *rowDown;
    FileListView *listUp;
    s32 step;
    FileListMenu *menu = &gMenu;

    if (close_menu_if_not_usable() != 1) {
        step = menu->step;
        if (step == 1 || step == 2) {
            if (menu->pressed & 0x400) {
                menu->turn = 1;
                return;
            }
            if (menu->pressed & 0x800) {
                menu->turn = 2;
                return;
            }
        }
        switch (step) {
        default:
            return;
        case 0:
            D_00720BA4[0] = 1;
            ((FileListView *)gUiScreen)->unk3074 = 0;
            ((FileListView *)gUiScreen)->unk3075 = 0;
            ((FileListView *)gUiScreen)->row = 0;
            if (disabled_feature_query_zero(0x5B) != 0) {
                ((FileListView *)gUiScreen)->count = 0x104;
            } else {
                ((FileListView *)gUiScreen)->count = gWorldState.fileCount;
            }
            ((FileListView *)gUiScreen)->scroll = 0;
            menu->step++;
            return;
        case 1:
            if (((FileListView *)gUiScreen)->count != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
            }
            break;
        case 2:
            if (disabled_feature_query_zero(0x5B) != 0) {
                ((FileListView *)gUiScreen)->count = 0x104;
            } else {
                ((FileListView *)gUiScreen)->count = gWorldState.fileCount;
            }
            repeat = menu->repeat;
            /* match: the row and the scroll are written through pointers of their own; list->row-- keeps the list's
               address. */
            if (repeat & 1) {
                listUp = (FileListView *)gUiScreen;
                rowUp = &listUp->row;
                if (listUp->row != 0) {
                    *rowUp = listUp->row - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                scrollUp = &listUp->scroll;
                if (listUp->scroll != 0) {
                    *scrollUp = listUp->scroll - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
            }
            if (repeat & 2) {
                listDown = (FileListView *)gUiScreen;
                rowDown = &listDown->row;
                if (listDown->row != 5) {
                    if (listDown->row != listDown->count - 1) {
                        *rowDown = listDown->row + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scrollDown = &listDown->scroll;
                    if (listDown->scroll + 5 != listDown->count - 1) {
                        *scrollDown = listDown->scroll + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x20) {
                ((FileListView *)gUiScreen)->unk307F = 0;
                menu->step++;
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case 3:
            if (menu->pressed & 0x8000) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x10) {
                menu->step--;
                request_bank_zero_sound_event_one();
            }
            break;
        }
    }
}

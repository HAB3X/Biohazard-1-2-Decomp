/* BOTH GAMES | menus > inventory map and files > special_item_list_page.c */
/* The special item list: the second of the in-game menu's three pages, which lists the special items ("SP items", the
   collectables hidden in each scenario) the players have found so far. This file moves the highlight and scrolls the
   list; draw_special_item_list_page draws it. The file reader page (file_reader_page_f1.c, and item_screen_f2.c in
   File 2) works the same way over the documents found, and can also turn the pages of an open document.
   It is part of GAME.BIN, the program with the gameplay.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ctrl_bits.h"
#include "world_state.h"
#include "uiscreen.h"
#include "object.h"
#include "gamedecl.h"
#include "inventory_screens_f2.h"
#include "engine_sound_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "menus_inventory_map_and_files_types.h"

/* update_special_item_list_page: the special item list, one frame at a time.

   What the player sees. The menu page with the list of special items found. Six rows fit on screen. Up and down move
   the highlight; at the top or bottom row the list scrolls instead. Confirm shows the highlighted item by itself;
   cancel goes back to the list. The two page buttons go to the menu's other pages.

   When the game runs it. Once every frame while this page of the menu is open (gameplay_ui_update_dispatch calls
   it).

   The steps (MenuListStep, kept in gMenu.step):
     0 SET_UP   put the highlight on the first row of an unscrolled list    -> 1
     1 WAIT     nothing to show until one item is found; cancel closes      -> 2
     2 BROWSE   move the highlight, scroll, change page, choose or close    -> 3
     3 SHOWN    the chosen item is on screen; cancel goes back              -> 2

   The list's numbers are in gUiScreen (the item lists' part of the menu's memory): row is the highlighted row on
   screen (0 to 5), scroll is how many items are above the first row shown, entryCount is how many items there are.

   Nothing comes out: the function changes the menu's memory and plays the menu sounds.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. The code is the same in both games. */
void update_special_item_list_page(void) {
    u8 *rowUp;
    s16 *scrollUp;
    u32 repeat;
    s16 *scrollDown;
    UiScreen *listDown;
    u8 *rowDown;
    UiScreen *listUp;
    s32 step;
    Menu *menu = &gMenu;

    /* The menu shuts by itself when the character whose items are shown can no longer use it (its state or its
       animation no longer allows the menu). Then there is nothing to do. */
    if (close_menu_if_not_usable() != 1) {
        step = menu->step;
        /* While waiting or browsing, the two page buttons ask for the menu's next or previous page. The menu changes
           page after this function returns (cycle_ui_subpage). */
        if (step == MENULIST_STEP_WAIT || step == MENULIST_STEP_BROWSE) {
            if (menu->pressed & CTRL_MENU_NEXT_PAGE) {
                menu->changePage = MENU_PAGE_NEXT;
                return;
            }
            if (menu->pressed & CTRL_MENU_PREV_PAGE) {
                menu->changePage = MENU_PAGE_PREVIOUS;
                return;
            }
        }
        switch (step) {
        default:
            return;
        case MENULIST_STEP_SET_UP:
            /* Step 0: start with the highlight on the first row and the list not scrolled. D_00720BA4 is a mark all
               three list pages set here; what reads it is not known yet. Two more of the screen's values (unk3074,
               unk3075, not named yet) go back to 0. */
            D_00720BA4[0] = 1;
            gUiScreen->unk3074 = 0;
            gUiScreen->unk3075 = 0;
            gUiScreen->row = 0;
            /* How many items to list. The developers' switch number 91 (0x5B) is always off in the finished game
               (disabled_feature_query_zero answers 0 for every switch), so the list holds the items found
               (gWorldState.fileCount, which counts special items in spite of its name). With the switch on, the
               developers saw all 260 special items. */
            if (disabled_feature_query_zero(0x5B) != 0) {
                gUiScreen->entryCount = SPECIAL_ITEM_TOTAL;
            } else {
                gUiScreen->entryCount = gWorldState.fileCount;
            }
            gUiScreen->scroll = 0;
            menu->step++;
            return;
        case MENULIST_STEP_WAIT:
            /* Step 1: an empty list cannot be browsed. As soon as there is an item, go on to browsing. */
            if (gUiScreen->entryCount != 0) {
                menu->step++;
                break;
            }
            /* Until then the close button and cancel both shut the menu. */
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
            }
            break;
        case MENULIST_STEP_BROWSE:
            /* Step 2: the player is looking through the list. Count the items again first: the number can change
               while the menu is open. */
            if (disabled_feature_query_zero(0x5B) != 0) {
                gUiScreen->entryCount = SPECIAL_ITEM_TOTAL;
            } else {
                gUiScreen->entryCount = gWorldState.fileCount;
            }
            /* repeat holds the directions pressed this frame, and again every so often while one is held down, so
               that holding up or down keeps the highlight moving. */
            repeat = menu->repeat;
            /* The row and the scroll are written through second names of their own (rowUp, scrollUp...).
               match: without them, and the list's own type, the compiler keeps the values in other working places
               of the processor than the game does. */
            if (repeat & CTRL_MENU_UP) {
                /* Up: move the highlight up a row; on the top row, scroll the list up by one instead. Each plays
                   the cursor sound. On the top row with the list already at its top, nothing happens. */
                listUp = (UiScreen *)gUiScreen;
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
            if (repeat & CTRL_MENU_DOWN) {
                /* Down: the same the other way. Above the bottom row the highlight moves down, unless it is already
                   on the last item. On the bottom row the list scrolls down, unless its last item is showing. */
                listDown = (UiScreen *)gUiScreen;
                rowDown = &listDown->row;
                if (listDown->row != MENULIST_LAST_ROW) {
                    if (listDown->row != listDown->entryCount - 1) {
                        *rowDown = listDown->row + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scrollDown = &listDown->scroll;
                    if (listDown->scroll + MENULIST_LAST_ROW != listDown->entryCount - 1) {
                        *scrollDown = listDown->scroll + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            /* The close button or cancel shuts the menu. */
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
                return;
            }
            /* Confirm shows the highlighted item by itself (step 3), from its first page, with the confirm sound. */
            if (menu->pressed & CTRL_CONFIRM) {
                gUiScreen->page = 0;
                menu->step++;
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case MENULIST_STEP_SHOWN:
            /* Step 3: the chosen item is on screen. The close button shuts the menu; cancel goes back to the list
               (step 2) with the "back" sound. */
            if (menu->pressed & CTRL_MENU_CLOSE) {
                close_status_menu();
                return;
            }
            if (menu->pressed & CTRL_MENU_CANCEL) {
                menu->step--;
                request_bank_zero_sound_event_one();
            }
            break;
        }
    }
}

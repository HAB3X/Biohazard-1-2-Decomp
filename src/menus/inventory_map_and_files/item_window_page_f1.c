// cc: mwcps2-3.0b52-030722 -O3 -str readonly -sdatathreshold 0
/* FILE 1 ONLY | menus > inventory map and files > item_window_page_f1.c */
/* The item window's per-frame page callback for File 1, built with -sdatathreshold 0 so its resource pointers are
   addressed without gp.
   Games: File 1 only.
   Versions: Japanese. */

#include "ui_page_cb.h"

/* Draws the in-game menu, once a frame while it is open (register_menu_draw adds it to the frame's list of drawing
   jobs; unregister_menu_draw takes it off).

   What the player sees: the page of the in-game menu that is open: the items and files (page 1), the map (2), the
   options (4) or page 5, drawn from a table of pictures and boxes by func_006B92B0 (which screen that is in the game
   is not known yet). Every page but page 5 has the menu's backdrop drawn under it first. With no page open, it
   draws the virus percentage when the game's event-scene mark is 0 and the game's first state byte is 2 (what these
   two notes are is not known yet). The pages are drawn from four pictures (numbers 0x2600 to 0x2603 in the picture
   store). They are looked up every frame and kept in the menu's four picture places (gMenu.tex); until all four are
   loaded, nothing but the backdrop is drawn.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. File 2's copy is in item_window_page_f2.c. */
void draw_menu_page(void) {
    if (gOpenMenuPage != 5) {
        draw_menu_backdrop();
    }
    D_00723EB4 = rescache_lookup_current(0x2600);
    D_00723EB8 = rescache_lookup_current(0x2601);
    D_00723EBC = rescache_lookup_current(0x2602);
    D_00723EC0 = rescache_lookup_current(0x2603);
    if (D_00723EB4 == 0 || D_00723EB8 == 0 || D_00723EBC == 0 || D_00723EC0 == 0) {
        return;
    }
    switch (gOpenMenuPage) {
    case 1:
        draw_item_file_pages();
        break;
    case 2:
        Map_DrawScreen();
        break;
    case 4:
        draw_options_screen();
        break;
    case 5:
        func_006B92B0();
        break;
    default:
        if (D_0048BF88[0] == 0 && gGame[0] == 2) {
            Inventory_DrawVirusPercent();
        }
        break;
    }
}

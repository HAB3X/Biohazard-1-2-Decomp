// cc: mwcps2-3.0b52-030722 -O3 -str readonly -sdatathreshold 0
/* FILE 2 ONLY | menus > inventory map and files > item_window_page_f2.c */
/* The item window's page callback, in its own file: it addresses its bytes without gp.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "collection_f2.h"
#include "ui_page_cb.h"



/* Draws the in-game menu, once a frame while it is open (register_menu_draw adds it to the frame's list of drawing
   jobs; unregister_menu_draw takes it off).

   What the player sees: the page of the in-game menu that is open: the items and files (page 1), the map (2), the
   options (4) or page 5, drawn from a table of pictures and boxes by draw_menu_page_five (which screen that is in the
   game is not known yet). Every page but page 5 has the menu's backdrop drawn under it first. With no page open, it
   draws the virus percentage when the game's event-scene mark is 0 and File 2's copy of the game's first state byte is
   2 (what these two notes are is not known yet). The pages are drawn from four pictures (numbers 0x2600 to 0x2603 in
   the picture store). They are looked up every frame and kept in the menu's four picture places (gMenu.tex); until
   all four are loaded, nothing but the backdrop is drawn. File 1's copy is in item_window_page_f1.c.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
        draw_menu_page_five();
        break;
    default:
        if (D_0048BF88[0] == 0 && *(s8 *)0x4912A0 == 2) {
            Inventory_DrawVirusPercent();
        }
        break;
    }
}

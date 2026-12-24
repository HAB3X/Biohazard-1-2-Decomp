// cc: mwcps2-3.0b52-030722 -O3 -str readonly -sdatathreshold 0
/* FILE 2 ONLY | menus > inventory map and files > item_window_page_f2.c */
/* The item window's page callback, in its own file: it addresses its bytes without gp.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "collection_f2.h"
#include "ui_page_cb.h"



/* draw_menu_page: draws the in-game menu, once a frame while it is open.

   What the player sees: the menu's backdrop, then the page that is open: the items and files, the map, the options,
   or "page 5" (draw_menu_page_five). With no page open it draws the virus meter, when that is switched on. The menu
   is drawn from four pictures (numbers 0x2600 to 0x2603). They are looked up every frame and kept in D_00723EB4 to
   D_00723EC0 (gMenu.tex under older names); until all four are loaded, only the backdrop is drawn.

   Games: File 2 only.
   Versions: Japanese. File 1's copy is in item_window_page_f1.c. */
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

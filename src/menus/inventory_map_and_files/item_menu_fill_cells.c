// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_menu_fill_cells.c */
/* What goes into the cells of the item menu.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "world_state.h"
#include "item_menu_fill_cells.h"
#include "enums/character.h"

#define POCKET_COUNT 4
#define STORAGE_COUNT 32

/* Shows an item in a cell of the item menu; item 0 empties the cell.
   Games: Both games.
   Versions: Japanese. */
static inline void set_cell(InvCell *cell, u8 item) {
    if (item != 0) {
        fill_item_cell_text(&gRoomItems[item], cell);
    } else {
        memset(cell, 0, sizeof(InvCell));
    }
}

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
/* Fills a player's cells of the item menu and our own storage cells, as the copy below does; the US and PAL discs of
   File 1 read the hidden mark once, and leave after the extra pockets.
   Games: File 1 only.
   Versions: The US and PAL releases only. */
void ItemMenu_FillCells(s32 who) {
    /* match: these discs need this order of the locals */
    DrawObjFull *p;
    s32 i;
    InvCell *cell;
    u8 *items;
    u8 hidden;
#ifdef VERSION_F1_PAL
    u8 *more;
#endif

    p = &gPlayers[who];
    cell = gUiScreen->items[who];
    hidden = gPlayerItemsHidden[who];
    if (hidden == 1) {
        items = gWorldState.bankIds[who];
    } else {
        items = p->items;
    }
    if (who != gGamePlayerNo[0] && p->character == CHARACTER_YOKO && hidden != 1) {
        for (i = 0; i < POCKET_COUNT; i++) {
            set_cell(cell, *items);
            items++;
            cell++;
        }
#ifdef VERSION_F1_PAL
        /* SLES_515.89 walks the extra pockets with a pointer of its own. */
        more = &p->extraItems[1];
        for (; i < gUiScreen->itemCount[who]; i++) {
            set_cell(cell, *more);
            more++;
            cell++;
        }
#else
        items = &p->extraItems[1];
        for (; i < gUiScreen->itemCount[who]; i++) {
            set_cell(cell, *items);
            items++;
            cell++;
        }
#endif
        return;
    }
    for (i = 0; i < gUiScreen->itemCount[who]; i++) {
        set_cell(cell, *items);
        items++;
        cell++;
    }
    if (who == gGamePlayerNo[0]) {
        cell = gUiScreen->storage;
        items = p->extraItems;
        for (i = 0; i < STORAGE_COUNT; i++) {
            set_cell(cell, *items);
            items++;
            cell++;
        }
    }
}
#else
/* Fills a player's cells of the item menu with what the player carries, and our own storage cells with what is in them.
   Another player who is Yoko has the items of her bag after the four pockets. A player whose items are hidden
   (gPlayerItemsHidden) gets the list that the world state keeps instead.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's USA and PAL releases. */
void ItemMenu_FillCells(s32 who) {
    DrawObjFull *p = &gPlayers[who];
    u8 *items;
    InvCell *cell;
    s32 i;
    InvCell *storageCell;
    u8 *storage;

    cell = gUiScreen->items[who];
    if (gPlayerItemsHidden[who] == 1) {
        items = gWorldState.bankIds[who];
    } else {
        items = p->items;
    }
    if (who != gGamePlayerNo[0] && p->character == CHARACTER_YOKO && gPlayerItemsHidden[who] != 1) {
        for (i = 0; i < POCKET_COUNT; i++) {
            set_cell(cell, *items);
            items++;
            cell++;
        }
        items = &p->extraItems[1];
        for (; i < gUiScreen->itemCount[who]; i++) {
            set_cell(cell, *items);
            items++;
            cell++;
        }
    } else {
        for (i = 0; i < gUiScreen->itemCount[who]; i++) {
            set_cell(cell, *items);
            items++;
            cell++;
        }
        if (who == gGamePlayerNo[0]) {
            storageCell = gUiScreen->storage;
            storage = p->extraItems;
            for (i = 0; i < STORAGE_COUNT; i++) {
                set_cell(storageCell, *storage);
                storage++;
                storageCell++;
            }
        }
    }
}
#endif

// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > place_inventory_cursor.c */
/* Where the item cursor sits on the item screen.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "place_inventory_cursor.h"

/* From one cell to the next, across and down, in dots. */
#define CELL_STEP 52

/* From the top of a list to its first cell. */
#define LIST_HEAD 48

#define POCKET_COUNT 4

/* Which list the cursor is in. */
#define LIST_POCKETS 0
#define LIST_OWN_ITEM 1

/* Counts the players before a player in this room: the place of its list on the screen (0 for this machine's own).

   Games: Both games.
   Versions: Japanese. */
static inline s32 row_of(s32 player) {
    u32 i;
    s32 n;

    if (player == gGame.playerNo) {
        return 0;
    }
    n = 0;
    for (i = 0; i < gCharacterCount; i++) {
        if (i == gGame.playerNo) {
            continue;
        }
        if (test_any_room_owner_by_session_mode(i) == 1 && gOptions.room == gPlayers[i].room) {
            n++;
        }
        if (i == player) {
            break;
        }
    }
    return (s16)n;
}

/* Works out where the item cursor sits on the item screen for one entry of a list, and stores that place in one of the
   two cursor records (`second` picks which) with a mark for an item that takes a whole row. Runs while the item menu
   is open, each time the cursor moves.
   `which` picks the list. LIST_POCKETS: the player's own cells, two to a row, lower down for each other player in the
   room who comes before. LIST_OWN_ITEM: the first storage cell, in the right column below the pockets. Any other
   number: the storage cells from the second on (the bag), two to a row from the top. Entry 4 and up of the pockets
   sits where the own item does; the mark stored for it is that of the player's first cell.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void place_inventory_cursor(u8 entry, u8 *outEntry, s32 player, s32 which, s32 second) {
    s16 list;
    InvCell *cell;
    CursorPlaces *places;
    s16 x;
    s16 y;
    s16 left;
    s32 i;
    s32 row;
    s32 count;

    /* match: row holds the list's number first and is used again as the number of cells gone by, and the cast keeps
       the answer of row_of in a step of its own; without either, 22 registers differ. */
    row = (s32)row_of(player);
    places = &gItemSelection;
    if (which == LIST_POCKETS) {
        list = row;
        left = LIST_LEFT(list) - 2;
        row = 0;
        x = left;
        y = LIST_TOP(list) + LIST_HEAD;
        cell = gUiScreen->items[player];
        count = (u8)entry;
        if (count >= POCKET_COUNT) {
            x = LIST_LEFT(0) - 2;
            y = LIST_TOP(0) + LIST_HEAD;
            x += CELL_STEP;
            y += (s16)((gUiScreen->itemCount[player] / 2) * CELL_STEP + 4);
        } else {
            for (i = 0; i < count; i++) {
                if (cell->present & 0x80) {
                    y += CELL_STEP;
                    x = left;
                    row += 2;
                } else {
                    if (row % 2 == 0) {
                        x += CELL_STEP;
                    } else {
                        y += CELL_STEP;
                        x = left;
                    }
                    row++;
                }
                cell++;
            }
        }
    } else if (which == LIST_OWN_ITEM) {
        cell = &gUiScreen->storage[0];
        x = LIST_LEFT(0) - 2;
        y = LIST_TOP(0) + LIST_HEAD;
        x += CELL_STEP;
        y += (s16)((gUiScreen->itemCount[player] / 2) * CELL_STEP + 4);
    } else {
        row = 0;
        left = LIST_LEFT(0) - 2;
        y = LIST_TOP(0) + LIST_HEAD;
        cell = &gUiScreen->storage[1];
        i = 0;
        x = left;
        for (; i < (u8)entry; i++) {
            if (cell->present & 0x80) {
                y += CELL_STEP;
                x = left;
                row += 2;
            } else {
                if (row % 2 == 0) {
                    x += CELL_STEP;
                } else {
                    y += CELL_STEP;
                    x = left;
                }
                row++;
            }
            cell++;
        }
    }
    /* match: the same four stores for each record; through one pointer to the record, 12 instructions fewer. */
    if (second == 0) {
        places->first.entry = entry;
        if (cell->present & 0x80) {
            places->first.wide = 1;
        } else {
            places->first.wide = 0;
        }
        places->first.x = x;
        places->first.y = y;
    } else {
        places->second.entry = entry;
        if (cell->present & 0x80) {
            places->second.wide = 1;
        } else {
            places->second.wide = 0;
        }
        places->second.x = x;
        places->second.y = y;
        places->secondShown = 1;
    }
    *outEntry = entry;
}

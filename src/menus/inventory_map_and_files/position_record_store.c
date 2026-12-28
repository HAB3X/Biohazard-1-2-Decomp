// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > position_record_store.c */
/* The list of the places the map marks: 64 records, each where one item lies.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "position_record_store.h"

#define RECORD_COUNT 64
#define RECORD_IN_USE 0x80      /* the top bit of a record's type; the rest is the kind */
/* The kinds: 0 to 3 are the four classes of item that a player left; these two are any item seen lying in a room. */
#define RECORD_ITEM_SEEN 4
#define RECORD_ITEM_SEEN_NEW 5  /* as it is handed in; kept as kind 4 */

/* Notes where an item lies, for the map. A record of the same item (its slot number) makes way when it is only an item
   seen in a room; when a player left the item there, that record stays and the new one is dropped. With all 64 places
   taken, the oldest record goes. Runs when a swap leaves an item on the floor (ItemPosition_Record) and when the items
   of a room are gathered (collect_unowned_flagged_item_positions).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void store_position_record(PosPoolEntry *rec) {
    PosPoolEntry *e;
    s32 i;
    PosPoolEntry *src;
    s32 n;

    if (rec->type == RECORD_ITEM_SEEN_NEW) {
        rec->type = RECORD_ITEM_SEEN;
    }
    for (i = 0, e = gPositionRecords; i < RECORD_COUNT; i++, e++) {
        if (e->type & RECORD_IN_USE) {
            if (e->id == rec->id) {
                /* match: the test for the kind to replace comes first, with the return in its else; the other way
                   round, 1 instruction fewer. */
                if ((e->type & 0x7F) == RECORD_ITEM_SEEN) {
                    deactivate_first_position_record(e->id);
                    break;
                } else {
                    return;
                }
            }
        } else {
            break;
        }
    }
    if (i >= RECORD_COUNT) {
        e = gPositionRecords;
        src = &gPositionRecords[1];
        for (n = 0; n < RECORD_COUNT - 1; n++) {
            *e = *src;
            src++;
            e++;
        }
    }
    *e = *rec;
    e->type = (e->type & 0x7F) | RECORD_IN_USE;
}

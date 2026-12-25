/* FILE 2 ONLY | game > partner ai > picking_up_items_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partners offline: two of the rules a partner uses to choose which
   items to keep when it has no room for a new one (plan_single_inventory_keep_or_replace in picking_up_items.c).

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"

/* File 2's item-choosing rule 5 (row 4 of the rule table D_0083A1D0): of the n items, the best-ranked of the
   characters' own things (the Tourniquet, the Lucky Coin, the Charm; a lower rank is better). Answers its place in
   the list, or -1. Used when the partner chooses which items to keep when its pockets are full
   (picking_up_items.c), and which item to bring the player (helping_the_player_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 pick_lowest_priority_item(DrawObjFull *o, u8 *list, s32 n) {
    s32 i;
    s8 best = -1;
    u8 low = 0xFF;
    u8 it;
    u16 kind;
    u8 v;

    for (i = 0; i < n; i++) {
        it = list[i];
        if (it != 0) {
            kind = gRoomItems[it].itemId;
            if ((u32)(kind - 0x1A2) <= 1 || kind == 0x1A4) {
                v = get_single_inventory_priority_byte(o, it);
                if (v < low) {
                    low = v;
                    best = i;
                }
            }
        }
    }
    return best;
}

/* File 2's item-choosing rule 7 (row 6 of the rule table D_0083A1D0): of the n items, the best-ranked capsule shooter
   (items 15 to 18: blue, red, green, white; a lower rank is better). Answers its place in the list, or -1. Used when
   the partner chooses which items to keep when its pockets are full (picking_up_items.c).
   Name: worked out from what it does. The name's "room item" is older than this finding: it picks a capsule shooter
   from the list it is given (a rename is queued).
   Games: File 2 only.
   Versions: Japanese. */
s8 pick_lowest_priority_room_item(DrawObjFull *obj, u8 *list, s32 n) {
    s32 i;
    s8 best;
    u8 low;
    u8 rate;

    best = -1;
    low = 0xFF;
    for (i = 0; i < n; i++) {
        if (list[i] != 0 && gRoomItems[list[i]].itemId >= 0xF && gRoomItems[list[i]].itemId < 0x13) {
            rate = get_single_inventory_priority_byte(obj, list[i]);
            if (rate < low) {
                best = i;
                low = rate;
            }
        }
    }
    return best;
}

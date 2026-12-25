// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > items > item actions > item_actions_slots.c */
/* A character's item slots: putting an item into them and keeping them in order. Everyone has four slots (o->items).
   Some have extra places (o->extraItems, place 0 kept apart): Yoko's rucksack (places 1-4) and Cindy's herb case (nine
   places for each herb: green from place 1, blue from 10, red from 19).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "partner_ai.h"
#include "enums/character.h"

void Char_TidyItems(DrawObjFull *p);
void flMemcpy(void *dst, const void *src, s32 n);

/* Puts the item in slot into the first free one of character o's four slots, then tidies them.
   Runs when a character gets an item.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_AddItem(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->items[i] == 0) {
            o->items[i] = gRoomItems[slot].index;
            break;
        }
    }
    Char_TidyItems(o);
}

/* Puts the item in slot into character p's extra places: Yoko's rucksack takes any item (first free of places 1-4);
   Cindy's herb case takes herbs, each in its own nine places. Then tidies p's slots. Other characters get nothing.
   Runs when Yoko or Cindy gets an item into an extra place.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_AddExtraItem(DrawObjFull *p, u8 slot) {
    u32 i;
    u16 id;

    if (p->character == CHARACTER_YOKO) {
        for (i = 0; i < 4; i++) {
            if (p->extraItems[1 + i] == 0) {
                p->extraItems[1 + i] = gRoomItems[slot].index;
                break;
            }
        }
    }
    if (p->character == CHARACTER_CINDY) {
        id = gRoomItems[slot].itemId;
        if (id >= 0x12C && id < 0x12F) {
            switch (id) {
            case 0x12C:
                for (i = 0; i < 9; i++) {
                    if (p->extraItems[1 + i] == 0) {
                        break;
                    }
                }
                p->extraItems[1 + i] = gRoomItems[slot].index;
                break;
            case 0x12D:
                for (i = 0; i < 9; i++) {
                    if (p->extraItems[10 + i] == 0) {
                        break;
                    }
                }
                p->extraItems[10 + i] = gRoomItems[slot].index;
                break;
            case 0x12E:
                for (i = 0; i < 9; i++) {
                    if (p->extraItems[19 + i] == 0) {
                        break;
                    }
                }
                p->extraItems[19 + i] = gRoomItems[slot].index;
                break;
            }
        }
    }
    Char_TidyItems(p);
}

/* Puts character p's items back in order, as the item screen shows them.

   Pieces: the four slots: large items (flag 0x20000) first, then the rest, a repeat of the same item dropped, gaps
   closed. The extra places (from place 1): for Cindy, each herb into its own nine places of the herb case and anything
   else into place 28; for everyone else, large items first, then the rest, gaps closed.
   Runs after any change to a character's items.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_TidyItems(DrawObjFull *p) {
    u8 a[5];
    u8 b[33];
    u8 c[29];
    u8 i;
    u8 n;
    u8 j;
    u8 k;
    u8 n1;
    u8 n2;
    u8 n3;

    /* The four slots: gather large items first, then the rest. */
    for (i = 0; i < 5; i++) {
        a[i] = 0;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (p->items[i] != 0 && ItemSlot_TestFlags(p->items[i], 0x20000) != 0) {
            a[n++] = p->items[i];
        }
    }
    for (i = 0; i < 4; i++) {
        if (p->items[i] != 0 && ItemSlot_TestFlags(p->items[i], 0x20000) == 0 && n < 4) {
            a[n++] = p->items[i];
        }
    }
    /* Drop a second copy of the same item. */
    if (n >= 2) {
        for (j = 0; j < n; j++) {
            if (a[j] != 0) {
                for (k = j + 1; k < n; k++) {
                    if (j != k && a[j] == a[k]) {
                        a[k] = 0;
                    }
                }
            }
        }
    }
    /* Close the gaps the dropped copies left, then write the four slots back. */
    k = 0;
    for (j = 0; j < n; j++) {
        if (a[j] == 0) {
            a[k] = a[j + 1];
            a[j + 1] = 0;
            if (a[k] != 0) {
                k++;
            }
        } else {
            k++;
        }
    }
    n = k;
    for (i = 0; i < 4; i++) {
        if (i >= n) {
            p->items[i] = 0;
        } else {
            p->items[i] = a[i];
        }
    }

    for (i = 0; i < 33; i++) {
        b[i] = 0;
    }
    /* The extra places. Cindy: sort each herb into its nine places, anything else into place 28. */
    n = 1;
    switch (p->character) {
    case CHARACTER_CINDY:
        memset(c, 0, 0x1D);
        c[0] = p->extraItems[0];
        n1 = n2 = n3 = 0;
        for (i = 1; i < 29; i++) {
            k = p->extraItems[i];
            if (k != 0) {
                switch (gRoomItems[k].itemId) {
                case 0x12C:
                    c[1 + n1++] = k;
                    break;
                case 0x12D:
                    c[10 + n2++] = k;
                    break;
                case 0x12E:
                    c[19 + n3++] = k;
                    break;
                default:
                    c[0x1C] = k;
                    break;
                }
            }
        }
        flMemcpy(p->extraItems, c, 0x1D);
        return;
    default:
        break;
    }
    /* Everyone else: large items first, then the rest, gaps closed. */
    for (i = 1; i < 32; i++) {
        if (p->extraItems[i] != 0 && ItemSlot_TestFlags(p->extraItems[i], 0x20000) != 0) {
            b[n++] = p->extraItems[i];
        }
    }
    for (i = 1; i < 32; i++) {
        if (p->extraItems[i] != 0 && ItemSlot_TestFlags(p->extraItems[i], 0x20000) == 0 && n < 0x20) {
            b[n++] = p->extraItems[i];
        }
    }
    for (i = 1; i < 32; i++) {
        if (i >= n) {
            p->extraItems[i] = 0;
        } else {
            p->extraItems[i] = b[i];
        }
    }
}

/* Whether the item in slot cannot be taken into the hand: 1 when its row lacks flag 1 (the weapon mark), so it
   cannot; 0 when it has it, so it can.
   Used by the "equip" action (Char_StartItemStep2F), which takes the item in hand only on a 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_LacksFlag1(DrawObjFull *o, u8 slot) {
    return ItemSlot_TestFlags(slot, 1) == 0;
}

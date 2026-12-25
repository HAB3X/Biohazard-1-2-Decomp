/* FILE 2 ONLY | menus > collection > flags_f2.c */
/* The Collection's on/off marks. The Collection (the gallery of unlocked extras) remembers what is unlocked, seen or
   new as rows of single bits: each mark is one bit of a 32-bit number, so mark n is bit n % 32 of number n / 32 in
   its row. Part of DEMO.BIN, the program the disc loads for the title screen and the Collection.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menus_collection_decls.h"
#include "menus_collection_f2_decls.h"
#include "menus_title_screen_types.h"

/* Says whether a mark is on in the first table of marks. Which unlocks the marks stand for is not known yet. Each row
   holds its marks 32 to each 4 bytes: mark n sits in the (n / 32)th group, at place n % 32. In: row, the table's row;
   n, which mark. Out: 1 when on, 0 when off. The shop asks (through CollectionFlagsA_IsSetByte) when it lists and
   picks its entries (Shop_BrowseStep, Shop_DrawList).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionFlagsA_IsSet(s32 row, s32 n) {
    u32 w = D_003130D8[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Says whether a mark is on in the second table of marks: the things bought in the shop, one row per shop list (row 3
   is the music). In: row and n, as above. Out: 1 when on, 0 when off. The shop and the COLLECTION's picture and
   preview screens ask when they list what may be shown.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Collection_IsFlagSet(s32 row, s32 n) {
    u32 w = gCollectionFlags[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Switches a mark on in the second table (the things bought). In: row and n, as above. Runs when the shop counts a
   purchase's points down (Shop_CountPointsDown, through Collection_SetFlag); the bought entry then shows as owned.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_SetFlagBit(s32 row, s32 n) {
    gCollectionFlags[row][n / 32] |= 1 << (n & 0x1F);
}

/* Switches a mark off in the second table (the things bought). In: row and n, as above. Collection_SetFlag calls it
   when asked to clear; the shop itself only ever sets marks, so nothing the player does clears one.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_ClearFlag(s32 row, s32 n) {
    gCollectionFlags[row][n / 32] &= ~(1 << (n & 0x1F));
}

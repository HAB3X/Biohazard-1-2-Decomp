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

/* CollectionFlagsA_IsSet: says whether a mark is on in the first table of marks (D_003130D8). Which unlocks the
   marks stand for is not known yet. Each row is a run of 32-bit numbers, and each number holds 32 marks (one per
   bit): mark n is in number n / 32, bit n & 31 (the remainder). In: row, the table's row; n, which mark. Out: 1 when
   on, 0 when off.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionFlagsA_IsSet(s32 row, s32 n) {
    u32 w = D_003130D8[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Collection_IsFlagSet: says whether a mark is on in the second table of marks (gCollectionFlags). In: row and n, as
   above. Out: 1 when on, 0 when off.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Collection_IsFlagSet(s32 row, s32 n) {
    u32 w = gCollectionFlags[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Collection_SetFlagBit: switches a mark on in the second table. In: row and n, as above.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_SetFlagBit(s32 row, s32 n) {
    gCollectionFlags[row][n / 32] |= 1 << (n & 0x1F);
}

/* Collection_ClearFlag: switches a mark off in the second table. In: row and n, as above.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_ClearFlag(s32 row, s32 n) {
    gCollectionFlags[row][n / 32] &= ~(1 << (n & 0x1F));
}

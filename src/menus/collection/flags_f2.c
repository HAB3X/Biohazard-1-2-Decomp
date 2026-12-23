/* FILE 2 ONLY | menus > collection > flags_f2.c */
/* DEMO.BIN, File 2 only: bit tables and records kept in main's work, read and changed bit by bit. */
#include "common.h"
#include "menus_collection_decls.h"
#include "menus_collection_f2_decls.h"
#include "menus_title_screen_types.h"

/* Tells whether bit n of a row of the first flag table is set.
   File 2 only. */
s32 CollectionFlagsA_IsSet(s32 row, s32 n) {
    u32 w = D_003130D8[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Tells whether bit n of a row of the second flag table is set.
   File 2 only. */
s32 Collection_IsFlagSet(s32 row, s32 n) {
    u32 w = gCollectionFlags[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Sets bit n of a row of the second flag table.
   File 2 only. */
void Collection_SetFlagBit(s32 row, s32 n) {
    gCollectionFlags[row][n / 32] |= 1 << (n & 0x1F);
}

/* Clears bit n of a row of the second flag table.
   File 2 only. */
void Collection_ClearFlag(s32 row, s32 n) {
    gCollectionFlags[row][n / 32] &= ~(1 << (n & 0x1F));
}

/* FILE 2 ONLY | menus > collection > charsync_f2.c */
/* DEMO.BIN, File 2 only: the bit tests of the first two flag tables (flags_f2.c) as the list screen calls them,
   with the answer as a signed byte.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "collection_f2.h"
#include "menus_collection_decls.h"


/* CollectionFlagsA_IsSetByte: says whether one thing in the Collection (the gallery of unlocked extras) is unlocked,
   from the first table of on/off marks. In: row, the table's row; n, which mark in the row. Out: 1 when set, 0 when
   not, as a one-byte number (the list screen wants that size).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 CollectionFlagsA_IsSetByte(s32 row, s32 n) {
    return CollectionFlagsA_IsSet(row, n);
}

/* CollectionFlagsB_IsSetByte: the same question for the second table of on/off marks.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 CollectionFlagsB_IsSetByte(s32 row, s32 n) {
    return Collection_IsFlagSet(row, n);
}

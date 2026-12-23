/* FILE 2 ONLY | menus > collection > charsync_f2.c */
/* DEMO.BIN, File 2 only: the bit tests of the first two flag tables (flags_f2.c) as the list screen calls them,
   with the answer as a signed byte. */
#include "common.h"
#include "collection_f2.h"
#include "menus_collection_decls.h"


/* Tells whether bit n of a row of the first flag table (flags_f2.c) is set.
   File 2 only. */
s8 CollectionFlagsA_IsSetByte(s32 row, s32 n) {
    return CollectionFlagsA_IsSet(row, n);
}

/* Tells whether bit n of a row of the second flag table is set.
   File 2 only. */
s8 CollectionFlagsB_IsSetByte(s32 row, s32 n) {
    return Collection_IsFlagSet(row, n);
}

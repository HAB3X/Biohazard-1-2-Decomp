/* FILE 2 ONLY | menus > collection > charsync_f2.c */
/* DEMO.BIN, File 2 only: the bit tests of the first two flag tables (flags_f2.c) as the list screen calls them,
   with the answer as a signed byte.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "collection_f2.h"
#include "menus_collection_decls.h"


/* Says whether a COLLECTION entry is on sale, from the first table of on/off marks (row: the list, such as pictures or
   movies; n: the entry's number in it). Out: 1 when set, 0 when not, as a one-byte number (the list screen wants that
   size). The shop list asks it every frame for each entry it shows, and when the player picks one.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 CollectionFlagsA_IsSetByte(s32 row, s32 n) {
    return CollectionFlagsA_IsSet(row, n);
}

/* Says whether a COLLECTION entry has been obtained, from the second table of on/off marks (row: the list; n: the
   entry's number). Out: 1 when set, 0 when not, as a one-byte number. The shop list asks it every frame for each entry
   it shows, and when the player picks one (an obtained entry opens in its viewer).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 CollectionFlagsB_IsSetByte(s32 row, s32 n) {
    return Collection_IsFlagSet(row, n);
}

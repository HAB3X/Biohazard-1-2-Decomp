// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B890.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B890.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

#include "sdk/libpad2_port.h"
extern void SyncDCache(Pad2Reading* a, Pad2Reading* b);

/* Picks the newer of a connection's two stored readings. The second processor writes readings into two halves of the
   memory in turn, each with a running count. In: `idx`, the connection. Out: the newer reading.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B890.c scePad2GetSide
Pad2Reading* scePad2GetSide(int idx) {
    Pad2Reading* pair[2];
    Pad2Reading* base = pad2_info[idx].readings;
    pair[1] = base + 1;
    pair[0] = base;
    /* Refresh the processor's fast copy of that memory first, then compare the two counts. */
    SyncDCache(base, (Pad2Reading*)((char*)base + 0xFF));
    return pair[pair[0]->count < pair[1]->count];
}

/* Picks the newer of a connection's two stored readings, as scePad2GetSide does. In: `idx`, the connection. Out: the
   newer reading.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B890.c scePad2GetSide2
Pad2Reading* scePad2GetSide2(int idx) {
    Pad2Reading* pair[2];
    Pad2Reading* base = pad2_info[idx].readings;
    pair[1] = base + 1;
    pair[0] = base;
    /* Refresh the processor's fast copy of that memory first, then compare the two counts. */
    SyncDCache(base, (Pad2Reading*)((char*)base + 0x100));
    return pair[pair[0]->count < pair[1]->count];
}


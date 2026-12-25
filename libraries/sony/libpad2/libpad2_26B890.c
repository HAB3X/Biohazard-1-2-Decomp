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
   memory in turn, each with a running count that goes up by one each time; the larger count is the newer one.
   scePad2Read uses it. In: `idx`, the connection. Out: the newer reading.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B890.c scePad2GetSide
Pad2Reading* scePad2GetSide(int idx) {
    Pad2Reading* pair[2];
    Pad2Reading* base = pad2_info[idx].readings;
    pair[1] = base + 1;
    pair[0] = base;
    /* First make the processor's fast copy of memory (its "cache") agree with the two readings, 0xFF (255) bytes on
       from the start, then compare the two counts. */
    SyncDCache(base, (Pad2Reading*)((char*)base + 0xFF));
    return pair[pair[0]->count < pair[1]->count];
}

/* Picks the newer of a connection's two stored readings, as scePad2GetSide does; scePad2GetState and
   scePad2GetButtonProfile use it. The one difference: it refreshes the cache up to 0x100 (256) bytes on, one byte
   further than scePad2GetSide's 0xFF. In: `idx`, the connection. Out: the newer reading.
   Called by scePad2GetButtonProfile, scePad2GetState.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B890.c scePad2GetSide2
Pad2Reading* scePad2GetSide2(int idx) {
    Pad2Reading* pair[2];
    Pad2Reading* base = pad2_info[idx].readings;
    pair[1] = base + 1;
    pair[0] = base;
    /* Make the cache agree with the readings (to 0x100 bytes on), then compare the two counts. */
    SyncDCache(base, (Pad2Reading*)((char*)base + 0x100));
    return pair[pair[0]->count < pair[1]->count];
}


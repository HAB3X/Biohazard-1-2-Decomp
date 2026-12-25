// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B7C0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B7C0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libpad2_port.h"
extern void* memset(void* d, int c, unsigned int n);

/* Clears the two stored readings of a controller connection, and fills their button bytes with 0xFF, the value for
   "nothing pressed". The second processor copies new readings straight into this memory ("DMA", direct memory
   access, in the name). In: `i`, the connection.
   Called by scePad2GetState, scePad2CreateSocket.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B7C0.c scePad2InitDmaDBuff
void scePad2InitDmaDBuff(int i) {
    Pad2Reading* r = pad2_info[i].readings;
    int n;
    for (n = 1; n >= 0; n--) {
        r->state = 0;
        r->count = 0;
        r->b1 = 0; /* byte 1, not known yet */
        r->profileLen = 0;
        r->dataLen = 0;
        r->good = 0;
        memset(r->data, 0xFF, sizeof(r->data));
        r++;
    }
}

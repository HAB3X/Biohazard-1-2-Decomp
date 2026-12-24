// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > cache.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/cache.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

#define DCACHE_LINE_MASK 0xffffffc0

void _sceSDC(u_int start, u_int end);

/* Writes a stretch of the processor's fast copy of memory (its cache) out to real memory, so that hardware reading
   that memory directly sees the latest values. Form for signal handlers.
   In: `start`, `end`, the stretch.
   Games: Both games; File 2 also has its own copy in libkernl_10DA58_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/cache.c iSyncDCache
void iSyncDCache(void *start, void *end)  {
    /* Round both ends to the cache's 64-byte lines and let _sceSDC do the work. */
    _sceSDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}

void _sceIDC(u_int start, u_int end);

/* Throws away the processor's fast copy (cache) of a stretch of memory, so the next read fetches what hardware has
   just written there. Form for signal handlers.
   In: `start`, `end`, the stretch.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/cache.c iInvalidDCache
void iInvalidDCache(u_int start, u_int end)  {
    /* Round both ends to the cache's 64-byte lines and let _sceIDC do the work. */
    _sceIDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}

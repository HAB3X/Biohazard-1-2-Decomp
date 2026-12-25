// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > cache.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/cache.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

/* The cache works in lines of 64 bytes; this mask rounds an address down to the start of its line. _sceSDC and
   _sceIDC are the console's own calls that write lines out and throw lines away. */
#define DCACHE_LINE_MASK 0xffffffc0

void _sceSDC(u_int start, u_int end);

/* Writes a stretch of the processor's fast copy of memory (its cache) out to real memory, so that hardware reading
   that memory directly sees the latest values. The form for use inside an
   interruption handler.
   In: `start`, `end`, the stretch.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in libkernl_10DA58_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/cache.c iSyncDCache
void iSyncDCache(void *start, void *end)  {
    /* Round both ends to the cache's 64-byte lines and let _sceSDC do the work. */
    _sceSDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}

void _sceIDC(u_int start, u_int end);

/* Throws away the processor's fast copy (cache) of a stretch of memory, so the next read fetches what hardware has
   just written there. The form for use inside an
   interruption handler.
   In: `start`, `end`, the stretch.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/cache.c iInvalidDCache
void iInvalidDCache(u_int start, u_int end)  {
    /* Round both ends to the cache's 64-byte lines and let _sceIDC do the work. */
    _sceIDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}

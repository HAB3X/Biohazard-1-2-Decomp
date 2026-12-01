// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/cache.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/sony/libkernl.h"

typedef unsigned int u_int;

#define DCACHE_WAY_SIZE 4096
#define DCACHE_LINE_SIZE 64
#define DCACHE_LINE_MASK 0xffffffc0
#define DCACHE_TAG_MASK 0xfffff000
#define STATUS_EIE 0x10000

void _sceSDC(u_int start, u_int end);

void SyncDCache(void *start, void *end);


// src: DW4 src/sony/libkernl/cache.c iSyncDCache
void iSyncDCache(void *start, void *end) {
    _sceSDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}

void _sceIDC(u_int start, u_int end);

void InvalidDCache(void *start, void *end);


// src: DW4 src/sony/libkernl/cache.c iInvalidDCache
void iInvalidDCache(u_int start, u_int end) {
    _sceIDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}

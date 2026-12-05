// cc: ee-gcc2.96 -O2 -G0
/* insdnas: allocates a block from a memory pool and copies data into it. File 2's insdnas copy of netdnas's code. */

#include "netdnas_bsafe.h"

/* likely: U_MemPoolMallocAndCopy (high; the same C as netdnas's U_MemPoolMallocAndCopy builds these bytes; name
   held: apply_names refuses a name the game's C already defines) */
// src: PES6 src/overlays/https/func_00BF4EF0.c func_00BF4EF0
s32 func_006C49B0(MemPool *pool, u32 size, const void *source, void **out) {
    s32 status = U_MemPoolMalloc(pool, size, out);

    if (status) {
        return status;
    }
    T_memcpy(*out, source, size);
    return 0;
}

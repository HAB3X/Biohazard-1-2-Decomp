// cc: ee-gcc2.96 -O2 -G0
/* insdnas: hands an allocated block to the pool; when that fails the block is cleared and freed. File 2's insdnas
   copy of netdnas's code. */

#include "netdnas_bsafe.h"

extern s32 func_006BCE40(BsafeMemoryPool *pool, void *data, u32 size,
                         void (*destructor)(void *)); /* B_MemoryPoolAdoptHelper, held by netdnas's copy */
extern void func_006C8E58(void *p); /* T_free, held by netdnas's copy */

/* likely: B_MemoryPoolAdoptData (high; the same C as netdnas's B_MemoryPoolAdoptData builds these bytes; name held:
   apply_names refuses a name the game's C already defines) */
// src: PES6 src/overlays/https/func_00BED318.c func_00BED318
s32 func_006BCDD8(BsafeMemoryPool *pool, void **data, u32 size) {
    s32 status = func_006BCE40(pool, *data, size, 0);

    if (!status) {
        return 0;
    }
    T_memset(*data, 0, size);
    func_006C8E58(*data);
    *data = 0;
    return status;
}

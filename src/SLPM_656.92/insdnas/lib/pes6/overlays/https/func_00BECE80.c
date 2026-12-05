// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* insdnas: adds a made info to a key's cache under its info type. File 2's insdnas copy of netdnas's code. */

#include "netdnas_bsafe.h"

/* likely: B_InfoCacheAddInfo (high; the same C as netdnas's B_InfoCacheAddInfo builds these bytes; name held:
   apply_names refuses a name the game's C already defines) */
// src: PES6 src/overlays/https/func_00BECE80.c func_00BECE80
s32 func_006BC940(BsafeInfoCache *cache, const void *key, void *value) {
    s32 status =
        B_MemoryPoolRealloc(&cache->pool, (void **)&cache->items, (cache->itemCount + 1) * sizeof(BsafeCacheItem));

    if (status) {
        return status;
    }
    cache->items[cache->itemCount].key = key;
    cache->items[cache->itemCount].value = value;
    ++cache->itemCount;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* netdnas: adds a made info to a key's cache under its info type. */

#include "netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BECE80.c func_00BECE80
s32 B_InfoCacheAddInfo(BsafeInfoCache *cache, const void *key, void *value) {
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

// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BECE80.c */
/* netdnas: adds a made info to a key's cache under its info type.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Adds one setting to a store, under the descriptor it belongs to. Out: 0, or an error when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

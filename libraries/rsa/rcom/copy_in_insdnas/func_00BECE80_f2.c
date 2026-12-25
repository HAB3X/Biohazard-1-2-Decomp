// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BECE80_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's B_InfoCacheAddInfo (bsafe_infocache.c has the
   library's). A store of settings is the list each algorithm or key record keeps: (descriptor, setting) pairs. The
   DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library to scramble, unscramble
   and check its data; the player sees only the check's progress. File 2's copy of netdnas's code; the matching C
   came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as descriptor are explained in
   libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Adds one setting to a store of settings, under the descriptor it belongs to; the list grows by one place. Out: 0,
   or BE_ALLOC when memory runs out. Runs during the DNAS check, whenever a record stores a setting or a key.
   Probably RSA's B_InfoCacheAddInfo: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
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

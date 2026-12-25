// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_infocache.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the store of settings each
   algorithm record and key record keeps: a list of (descriptor, setting) pairs, searched from the start, with a
   memory pool that owns the settings' memory. The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses this library to scramble, unscramble and check its data; the player sees only the check's progress.
   Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such
   as descriptor and record are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_infocache.c
#include "rcom/bsafe.h"

/* Sets up an empty store of settings: an empty memory pool, and its 8 bytes of count and list cleared to 0. Runs
   during the DNAS check, when an algorithm or key record is made.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0/bsafe_infocache.c
void B_InfoCacheConstructor(BsafeInfoCache *cache)
{
    B_MemoryPoolConstructor(&cache->pool);
    T_memset(&cache->itemCount, 0, 8);
}

/* Adds one setting to a store, under the descriptor it belongs to; the list grows by one place. Out: 0, or BE_ALLOC
   when memory runs out.
   Not built into the game: INSDNAS uses its own copy, func_006BC940, in func_00BECE80_f2.c (this one's bytes
   differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_InfoCacheAddInfo(BsafeInfoCache *cache, void *key, void *value)
{
    int status = B_MemoryPoolRealloc(&cache->pool, (void **)&cache->items,
                                      (cache->itemCount + 1) * sizeof(BsafeCacheItem));
    if (status != 0)
        return status;
    cache->items[cache->itemCount].key = key;
    cache->items[cache->itemCount].value = value;
    cache->itemCount = cache->itemCount + 1;
    return 0;
}

/* Finds the setting kept under a descriptor. Out: 0 with the setting, or BE_NOT_SUPPORTED when there is none. Runs
   during the DNAS check, whenever a step looks up a setting.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_InfoCacheFindInfo(BsafeInfoCache *cache, void *outValue, void *key)
{
    unsigned int i;

    for (i = 0; i < cache->itemCount; i++) {
        if (cache->items[i].key == key) {
            *(void **)outValue = cache->items[i].value;
            return 0;
        }
    }
    return BE_NOT_SUPPORTED;
}

/* Empties a store of settings: frees what its pool holds and clears its 8 bytes of count and list to 0. Runs during
   the DNAS check, when a record's settings are thrown away.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_InfoCacheReset(BsafeInfoCache *cache)
{
    B_MemoryPoolReset(&cache->pool);
    T_memset(&cache->itemCount, 0, 8);
}

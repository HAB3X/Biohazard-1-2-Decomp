// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_infocache.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_infocache.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_infocache.c
/*
 * The info cache of BSAFE (B_InfoCache*): a memory pool and a {key, value} list searched linearly.
 */
#include "rcom/bsafe.h"

/* Sets up an empty store of settings.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bsafe_infocache.c
void B_InfoCacheConstructor(BsafeInfoCache *cache)
{
    B_MemoryPoolConstructor(&cache->pool);
    T_memset(&cache->itemCount, 0, 8);
}

/* Adds one setting to a store, under a descriptor (a small record naming one kind of setting) it belongs to. Out: 0, or
   an error when memory runs out.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Finds the setting kept under a descriptor (a small record naming one kind of setting). Out: 0, or "not supported"
   when there is none.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Empties a store of settings and frees its memory.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_InfoCacheReset(BsafeInfoCache *cache)
{
    B_MemoryPoolReset(&cache->pool);
    T_memset(&cache->itemCount, 0, 8);
}

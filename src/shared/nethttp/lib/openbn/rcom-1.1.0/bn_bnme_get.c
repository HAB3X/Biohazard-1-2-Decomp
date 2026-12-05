// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_bnme.c). The cache of the modular exponentiation
   methods (BN_bnme_*): up to 32 entries {getMeth, minBits, maxBits, flags} sorted by minBits, and BN_library_init,
   which fills it from a table. */

/* the donor headers' and sources' names for these */
#define g_bnme_array D_00720230
#define g_bnme_count D_007153A8
#include "openbn/rcom-1.1.0/bn_me.h"
#include <string.h>
#define BNME_MAX 32

extern BNME_ENTRY g_bnme_array[BNME_MAX];

extern int g_bnme_count;

/* Returns the getter of the first entry whose range holds bits (words unless flags has 0x2); a
 * soft entry is remembered and the search goes on. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_get
void *BN_bnme_get(int bits, int flags) {
    int i;
    int best;

    best = -1;
    if (!(flags & 2)) {
        bits = bits * 64;
    }
    for (i = 0; i < g_bnme_count; i++) {
        if (!(g_bnme_array[i].maxBits < bits)) {
            if (!(g_bnme_array[i].minBits > bits)) {
                if (!(g_bnme_array[i].flags & 1)) {
                    return g_bnme_array[i].getMeth;
                } else {
                    best = i;
                    continue;
                }
            }
        }
        if (!(g_bnme_array[i].maxBits < bits)) {
            break;
        }
    }
    if (best != -1) {
        return g_bnme_array[best].getMeth;
    } else {
        return 0;
    }
}

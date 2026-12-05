// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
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

/* Inserts at idx, moving the following entries up. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_insert
int BN_bnme_insert(void *getMeth, int minBits, int maxBits, int flags, int idx) {
    int i;

    if (g_bnme_count >= BNME_MAX) {
        return 1;
    }
    i = g_bnme_count;
    while (i > idx) {
        memcpy(&g_bnme_array[i], &g_bnme_array[i - 1], 16);
        i = i - 1;
    }
    g_bnme_array[i].getMeth = getMeth;
    g_bnme_array[i].minBits = minBits;
    g_bnme_array[i].maxBits = maxBits;
    g_bnme_array[i].flags = flags;
    g_bnme_count = g_bnme_count + 1;
    return 0;
}

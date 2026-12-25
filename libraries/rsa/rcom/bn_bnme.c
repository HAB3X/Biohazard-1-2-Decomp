// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_bnme.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_bnme.c). The cache of the modular exponentiation
   methods (BN_bnme_*): up to 32 entries {getMeth, minBits, maxBits, flags} sorted by minBits, and BN_library_init,
   which fills it from a table.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_bnme_array D_00720230
#define g_bnme_count D_007153A8
#include "rcom/bn_me.h"
#include <string.h>
#define BNME_MAX 32

extern BNME_ENTRY g_bnme_array[BNME_MAX];

extern int g_bnme_count;

/* Gives one entry of the table of ways to do the "raise to a power and take the remainder" sum that RSA scrambling
   is built on; 0 past the end of the table.
   Name: RCOM's own name, from its published source (bn_bnme.c of RCOM 1.1.0). Who calls it: no C in the tree yet.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_get_info
void *BN_bnme_get_info(int idx) {
    if (idx >= g_bnme_count) {
        return 0;
    } else {
        return &g_bnme_array[idx];
    }
}

/* Takes one entry out of the table of power-sum methods, closing the gap. Out: 0, or 1 when there is no such entry.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BN_bnme_set calls it. The
   table has 16-byte entries.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_delete
int BN_bnme_delete(int idx) {
    int i;

    if (idx < g_bnme_count) {
        i = idx;
        while (i + 1 < g_bnme_count) {
            memcpy(&g_bnme_array[i], &g_bnme_array[i + 1], 16);
            i++;
        }
        g_bnme_count = g_bnme_count - 1;
        return 0;
    }
    return 1;
}

/* Empties the table of power-sum methods.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. Who calls it: no C in the tree
   yet.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_clear
void BN_bnme_clear(void) {
    g_bnme_count = 0;
}

/* Registers one way of doing the "raise to a power and take the remainder" sum that RSA scrambling is built on, for
   a range of number sizes. The table is kept in order of size; a method marked "soft" gives way to others, and
   entries the new one covers are cut back or removed. In: the method; the smallest and largest size (in 64-bit
   pieces, or in bits when flag 2 is set; -1 for the method's own size); the flags. Out: 0, or an error.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BN_library_init calls it once
   for each method, when the security library starts.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_set (the word size here is 64 bits, not 32; the soft loop is a while)
int BN_bnme_set(void *getMeth, int minBits, int maxBits, int flags) {
    int i;
    int soft;
    int ret;
    int eflags;
    int best;
    BN_ME_METH *meth;

    best = -1;
    meth = (*(BN_ME_METH *(*)(void))getMeth)();
    ret = (*meth->initFn)(meth);
    if (ret != 0)
        return ret;
    if (!(flags & 2)) {
        if (minBits != -1)
            minBits = minBits * 64 - 63;
        if (maxBits != -1)
            maxBits = maxBits * 64;
    }
    if (minBits == -1 || maxBits == -1) {
        if (minBits == -1)
            minBits = (meth->nwords != 0) ? ((meth->nwords - 1) * 64 + 1) : 0;
        if (maxBits == -1)
            maxBits = (meth->nwords != 0) ? (meth->nwords * 64) : 0x7fffffff;
    }
    flags |= 2;
    soft = flags & 1;
    best = -1;
    for (i = 0; i < g_bnme_count; i++) {
        eflags = g_bnme_array[i].flags & 1;
        if (eflags == 0 && best == -1)
            best = i;
        if ((soft && eflags) == soft) {
            if (g_bnme_array[i].minBits >= minBits)
                break;
        }
    }
    if (i == g_bnme_count) {
        if (soft)
            i = (best != -1) ? best : 0;
        ret = BN_bnme_insert(getMeth, minBits, maxBits, flags, i);
        return ret;
    } else {
        ret = BN_bnme_insert(getMeth, minBits, maxBits, flags, i);
        if (ret != 0)
            return ret;
        best = best + 1;
        i = i + 1;
        if (i == g_bnme_count)
            return 0;
        if (soft) {
            while ((eflags = g_bnme_array[i].flags & 1) == soft) {
                if (g_bnme_array[i].maxBits <= maxBits) {
                    BN_bnme_delete(i);
                    best = best - 1;
                } else if (g_bnme_array[i].minBits <= maxBits) {
                    g_bnme_array[i].minBits = maxBits + 1;
                    break;
                }
                if (i >= best)
                    break;
            }
        } else {
            for (;;) {
                if (g_bnme_array[i].maxBits <= maxBits) {
                    BN_bnme_delete(i);
                } else {
                    if (g_bnme_array[i].minBits <= maxBits) {
                        g_bnme_array[i].minBits = maxBits + 1;
                        break;
                    } else
                        break;
                }
                if (i >= g_bnme_count)
                    break;
            }
        }
    }
    return 0;
}

/* Sets the big-number part up by registering every power-sum method in a table the caller supplies. Out: 0.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BN_default_init calls it once,
   when the online code's security library starts.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_library_init
int BN_library_init(BNME_ENTRY *table) {
    int i;

    i = 0;
    while (table[i].getMeth != 0) {
        BN_bnme_set(table[i].getMeth, table[i].minBits, table[i].maxBits, table[i].flags);
        i = i + 1;
    }
    return 0;
}

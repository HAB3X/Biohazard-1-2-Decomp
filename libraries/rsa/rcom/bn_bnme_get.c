// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_bnme_get.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_bnme.c).
   BN_bnme_get: the method for a modulus size, preferring an entry not marked as a fallback.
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

/* Finds the registered power-sum method for a number of a given size: the first firm one whose range holds the size,
   or failing that the last soft one. Out: the method, or 0.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BN_ME_CTX_set calls it when
   the online security code gets ready to scramble with a key. "Firm" and "soft" are the entry's flag 1: set, soft.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_get
void *BN_bnme_get(int bits, int flags) {
    int i;
    int best;

    /* A size in 64-bit pieces is turned into bits (times 64), unless flag 2 says it is in bits already. */
    best = -1;
    if (!(flags & 2)) {
        bits = bits * 64;
    }
    /* Walk the table, smallest sizes first: the first firm entry that covers the size wins; a soft one is noted and
       the walk goes on; an entry that starts above the size ends it. */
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

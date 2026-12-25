// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_bnme_scan.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_bnme.c).
   BN_bnme_insert: inserts a method entry into the registry, which holds 32.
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

/* Puts a new entry into the table of power-sum methods at a given place, moving the later ones up. Out: 0, or 1 when
   the table is full.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BN_bnme_set calls it. The
   table has 16-byte entries.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

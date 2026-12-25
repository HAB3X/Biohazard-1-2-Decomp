// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_item_equal.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_item_equal.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_item_equal.c
/*
 * B_ItemEqual: compares two byte strings.
 */

#include "rcom/bsafe.h"


/* Says whether two byte strings are the same length and hold the same bytes. Out: 1 when they do, else 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bsafe_item_equal.c
int B_ItemEqual(ITEM *a, ITEM *b)
{
    int result = 0;
    if (a->len == b->len)
        result = (T_memcmp(a->data, b->data, a->len) == 0);
    return result;
}

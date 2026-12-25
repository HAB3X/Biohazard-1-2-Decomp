// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_item_equal.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), B_ItemEqual. The DNAS
   check (Sony's disc and network check, run before File 2 goes online) uses this library to scramble, unscramble and
   check its data; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn
   (the published source of Sony's BB Navigator).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_item_equal.c

#include "rcom/bsafe.h"

/* Says whether two strings of bytes are the same length and hold the same bytes. Out: 1 when they do, else 0. Runs
   during the DNAS check, when it compares two names or keys.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_ItemEqual(ITEM *a, ITEM *b)
{
    return a->len == b->len && T_memcmp(a->data, b->data, a->len) == 0;
}

// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_item_equal.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_item_equal.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_item_equal.c
/*
 * B_ItemEqual: compares two byte strings.
 */

#include "rcom/bsafe.h"

/* Says whether two byte strings are the same length and hold the same bytes. Out: 1 when they do.
   Games: File 2 only.
   Versions: Japanese. */
int B_ItemEqual(ITEM *a, ITEM *b)
{
    return a->len == b->len && T_memcmp(a->data, b->data, a->len) == 0;
}

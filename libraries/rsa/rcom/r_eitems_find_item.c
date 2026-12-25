// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_eitems_find_item.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitems_find.c).
   R_EITEMS_find_item: finds an item by its two keys, from a given position.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_com.h"
#include "rcom/r_eitems.h"
#include <string.h>
#include "rcom/r_eitem.h"

/* Finds the first value in a list with the given two identifying numbers, starting from a given place. With flag 4 the
   search wraps round to the start of the list. Out: 0 with the value and the place after it (where a next search
   starts), or 1 when there is none.
   @bug: a number of 0 is meant to match any value, but with only one of the two numbers 0 nothing is found, and with
   both 0 it gives the value at the starting place even when that place is past the list's end.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitems_find.c R_EITEMS_find_item
int R_EITEMS_find_item(R_EITEMS *eitems, int key1, int key2, int *pIndex, R_EITEM **out, int flag) {
    int match1;
    int match2;
    int last;
    int i;
    int ret;

    ret = 0;
    if (eitems == 0 || eitems->count == 0) {
        *out = 0;
        return 1;
    }
    last = pIndex ? *pIndex : 0;
    if (last > eitems->count) {
        last = eitems->count - 1;
    }
    match1 = (key1 == 0);
    match2 = (key2 == 0);
    i = last;
    do {
        if (match1 != 0) {
            break;
        }
        if (match2 != 0) {
            break;
        }
        if (i >= eitems->count) {
            if (flag & 4) {
                i = 0;
                flag &= ~4;
            } else {
                break;
            }
        }
        if (key1 == eitems->items[i]->key1 && key2 == eitems->items[i]->key2) {
            match2 = 1;
            match1 = 1;
            break;
        }
        i++;
    } while (i != last);
    if (match1 != 0 && match2 != 0) {
        *out = eitems->items[i];
        if (pIndex) {
            *pIndex = i + 1;
        }
        ret = 0;
    } else {
        *out = 0;
        ret = 1;
    }
    return ret;
}

// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_eitems_find_item.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitems_find.c).
   R_EITEMS_find_item: finds an item by its two keys, from a given position.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_com.h"
#include "rcom/r_eitems.h"
#include <string.h>
#include "rcom/r_eitem.h"

/* @bug: a zero key is meant to match anything, but with only one key zero nothing is found, and with both zero the
   item at the start position is returned even when that is past the end. */
/* Finds the first value in a list with the given two identifying numbers, starting from a given place. Out: 0 with
   the value and its place, or 1 when there is none.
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

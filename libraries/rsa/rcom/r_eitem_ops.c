// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_eitem_ops.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitem_ops.c).
   R_EITEMS_delete: removes the item with the given keys.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/* Removes the named value with the given identifying numbers from a list and closes the gap. Out: 0, or the look-up's
   error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitem_ops.c R_EITEMS_delete
int R_EITEMS_delete(R_EITEMS *eitems, int key1, int key2, int unused4) {
    R_EITEM *foundItem;
    int ret;
    int foundIndex = 0;
    int newCount;

    ret = R_EITEMS_find_item(eitems, key1, key2, &foundIndex, &foundItem, 0);
    if (ret != 0) {
        return ret;
    }

    R_EITEM_free(foundItem);

    newCount = eitems->count - 1;
    ret = foundIndex - 1;
    while (ret < newCount) {
        eitems->items[ret] = eitems->items[ret + 1];
        ret++;
    }
    eitems->count--;
    return 0;
}

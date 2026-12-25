// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_eitems_find.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitems_find.c).
   R_EITEMS_compact: moves every item's data into one block owned by the list.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_com.h"
#include "rcom/r_eitems.h"
#include <string.h>
#include "rcom/r_eitem.h"

/* Gathers the bytes of every value in a list into one block of memory, freeing the separate copies. d2i_RSAPublicKey
   and d2i_RSAPrivateKey use it after reading a key. Out: 0, or 2 when memory runs out.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitems_find.c R_EITEMS_compact
#line 70

int R_EITEMS_compact(R_EITEMS *eitems, int unused) {
    int i;
    int total;
    R_EITEM *item;
    R_EITEM **items;
    unsigned char *buf;
    unsigned char *base;

    total = 0;
    items = eitems->items;
    for (i = 0; i < eitems->count; i++) {
        if (items[i]->data != 0) {
            total += items[i]->length;
        }
    }
    if ((buf = (unsigned char *)R_malloc(total)) == 0) {
        return 2;
    }
    base = buf;
    for (i = 0; i < eitems->count; i++) {
        item = items[i];
        if (item->data != 0 && item->length != 0) {
            memcpy(buf, item->data, item->length);
            if (item->flags & 2) {
                R_free(item->data);
            }
            item->flags &= ~2;
            item->data = buf;
            buf += item->length;
        }
    }
    if (eitems->extra != 0) {
        R_free(eitems->extra);
    }
    eitems->extra = base;
    return 0;
}

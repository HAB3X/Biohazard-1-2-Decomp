// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitems_find.c). */

#include "openbn/rcom-1.1.0/r_com.h"
#include "openbn/rcom-1.1.0/r_eitems.h"
#include <string.h>
#include "openbn/rcom-1.1.0/r_eitem.h"

/* Moves the data of the items into one block: sums their lengths, allocates the block, copies each
 * one in order, frees the old buffers the items owned (flag 2, then cleared) and replaces
 * eitems->extra with the block. The second argument is not used. */
/*
 * R_EITEMS_find_item and R_EITEMS_compact.
 */
/* Finds the first item whose two keys match (a key of 0 matches anything). *pIndex is the index to
 * start from and gets the index found + 1. With flag & 4 the search wraps around once. */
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

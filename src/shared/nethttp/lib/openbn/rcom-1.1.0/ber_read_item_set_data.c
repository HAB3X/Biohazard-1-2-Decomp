// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c). */
/*
 * Reading BER items: the header setters, BER_read_item and the item vector (BER_ITEMS_SK_init,
 * BER_ITEMS_SK_get).
 */
/* BER_ITEMS_SK_*: a vector of BER_ITEM structures (not of pointers, as the STACK of SSL-C). */

#include <string.h>

#include "openbn/rcom-1.1.0/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEM_set_data
void BER_ITEM_set_data(BER_ITEM *item, void *data, unsigned int len) {
    item->state = (item->state & 0xff) | 0x8;
    item->data = data;
    item->len = len;
}

// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEMS_SK_get
int BER_ITEMS_SK_get(BER_ITEMS_SK *sk, int *outIndex) {
    int status;
    BER_ITEM *newItem;

    if (sk->count >= sk->capacity) {
        status = BER_ITEMS_SK_grow(sk, (sk->count + 2) * 2);
        if (status != 0)
            return status;
    }

    *outIndex = sk->count;
    newItem = sk->arr + sk->count++;
    memset(newItem, 0, sizeof(BER_ITEM));
    return 0;
}

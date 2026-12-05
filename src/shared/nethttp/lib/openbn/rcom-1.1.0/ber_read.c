// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c). Reading BER items: the header setters,
   BER_read_item and the item vector (BER_ITEMS_SK_init, BER_ITEMS_SK_get). */

#include <string.h>
#include "openbn/rcom-1.1.0/bsafe.h"
#include "openbn/rcom-1.1.0/ber_item.h"

/* BER_ITEMS_SK_*: a vector of BER_ITEM structures (not of pointers, as the STACK of SSL-C). */
// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEMS_SK_init
void BER_ITEMS_SK_init(BER_ITEMS_SK *sk, BER_ITEM *arr, unsigned int count, unsigned int capacity) {
    sk->count = count;
    sk->capacity = capacity;
    if (arr == 0) {
        sk->flag = 2;
    } else {
        sk->flag = 0;
    }
    sk->arr = arr;
}

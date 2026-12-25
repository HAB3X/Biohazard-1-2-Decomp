// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_read_item_set_data.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c).
   BER_ITEM_set_data and BER_ITEMS_SK_get: point an item at new contents, and append an empty item to a vector.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

/* Gives a packed item its contents (an address and a length) and marks its length as needing to be worked out again
   (state mark 0x8).
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BER_ITEM_set_all calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEM_set_data
void BER_ITEM_set_data(BER_ITEM *item, void *data, unsigned int len) {
    item->state = (item->state & 0xff) | 0x8;
    item->data = data;
    item->len = len;
}

/* Takes the next free item in a list, cleared, growing the list first when it is full. Out: 0 with the item's place
   in `outIndex`, or an error when memory runs out. A full list grows to twice its count plus 4 ((count + 2) * 2), so
   it does not have to grow again at once.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BER_parse calls it for each
   item it reads.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEMS_SK_get
int BER_ITEMS_SK_get(BER_ITEMS_SK *sk, int *outIndex) {
    int status;
    BER_ITEM *newItem;

    if (sk->count >= sk->capacity) {
        status = BER_ITEMS_SK_grow(sk, (sk->count + 2) * 2);
        if (status != 0) {
            return status;
        }
    }

    *outIndex = sk->count;
    newItem = sk->arr + sk->count++;
    memset(newItem, 0, sizeof(BER_ITEM));
    return 0;
}

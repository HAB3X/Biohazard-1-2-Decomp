// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_read.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c).
   BER_ITEMS_SK_init: sets up a vector of BER items over a caller's array, or one it will allocate.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "rcom/ber_item_2.h"

/* Sets up a list of packed items. The list holds the items themselves, in one block of memory, either supplied by
   the caller or taken later as needed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

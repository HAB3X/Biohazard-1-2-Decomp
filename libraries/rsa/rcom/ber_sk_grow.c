// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_sk_grow.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_sk_grow.c). BER_ITEMS_SK_grow: grows a vector of
   BER items.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"
#include "rcom/r_com.h"

/* Makes a list of packed items bigger. The items point at each other (parent, next, child), so when the block of
   memory moves, every such pointer is moved with it. Out: 0; 5 when memory runs out; 6 when the list does not own
   its memory and so cannot grow.
   @bug: the new block is cleared before it is tested, so when no memory is left the clearing writes to address 0.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BER_ITEMS_SK_get calls it when
   a list is full.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_sk_grow.c BER_ITEMS_SK_grow
#line 18

int BER_ITEMS_SK_grow(BER_ITEMS_SK *sk, int newCap) {
    int wasRealloc;
    unsigned int i;
    int delta;
    BER_ITEM *newArr;
    BER_ITEM *oldBase;
    BER_ITEM *oldEnd;

    if (newCap <= sk->count) {
        return 0;
    }

    /* Only a list that owns its block (mark 0x2) can grow: a first block is taken, an existing one resized, and the
       new room cleared. */
    if (sk->flag & 0x2) {
        if (sk->arr == 0) {
            wasRealloc = 0;
            newArr = (BER_ITEM *)R_malloc(newCap * sizeof(BER_ITEM));
            memset(newArr, 0, newCap * sizeof(BER_ITEM));
        } else {
            wasRealloc = 1;
            newArr = (BER_ITEM *)R_realloc((char *)sk->arr, newCap * sizeof(BER_ITEM), sk->capacity * sizeof(BER_ITEM));
            memset(newArr + sk->capacity, 0, (newCap - sk->capacity) * sizeof(BER_ITEM));
        }

        if (newArr == 0) {
            return 5;
        }

        /* The block moved: move every parent, next and child link that pointed into the old block by the same
           amount. */
        if (sk->arr != newArr && wasRealloc) {
            oldBase = sk->arr;
            oldEnd = sk->arr + sk->count;
            for (i = 0; i < sk->count; i++) {
                if (newArr[i].parent >= oldBase && newArr[i].parent <= oldEnd) {
                    delta = newArr[i].parent - oldBase;
                    newArr[i].parent = newArr + delta;
                }
                if (newArr[i].next >= oldBase && newArr[i].next <= oldEnd) {
                    delta = newArr[i].next - oldBase;
                    newArr[i].next = newArr + delta;
                }
                if (newArr[i].child >= oldBase && newArr[i].child <= oldEnd) {
                    delta = newArr[i].child - oldBase;
                    newArr[i].child = newArr + delta;
                }
            }
        }

        sk->capacity = newCap;
        sk->arr = newArr;
        return 0;
    }
    return 6;
}

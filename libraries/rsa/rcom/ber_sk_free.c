// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_sk_free.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_sk_free.c).
   BER_ITEMS_SK_free: frees a vector of BER items, and the contents it owns.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"
#include "rcom/r_com.h"

/* Frees a list of packed items: any contents the items own, the block of items if the list took it itself, and the
   list record if that was taken too. The marks: an item's state 0x1, it owns its contents; the list's 0x2, it owns
   the block of items; its 0x1, the list record itself was taken from memory.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. OP_CTX_reset and OP_CTX_free
   call it when the online security code is done with a certificate or key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_sk_free.c BER_ITEMS_SK_free
#line 13

void BER_ITEMS_SK_free(BER_ITEMS_SK *sk) {
    unsigned int i;

    for (i = 0; i < sk->capacity; i++) {
        if (sk->arr[i].data != 0) {
            if (sk->arr[i].state & 0x1) {
                R_free(sk->arr[i].data);
                sk->arr[i].data = 0;
            }
        }
    }

    if (sk->flag & 0x2) {
        if (sk->arr != 0) {
            R_free(sk->arr);
            sk->arr = 0;
        }
    }
    sk->count = 0;
    if (sk->flag & 0x1) {
        R_free(sk);
    }
}

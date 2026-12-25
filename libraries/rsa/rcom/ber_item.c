// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_item.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_item.c).
   ber_header_len: the number of identifier and length bytes a BER item's header takes.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

int ber_header_len(BER_ITEM *item);

/* Works out how many bytes a packed item's header takes: 1 to 4 bytes for the kind number and 1 to 5 for the length.
   BER_ITEMS_recalc_length calls it while the online security code packs a certificate request or key.
   Name: from Monster Hunter's symbol table (the same code); RCOM's source calls this code ber_len_of_len.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_item.c ber_len_of_len
int ber_header_len(BER_ITEM *item) {
    int n;
    unsigned int tag;
    unsigned int len;

    /* The kind number: under 31 fits in the first byte; larger ones add bytes of 7 bits each (under 128: one more,
       under 16,384: two, else three). */
    tag = item->tag;
    if (tag < 31) {
        n = 1;
    } else if (tag < 128) {
        n = 2;
    } else if (tag < 16384) {
        n = 3;
    } else {
        n = 4;
    }

    /* The length: an open-ended item (flag 2) has one byte; under 128 fits in one byte; otherwise a count byte and
       1 to 4 length bytes (up to 255, 65,535, 16,777,215 or more). */
    len = item->len;
    if (item->flags & 2) {
        n += 1;
    } else if (len < 128) {
        n += 1;
    } else if (len < 256) {
        n += 2;
    } else if (len <= 0xffff) {
        n += 3;
    } else if (len <= 0xffffff) {
        n += 4;
    } else {
        n += 5;
    }
    return n;
}

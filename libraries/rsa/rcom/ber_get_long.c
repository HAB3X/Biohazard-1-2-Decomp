// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_get_long.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_get_long.c). BER_ITEM_get_long: reads a BER
   INTEGER item into a long.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

/* Reads a whole number out of a packed item. Out: 0 with the number in `outVal`; 7 when the item is not a number; 9
   when it is too long to fit (more than 8 bytes). Negative numbers are stored with their top bit set and are read as
   such. A whole number is kind 2.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. op_asn1_get calls it while the
   online security code reads a certificate or key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_get_long.c BER_ITEM_get_long
int BER_ITEM_get_long(BER_ITEM *item, long *outVal) {
    int status;
    unsigned int len;
    unsigned int i;
    unsigned char *ptr;
    unsigned char curByte;
    long accum;

    status = BER_ITEM_cmp_tag(item, 2);
    if (status != 0) {
        return status;
    }

    /* `i` is first 1 when the item keeps its first byte apart (state mark 0x4, the "prefix" byte), then counts the
       bytes read. */
    i = ((item->state & 4) != 0);
    len = item->len;
    if (len == 0) {
        *outVal = 0;
        return 0;
    }
    /* 9 or more content bytes do not fit in a long: error 9. */
    if (len >= 9) {
        return 9;
    }

    ptr = item->data;
    if (i) {
        curByte = item->prefix;
    } else {
        curByte = *ptr++;
    }

    if (curByte & 0x80) {
        accum = -256;
    } else {
        accum = 0;
    }
    i = 0;
    for (;;) {
        accum = accum | curByte;
        if (!((i = i + 1) < len)) {
            break;
        }
        accum = accum << 8;
        curByte = *ptr++;
    }
    *outVal = accum;
    return 0;
}

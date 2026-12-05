// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_item.c). */
/*
 * The BER item tree of RCOM: computing the lengths of a tree (BER_ITEMS_recalc_length) and writing
 * it back as DER (BER_ITEMS_encode).
 */
/* Recomputes the BER lengths of the tree rooted at root, walking it without recursion: down to the
 * first child, across to the next sibling, up to the parent (goingUp tells from where the walk came).
 * A constructed item (or one with a prefix byte) starts its length at 1 or 0 and goes down; the
 * others add their content and header length to the parent, or to the total at the root. */

#include <string.h>

#include "openbn/rcom-1.1.0/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

int ber_header_len(BER_ITEM *item);

/* Serializes the tree rooted at root into buf (bufLen bytes) with the walk of
 * BER_ITEMS_recalc_length: each item writes its header, its cached prefix byte and, for a leaf, its
 * contents. *outLen gets the bytes written. 12: the lengths were not recomputed; 2: the buffer is too
 * short. */
/* The length of the header of an item: the tag octets (1 to 4) and the length octets (1 for the
 * indefinite length, otherwise short or long form). */
// src: OPENBN ref/rcom-1.1.0/ber_item.c ber_len_of_len
int ber_header_len(BER_ITEM *item) {
    int n;
    unsigned int tag;
    unsigned int len;

    tag = item->tag;
    if (tag < 31)
        n = 1;
    else if (tag < 128)
        n = 2;
    else if (tag < 16384)
        n = 3;
    else
        n = 4;

    len = item->len;
    if (item->flags & 2)
        n += 1;
    else if (len < 128)
        n += 1;
    else if (len < 256)
        n += 2;
    else if (len <= 0xffff)
        n += 3;
    else if (len <= 0xffffff)
        n += 4;
    else
        n += 5;
    return n;
}

int ber_write_header(char *buf, BER_ITEM *item);

int ber_write_header(char *buf, BER_ITEM *item);

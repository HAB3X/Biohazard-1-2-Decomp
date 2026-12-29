// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BA1638.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). Packing (BER) writes each value as
   a kind number, its length, then its bytes; a container value holds others, so the values form a tree: each has a
   parent, and the next value under the same parent.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1638.c.
   The words these comments use are explained in libraries/README.md. */

#include "nethttp/rcom-1.1.0/ber_item.h"

/* Sets a packed value's class (the top 2 bits of the first header byte: who defined its kind number), its kind number
   and its header marks, and marks its length to be worked out again. Kinds 16 and 17 of the standard's own class (a
   list and a set of values) are also marked as containers.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BA1638.c func_00BA1638
void BER_ITEM_set_header(BER_ITEM *item, unsigned int cls, unsigned int tag, unsigned int flags) {
    item->flags = (cls & 0xc0) | (flags & 0x2f);
    item->state = item->state | 8;
    if ((cls & 0xc0) == 0 && (tag == 16 || tag == 17)) {
        item->flags = item->flags | 0x20;
    }
    item->tag = tag;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BA1678.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). Packing (BER) writes each value as
   a kind number, its length, then its bytes; a container value holds others, so the values form a tree: each has a
   parent, and the next value under the same parent.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1678.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ber.h"

/* Gives a packed value one extra byte to write in front of its bytes, and counts it in the value's length the first
   time. A row of on-off bits keeps its count of unused bits at the end (0 to 7) this way.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA1678.c func_00BA1678
void BER_ITEM_set_prefix_byte(SslcBerItem *item, s32 prefix) {
    u8 flags;

    flags = item->flags;
    if (!(flags & 4)) {
        item->flags = (u8)(flags | 4);
        item->unk_00 = (s64)(item->unk_00 + 1);
    }
    item->prefix = (s8)prefix;
}

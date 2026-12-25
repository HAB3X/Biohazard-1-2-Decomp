// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BA1248.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). Packing (BER) writes each value as
   a kind number, its length, then its bytes; a container value holds others, so the values form a tree: each has a
   parent, and the next value under the same parent.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1248.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ber.h"

/* Puts a packed value into the tree straight after another one, under the same parent, and marks the parent's length to
   be worked out again (it now holds more bytes).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA1248.c func_00BA1248
void BER_ITEMS_append(SslcBerItem *item, SslcBerItem *sub) {
    SslcBerItem *parent;

    parent = item->parent;
    sub->parent = parent;
    if (parent != NULL) {
        parent->flags = (u8)(parent->flags | 8);
    }
    sub->next = item->next;
    item->next = sub;
}

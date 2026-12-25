// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BA15D0.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). Packing (BER) writes each value as
   a kind number, its length, then its bytes; a container value holds others, so the values form a tree: each has a
   parent, and the next value under the same parent.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA15D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ber.h"

extern void BER_ITEM_set_header(void *, s32, s32, s32);

extern void BER_ITEM_set_data(void *, s32, s32);

/* Fills in a packed value in one go: its class (who defined its kind number: the standard, a program, or the place it
   sits in), its kind number and its header marks (BER_ITEM_set_header), then where its bytes are and how many
   (BER_ITEM_set_data), then adds the caller's marks to the value's own.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA15D0.c func_00BA15D0
void BER_ITEM_set_all(s32 item, s32 tagClass, s32 tag, s32 data, s32 length, s32 headerFlags, s32 itemFlags) {
    BER_ITEM_set_header((void *)item, tagClass, tag, headerFlags);
    BER_ITEM_set_data((void *)item, data, length);
    ((SslcBerItem *)item)->flags = (u8)(((SslcBerItem *)item)->flags | itemFlags);
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BA1678.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: BER_ITEM_set_prefix_byte.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1678.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ber.h"

/* Gives a packed item one extra byte to be written in front of its contents (a string of bits keeps its unused-bit
   count this way).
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

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BA15D0.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: BER_ITEM_set_all.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA15D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ber.h"

extern void BER_ITEM_set_header(void *, s32, s32, s32);

extern void BER_ITEM_set_data(void *, s32, s32);

/* Fills a packed item in one go: its class, kind number and flags, then its contents and their length.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA15D0.c func_00BA15D0
void BER_ITEM_set_all(s32 item, s32 tagClass, s32 tag, s32 data, s32 length, s32 headerFlags, s32 itemFlags) {
    BER_ITEM_set_header((void *)item, tagClass, tag, headerFlags);
    BER_ITEM_set_data((void *)item, data, length);
    ((SslcBerItem *)item)->flags = (u8)(((SslcBerItem *)item)->flags | itemFlags);
}

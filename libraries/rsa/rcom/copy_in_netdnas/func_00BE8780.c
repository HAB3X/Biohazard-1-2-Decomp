// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8780.c */
/* netdnas: unpacks a row of on-off bits. Packing (BER or DER, the standard way) writes each value as a kind number, its
   length, then its bytes; unpacking reads it back. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unpacks a row of on-off bits. Its first byte says how many bits at the end of the last byte are not used (0 to 7);
   the bytes after it hold the bits. Out: 0, with the bits' place, their length in bytes and the unused count; or the
   wrong-data error for an unused count of 8 or more, or a count above 0 with no bytes after it.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8780.c func_00BE8780
s32 BERDecodeBitString(const BER_ELEMENT *item, BerBitString *out) {
    if (item->content.data[0] >= 8) {
        return BER_ERR_INPUT_DATA;
    }
    if (item->content.data[0] != 0 && item->content.len < 2) {
        return BER_ERR_INPUT_DATA;
    }
    if (item->content.len == 1) {
        out->data = 0;
        out->len = 0;
        out->unused = 0;
    } else {
        out->data = item->content.data + 1;
        out->len = item->content.len - 1;
        out->unused = item->content.data[0];
    }
    return 0;
}

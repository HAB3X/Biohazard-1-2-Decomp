// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8E20.c */
/* netdnas: finds the bytes of a packed whole number. Packing (BER or DER, the standard way) writes each value as a kind
   number, its length, then its bytes; unpacking reads it back. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Gives where the bytes of a packed whole number are and how many, without copying them. The number must have at least
   one byte and be zero or more (its top bit clear). The 0 bytes at its front are skipped, so 0 itself comes out with no
   bytes. Out: 0, or the wrong-data error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8E20.c func_00BE8E20
s32 BERDecodeUnsignedIntPointer(const BER_ELEMENT *item, ITEM *out) {
    *out = item->content;
    if (!out->len || (out->data[0] & 0x80)) {
        return BER_ERR_INPUT_DATA;
    }
    while (out->len && !out->data[0]) {
        ++out->data;
        --out->len;
    }
    return 0;
}

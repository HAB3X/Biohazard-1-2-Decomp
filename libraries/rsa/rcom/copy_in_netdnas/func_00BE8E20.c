// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8E20.c */
/* netdnas: points at a BER element's unsigned INTEGER without its leading zero bytes; empty or negative is an error.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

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

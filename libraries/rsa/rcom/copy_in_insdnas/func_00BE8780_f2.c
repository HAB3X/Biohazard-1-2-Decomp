// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8780_f2.c */
/* insdnas: reads a BIT STRING from a BER element: the first byte counts the unused bits of the last one. File 2's
   insdnas copy of netdnas's code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* likely: BERDecodeBitString (high; the same C as netdnas's BERDecodeBitString builds these bytes; that copy has
   the name) */
/* Reads a packed "bit string" (bytes plus a count of unused bits in the last one). Out: 0, or an error for a count
   of 8 or more or other wrong data.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE8780.c func_00BE8780
s32 func_006B8240(const BER_ELEMENT *item, BerBitString *out) {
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

// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8E20_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: finding the bytes of a packed whole number. The DNAS check (Sony's disc and
   network check, run before File 2 goes online) reads its keys and certificates in the packed layout; the player
   sees only the check's progress. File 2's copy of netdnas's code; the matching C came from Pro Evolution Soccer 6's
   decomp (the // src: tag). Words such as packed item are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Gives where the bytes of a packed whole number are, and how many, without its zero bytes in front (nothing is
   copied). The number must have at least one byte and not be negative: in the packed layout a first byte with its
   top bit set (0x80) is a negative number. Out: 0, or BER_ERR_INPUT_DATA (2049). Runs during the DNAS check, when it
   reads a key or a certificate. Probably RSA's BERDecodeUnsignedIntPointer: netdnas's copy has that name, and the
   same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE8E20.c func_00BE8E20
s32 func_006B88E0(const BER_ELEMENT *item, ITEM *out) {
    *out = item->content;
    if (!out->len || (out->data[0] & 0x80)) {
        return BER_ERR_INPUT_DATA;
    }
    /* Skip the zero bytes in front. */
    while (out->len && !out->data[0]) {
        ++out->data;
        --out->len;
    }
    return 0;
}

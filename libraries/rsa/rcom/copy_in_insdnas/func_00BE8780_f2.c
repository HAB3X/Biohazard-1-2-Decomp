// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8780_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: reading a packed "bit string" (a run of bits stored as bytes, whose first
   byte says how many bits of the last byte are unused). The DNAS check (Sony's disc and network check, run before
   File 2 goes online) reads its keys and certificates in the packed layout; the player sees only the check's
   progress. File 2's copy of netdnas's code; the matching C came from Pro Evolution Soccer 6's decomp (the // src:
   tag). Words such as packed item are explained in libraries/README.md. BER_ERR_INPUT_DATA (2049) is the packed-data
   library's "badly packed" error.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Reads a packed bit string: the bytes after the first, and the first byte as the count of unused bits at the end of
   the last byte. Out: 0, or BER_ERR_INPUT_DATA when the count is 8 or more, or not 0 with no bytes after it. Runs
   during the DNAS check, when it reads a key or a certificate (ber_wrappers_f2.c calls it). Probably RSA's
   BERDecodeBitString: netdnas's copy has that name, and the same C builds these bytes.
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
    /* Only the count byte: an empty bit string. */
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

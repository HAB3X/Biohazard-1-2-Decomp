// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8DA8_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: reading a packed whole number into a space of fixed size. The DNAS check
   (Sony's disc and network check, run before File 2 goes online) reads its keys and certificates in the packed
   layout; the player sees only the check's progress. File 2's copy of netdnas's code; the matching C came from Pro
   Evolution Soccer 6's decomp (the // src: tag). Words such as packed item are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B88E0(const BER_ELEMENT *item, ITEM *out); /* BERDecodeUnsignedIntPointer, held by netdnas's copy */

/* Reads a packed whole number (which must be present and not negative) into the caller's space of fixed size: its
   bytes, without zero bytes in front, go to the end of the space, and the front is filled with zeros. In: the packed
   item, and the space (where, and its size in bytes). Out: 0, or BER_ERR_INPUT_DATA (2049) when the number is badly
   packed or does not fit the space. Runs during the DNAS check, when it reads a key or a certificate (the 2-byte and
   4-byte readers use it). Probably RSA's BERDecodeUnsignedInt: netdnas's copy has that name, and the same C builds
   these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE8DA8.c func_00BE8DA8
s32 func_006B8868(const BER_ELEMENT *item, ITEM *out) {
    ITEM bytes;
    u32 padding;
    s32 status = func_006B88E0(item, &bytes);

    if (status) {
        return status;
    }
    /* Too big for the space: an error. */
    if (bytes.len > out->len) {
        return BER_ERR_INPUT_DATA;
    }
    /* Zeros in front, the number's bytes at the end. */
    padding = out->len - bytes.len;
    T_memset(out->data, 0, padding);
    T_memcpy(out->data + padding, bytes.data, bytes.len);
    return 0;
}

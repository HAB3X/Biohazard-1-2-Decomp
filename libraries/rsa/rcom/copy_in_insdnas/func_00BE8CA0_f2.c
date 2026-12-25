// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8CA0_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: reading a packed 2-byte whole number that must have an expected value (such
   as a version number). The DNAS check (Sony's disc and network check, run before File 2 goes online) reads its keys
   and certificates in the packed layout; the player sees only the check's progress. File 2's copy of netdnas's code;
   the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as packed item are
   explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B85C8(const BER_ELEMENT *item, u16 *out); /* BERDecodeUint2, held by netdnas's copy */

/* Reads a packed 16-bit whole number and checks it equals the expected value. Out: 0, or BER_ERR_INPUT_DATA (2049,
   the "badly packed" error) when it differs or cannot be read. Runs during the DNAS check, when it reads a key or a
   certificate. Probably RSA's BERConstraintUint2: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE8CA0.c func_00BE8CA0
s32 func_006B8760(const BER_ELEMENT *item, const u16 *expected) {
    u16 number;
    s32 status = func_006B85C8(item, &number);

    if (status) {
        return status;
    }
    return number == *expected ? 0 : BER_ERR_INPUT_DATA;
}

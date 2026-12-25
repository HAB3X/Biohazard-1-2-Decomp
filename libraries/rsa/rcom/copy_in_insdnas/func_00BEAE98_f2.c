// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BEAE98_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: unpacking one packed item of an expected kind. The DNAS check (Sony's disc
   and network check, run before File 2 goes online) reads its keys and certificates in the packed layout; the player
   sees only the check's progress. File 2's copy of netdnas's code; the matching C came from Pro Evolution Soccer 6's
   decomp (the // src: tag). Words such as packed item are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Unpacks one packed item from a run of bytes and checks it is of the expected kind. _A_DecodeType reads the item's
   header: whether its kind is one the library knows (recognized), its kind number, and how many extra bytes the
   header took (extraCount, unused here). Out: 0 with the item's contents, or BER_ERR_INPUT_DATA (2049) for another
   kind or an unknown one. Runs during the DNAS check, when it reads a key or a certificate. Probably RSA's
   ASN_DecodeAny: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BEAE98.c func_00BEAE98
s32 func_006BA958(u32 type, const u8 *data, u32 len, ITEM *out) {
    u32 recognized, decodedType, extraCount;
    s32 status = _A_DecodeType(&recognized, &decodedType, &extraCount, out, data, len);

    if (status) {
        return status;
    }
    if (decodedType != type || !recognized) {
        return BER_ERR_INPUT_DATA;
    }
    return 0;
}

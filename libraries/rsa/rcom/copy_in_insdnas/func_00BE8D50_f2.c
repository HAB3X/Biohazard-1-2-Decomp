// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8D50_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: packing a 32-bit number as a packed whole number, in the strict form (DER:
   the one exact way of packing that signatures need). The DNAS check (Sony's disc and network check, run before File
   2 goes online) packs and reads its data in this layout; the player sees only the check's progress. File 2's copy
   of netdnas's code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as
   packed item are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Packs a 32-bit number as a whole number: its 4 bytes, highest first, go to DEREncodeUnsignedInt. Nothing is
   written when no value is given. Out: 0, or the packing's error. Runs during the DNAS check, when it packs data to
   send (ber_wrappers_f2.c calls it). Probably RSA's DEREncodeUint4: netdnas's copy has that name, and the same C
   builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE8D50.c func_00BE8D50
s32 func_006B8810(AsnEncodeCtx *ctx, u32 tag, u8 *tagBytes, const u32 *value) {
    ITEM buffer;
    u8 data[4];
    u32 number;

    if (!value) {
        return 0;
    }
    number = *value;
    data[3] = number;
    number >>= 8;
    data[2] = number;
    number >>= 8;
    data[1] = number;
    number >>= 8;
    data[0] = number;
    buffer.data = data;
    buffer.len = sizeof(data);
    return DEREncodeUnsignedInt(ctx, tag, tagBytes, &buffer);
}

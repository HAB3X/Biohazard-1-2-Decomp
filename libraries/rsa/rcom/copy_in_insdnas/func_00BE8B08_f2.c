// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8B08_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: reading a packed whole number of at most 2 bytes. The DNAS check (Sony's
   disc and network check, run before File 2 goes online) reads its keys and certificates in the packed layout; the
   player sees only the check's progress. File 2's copy of netdnas's code; the matching C came from Pro Evolution
   Soccer 6's decomp (the // src: tag). Words such as packed item are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B8868(const BER_ELEMENT *item, ITEM *out); /* BERDecodeUnsignedInt, held by netdnas's copy */

/* Reads a packed whole number (a packed item of the "whole number" kind, its bytes highest first) that fits in 16
   bits: func_006B8868 copies its bytes into 2 bytes, zeros in front, and the two are joined. Out: 0, or
   BER_ERR_INPUT_DATA (2049) when it is badly packed or too big. Runs during the DNAS check, when it reads a key or a
   certificate. Probably RSA's BERDecodeUint2: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE8B08.c func_00BE8B08
s32 func_006B85C8(const BER_ELEMENT *item, u16 *out) {
    ITEM buffer;
    u8 data[2];
    s32 status;

    buffer.data = data;
    buffer.len = sizeof(data);
    status = func_006B8868(item, &buffer);
    if (status) {
        return status;
    }
    *out = ((u16)data[0] << 8) | data[1];
    return 0;
}

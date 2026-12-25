// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BEAE98.c */
/* netdnas: decodes one element and requires its type to be the expected one.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unpacks one item and checks it is of the expected kind. Out: 0 with its contents in `out`, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BEAE98.c func_00BEAE98
s32 ASN_DecodeAny(u32 type, const u8 *data, u32 len, ITEM *out) {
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

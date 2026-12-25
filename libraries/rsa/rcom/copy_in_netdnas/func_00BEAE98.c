// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BEAE98.c */
/* netdnas: unpacks one value of an expected kind. Packing (BER or DER, the standard way) writes each value as a kind
   number, its length, then its bytes; unpacking reads it back. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unpacks one value from the bytes given and checks its kind number is the one the caller expects. Out: 0, with the
   value's bytes (their place and length) in the caller's space; or the wrong-data error when the kind differs or is not
   known; or the unpacker's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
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

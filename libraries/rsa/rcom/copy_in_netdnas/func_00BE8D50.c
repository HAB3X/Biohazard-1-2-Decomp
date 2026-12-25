// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8D50.c */
/* netdnas: packs a 4-byte whole number. Packing (BER or DER, the standard way) writes each value as a kind number, its
   length, then its bytes; unpacking reads it back. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Packs a whole number from 0 to about 4 billion. A whole number is packed highest byte first, with a 0 byte in front
   when its top bit is set, so it is not read as below zero. When the caller gives no number, the value is left out of
   the message and nothing is written. Out: 0 when it worked, else the packer's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8D50.c func_00BE8D50
s32 DEREncodeUint4(AsnEncodeCtx *ctx, u32 tag, u8 *tagBytes, const u32 *value) {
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

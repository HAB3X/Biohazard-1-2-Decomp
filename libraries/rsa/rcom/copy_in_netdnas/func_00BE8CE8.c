// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8CE8.c */
/* netdnas: unpacks a 4-byte whole number. Packing (BER or DER, the standard way) writes each value as a kind number,
   its length, then its bytes; unpacking reads it back. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unpacks a whole number from 0 to about 4 billion (it must fit in 4 bytes). Out: 0 with the number, or an error number
   (wrong data, or too big).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8CE8.c func_00BE8CE8
s32 BERDecodeUint4(const BER_ELEMENT *item, u32 *out) {
    u8 data[4];
    ITEM buffer;
    s32 status;

    buffer.data = data;
    buffer.len = sizeof(data);
    status = BERDecodeUnsignedInt(item, &buffer);
    if (status) {
        return status;
    }
    *out = ((u32)data[0] << 24) + ((u32)data[1] << 16) + ((u32)data[2] << 8) + data[3];
    return 0;
}

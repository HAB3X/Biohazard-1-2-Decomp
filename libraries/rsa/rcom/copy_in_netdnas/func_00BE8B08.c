// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8B08.c */
/* netdnas: reads an unsigned INTEGER of at most two bytes from a BER element.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Reads a packed whole number that fits in 16 bits. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8B08.c func_00BE8B08
s32 BERDecodeUint2(const BER_ELEMENT *item, u16 *out) {
    ITEM buffer;
    u8 data[2];
    s32 status;

    buffer.data = data;
    buffer.len = sizeof(data);
    status = BERDecodeUnsignedInt(item, &buffer);
    if (status) {
        return status;
    }
    *out = ((u16)data[0] << 8) | data[1];
    return 0;
}

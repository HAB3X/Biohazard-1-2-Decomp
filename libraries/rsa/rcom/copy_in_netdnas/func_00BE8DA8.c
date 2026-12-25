// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8DA8.c */
/* netdnas: unpacks a whole number into fixed-size space. Packing (BER or DER, the standard way) writes each value as a
   kind number, its length, then its bytes; unpacking reads it back. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unpacks a whole number of zero or more into the caller's space of fixed size: the number's bytes go at the end,
   highest byte first, and the space in front of them is filled with zeros (so a 2-byte number in 4 bytes of space reads
   0, 0, high, low). Out: 0, or the wrong-data error when the number does not fit or is not a whole number of zero or
   more.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8DA8.c func_00BE8DA8
s32 BERDecodeUnsignedInt(const BER_ELEMENT *item, ITEM *out) {
    ITEM bytes;
    u32 padding;
    s32 status = BERDecodeUnsignedIntPointer(item, &bytes);

    if (status) {
        return status;
    }
    if (bytes.len > out->len) {
        return BER_ERR_INPUT_DATA;
    }
    padding = out->len - bytes.len;
    T_memset(out->data, 0, padding);
    T_memcpy(out->data + padding, bytes.data, bytes.len);
    return 0;
}

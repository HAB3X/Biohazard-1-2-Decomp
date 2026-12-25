// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8DA8.c */
/* netdnas: copies a BER element's unsigned INTEGER to the end of a fixed buffer, padding it with zeros on the left.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Reads a packed positive whole number of any length and gives its bytes without the leading zero byte. Out: 0, or
   an error.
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

// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8CA0.c */
/* netdnas: reads a two-byte INTEGER and requires it to equal the expected value.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BE8CA0.c func_00BE8CA0
s32 BERConstraintUint2(const BER_ELEMENT *item, const u16 *expected) {
    u16 number;
    s32 status = BERDecodeUint2(item, &number);

    if (status) {
        return status;
    }
    return number == *expected ? 0 : BER_ERR_INPUT_DATA;
}

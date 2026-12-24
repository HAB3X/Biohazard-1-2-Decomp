// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8CA0.c */
/* netdnas: reads a two-byte INTEGER and requires it to equal the expected value.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Reads a packed 16-bit number and checks it equals an expected value. Out: 0, or an error when it differs.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8CA0.c func_00BE8CA0
s32 BERConstraintUint2(const BER_ELEMENT *item, const u16 *expected) {
    u16 number;
    s32 status = BERDecodeUint2(item, &number);

    if (status) {
        return status;
    }
    return number == *expected ? 0 : BER_ERR_INPUT_DATA;
}
